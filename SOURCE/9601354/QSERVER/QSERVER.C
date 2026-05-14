
/* $Log: qserver.c,v $
 * Revision 1.1  1995/11/06  06:02:57  satan
 * Initial revision
 *
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include "../dbms/ddldef.h"
#include "../dbms/ddltype.h"
#include "../dbms/errdef.h"
#include "../dbms/qdcomm.h"
#include "cqcomm.h"
#include "descriptor.h"

#define		INSERT		100
#define		SELECT		101
#define		VIEW		102
#define		SEARCH		103
#define		DELETE		104
#define		UPDATE		105


#define		NORMAL		1
#define		NEXT_LOCK	2
#define		PREV_LOCK	3	

#define		KEY_NOT_FOUND	(1000)

#define		MAX( a, b )	( a > b ? a : b )
#define		MIN( a, b )	( a > b ? b : a )

/* 이것은 qserver를 identify하는 값으로 qserver가 실행시 command line상의 
   argument에 의하여 할당된다. 할당되는 값은 0 ~ 15사이(프로그램조금수정시
   얼마든지 변경가능)의 값으로 수행시키는 사람이 정확한 값에 대한 할당 책임이
   있다. */
int	qserver_id = QSERVER0;

CQ_MSG	cqbuf; /* client에서 온 message를 저장하는 곳 */

int	glb_err; /* error발생시 globle error code를 가지고 있다.
		    즉 error에대한 상세한 정보를 가지고 있다. */

/* clients에서 오는 sql명령문을 저장해 놓는 영역이다. */
char	*cmdbuf;

/* 읽어들인 data를 저장하여 client에 보내는 영역*/
char	*sendbuf;

/* 현재 받아들이는 명령어에 대한 table */
struct	commands {
	char	command[20];
	char	tok;
} table[] = {
	"select", SELECT,
	"insert", INSERT,
	"view",   VIEW,
	"search", SEARCH,
	"delete", DELETE,
	"update", UPDATE,
	"", UPDATE
};

void    initialize();
int	execsql();
void	get_token();
void    desp_init();
DESP    *alloc_desp();
void    free_desp();
DESP    *int_to_desp();
int     desp_to_int();
char    *skip_white();
int     search_cmd_table();
int     find_key( char *, int  );
int     insert_op( char * );
int     delete_op( char *, int * );
int     select_op( char *, int * );
RANGE   *prev_range( RANGE *, RANGE * );
RANGE   *next_range( RANGE * );
RANGE   *last_range( RANGE * );
RANGE   *first_range( RANGE * );
int     get_field( char **, char ** );
int     field_manu( DESP *, char * );
int     select_get_page( char *, int , DESP *, int );
int     get_page( char *, DESP * , int *, WORD32 * );
int     closesql( int );

/* +---------------------------+
   | code | desp | flag | size | +  data
   +---------------------------+
   client와 query server와의 통신은 위와 같은 data structure를 가지고
   이루어진다.  

   client ==> Query server에서의 의미

   code : 실행할 명령어를 나타낸다.(예 EXECSQL, CLOSESQL, GETPAGE등)
   desp : open된 SQL문의 descriptor
   flag : GETPAGE실행시 NEXT, PREV, FIRST, LAST등을 표시
   size : client가 검색하고자 하는 레코드 수

   Query Server ==> client

   code : OK아니면 ERROR를 표시
   desp : ERROR인 경우, 상세한 ERROR code표시
   flag : 사용되지 않으나, select의 count(*)등 뒤에 데이타가 필요없이
          record수등을 헤아릴때 이것을 통하여 결과를 보냄
   size : 뒤따르는 data의 size를 나타낸다.
*/
main( int argc, char *argv[] )
{
	DESP	*mdp;

	if ( argc == 2 ) {
		qserver_id = atoi(argv[1]);
		if ( qserver_id < QSERVER0 || qserver_id >= QSERVER_NUM ) {
			printf("\n invalid qserver id !!!\n");
			exit();
		}
	} else {
		printf("\n qserver에 대한 id parameter가 필요합니다!!!\n");
		exit();
	} 

	initialize();

	for(;;) {

		QfromC_receive( &cqbuf, sizeof(cqbuf) );

		switch( cqbuf.code ) {

		case INIT :	
			cqbuf.code = OK;
			QtoC_send( &cqbuf, sizeof(cqbuf) );
			break;

		case EXECSQL :
			cmdbuf = (char*)malloc(cqbuf.size);
			QfromC_receive( cmdbuf, cqbuf.size );
			if ( (cqbuf.code = execsql(&cqbuf.desp, &cqbuf.size)) == MY_ERROR ) 
				cqbuf.desp = glb_err;
			QtoC_send( &cqbuf, sizeof(cqbuf) );
			free(cmdbuf);
			break;

		case CLOSESQL :
			if ( (cqbuf.code = closesql(cqbuf.desp)) == MY_ERROR )
				cqbuf.desp = glb_err;
			QtoC_send( &cqbuf, sizeof(cqbuf) );
			break;

		case GETPAGE :
			mdp = int_to_desp( cqbuf.desp );
			switch( mdp->fcode ) {

			case SELECT :
				sendbuf = (char*)malloc(cqbuf.size*rlen(mdp->table));
				if ( (cqbuf.code=get_page(sendbuf, mdp,
						&cqbuf.flag,&cqbuf.size)) == MY_ERROR )
					cqbuf.desp = glb_err;
				break;

			case VIEW :
				sendbuf = (char*)malloc(cqbuf.size);
				if ( (cqbuf.code=get_page(sendbuf, mdp,
						&cqbuf.flag,&cqbuf.size)) == MY_ERROR )
					cqbuf.desp = glb_err;
				break;

			default :
				cqbuf.desp = BAD_HANDLE;
				cqbuf.code = MY_ERROR;
				break;
			}

			QtoC_send( &cqbuf, sizeof(cqbuf) );
			if ( cqbuf.code == OK && cqbuf.size != 0 )
				QtoC_send( sendbuf, cqbuf.size );
			free(sendbuf);
			break;

		case SETPOSITION :
			if ( (cqbuf.code = setposition( cqbuf.desp, 
					cqbuf.flag, cqbuf.size )) == MY_ERROR )
				cqbuf.desp = glb_err;
			QtoC_send( &cqbuf, sizeof(cqbuf) );
			break;

		case CLOSEDBMS :
			exit();
			break;
		}
	}
}

int	setposition( int idesp, int flag, int pos ) 
{ 
	DESP	*dp;

	dp = int_to_desp( idesp );
	if ( dp->fcode == 0 ) {
		glb_err = BAD_HANDLE;
		return MY_ERROR;
	}

        switch( dp->fcode ) {

        case SELECT :
                return MY_ERROR;

        case VIEW :
                if ( view_setposition( dp->table, flag, pos ) == MY_ERROR ) {
                        glb_err = SEEK_ERROR;
                        return MY_ERROR;
                }
                return OK;
        }
}

int 	view_setposition( int fd, int flag, int pos )
{
	int sflag;

        switch( flag ) {

        case DB_SEEK_SET :
                sflag = SEEK_SET;
                break;

        case DB_SEEK_CUR :
                sflag = SEEK_CUR;
                break;

        case DB_SEEK_END :
                sflag = SEEK_END;
                break;
        }

	if ( lseek( fd, pos, sflag ) < 0 ) return MY_ERROR;

	return OK;
}

int	closesql( int hd )
{
	DESP	*dp;

	dp = int_to_desp( hd );

	if ( dp->fcode == 0 ) {
		glb_err = BAD_HANDLE;
		return MY_ERROR;
	}

	if ( dp->fcode == VIEW ) 
		close(dp->table);

	free( dp->where );
	free_range( dp->rangep );
	free_desp( dp ); 
	return OK;
}

int	get_page( char *buf, DESP *dp, int *flag, WORD32 *size )
{
	switch( dp->fcode ) {

	case SELECT :
		*size = field_manu_filter( buf, *size, dp, flag );
		return OK;

	case VIEW :
		if ( view_get_page( buf, dp->table, size ) == MY_ERROR ) {
			glb_err = VIEW_READ_ERROR;
			return MY_ERROR;
		}
		return OK;
	}
}

int	field_manu_filter( char *buf, int cnt, DESP *dp, int *flag )
{
	int lcnt, totalcnt;
	int direct;
	char *lbuf;

#define		ONE_PAGE_CNT	50 

	if ( dp->fieldp == NULL ) {
		return( select_get_page( buf, cnt, dp, *flag )
			*rlen(dp->table) );
	}

	if ( dp->fieldp->spec == F_COUNT ) {

		lbuf = (char*)malloc(ONE_PAGE_CNT*rlen(dp->table));
		totalcnt = 0;
		direct = FIRST;
		for(;;) {
			lcnt = select_get_page( lbuf, ONE_PAGE_CNT, dp, direct );
			totalcnt += lcnt;
			if ( lcnt < ONE_PAGE_CNT ) {
				*flag = totalcnt;
				free(lbuf);
				return( 0 ); /* Query server에서 client에 
					보내는 data가 없음을 나타낸다 
					(FALSE를 나타내는것이 아님) */
			}
			direct = NEXT;
		}
	}
}

int	view_get_page( char *buf, int fd, WORD32 *size )
{
	int	rb;

	if ( (rb = read( fd, buf, *size )) < 0 ) return MY_ERROR;
	*size = rb;
	return OK;
}

/* 지워진 record수를 return한다. error면 음수(ERROR)를 return한다.*/
int	delete_get_page( DESP *dp )
{
	return( select_get_page( NULL, -1, dp, FIRST ) );
}

#define         ON      1
#define         OFF     2

/* version up사양 ==> 현재의 find_rcd는 key하고 똑같은 문자열이 DBMS에
 		      있으면 찾아주고 없으면 error를 return한다. 그러나 
		      이것은 range설정시 비효율적이므로 key하고 똑같은 
		      문자열이 발견되지 않을시 그문자와 가장 가까운 record를
		      찾아주게 하는 기능을 추가하자. */
/* 첫번째 argument가 NULL이면 만족하는 record를 지운다.*/
int	select_get_page( char *buf, int rcd_num, DESP *dp, int flag )
{
	int	cnt = 0, rcdsize;
	int	skip_flag = OFF;
	char	*lcbuf;
	

	if ( dp->lock_flag != NORMAL ) {

		switch( dp->lock_flag ) {

		case NEXT_LOCK :
			if ( flag == NEXT ) return(cnt);
			break;

		case PREV_LOCK :
			if ( flag == PREV ) return(cnt);
			break;
		}
	}
	dp->lock_flag = NORMAL;

	rcdsize = rlen(dp->table);
	lcbuf = (char*)malloc(rcdsize);

	if ( flag == FIRST ) {
		dp->currp = first_range( dp->rangep );
		flag = NEXT;
		if ( dp->currp->start == NULL ) {
			if ( first_rcd( dp->table, dp->key, lcbuf ) == MY_ERROR ) {
				free(lcbuf);
				return(cnt);
			}
		} else {
			if ( find_rcd( dp->table, dp->key, dp->currp->start, lcbuf ) == MY_ERROR ) {
				prev_rcd( dp->table, dp->key, lcbuf );
			}
		}
		skip_flag = ON;
	}

	if ( flag == LAST ){
		dp->currp = last_range( dp->rangep );
		flag = PREV;
		if ( dp->currp->end == NULL ) {
			if ( last_rcd( dp->table, dp->key, lcbuf ) == MY_ERROR ) {
					free(lcbuf);
					return(cnt);
			}
		} else {
			if ( find_rcd( dp->table, dp->key, dp->currp->end, lcbuf ) == MY_ERROR ) {
				prev_rcd( dp->table, dp->key, lcbuf );
			}
		}
		skip_flag = ON;
	}


	while( 1 ) {

		if ( skip_flag != ON ) {
			if ( flag == NEXT ) {
				if ( next_rcd( dp->table, dp->key, lcbuf ) == MY_ERROR )
					break;
			} else {
				if ( prev_rcd( dp->table, dp->key, lcbuf ) == MY_ERROR )
					break;
			}
		}

		if ( TF_wclause( dp, dp->where, lcbuf ) ) {
			if ( buf == NULL) {
				if ( del_rcd( dp->table ) == MY_ERROR )
					return MY_ERROR;
				++cnt;
			} 

			if ( rcd_num > 0 ) { /* 음수면 전체영역을 검색한다.*/
				mov_mem( buf+(rcdsize*cnt), lcbuf, rcdsize );
				if ( ++cnt >= rcd_num ) break;
			}
		}

		if ( flag == NEXT ) {
			if ( dp->currp->end == NULL ) {
				skip_flag = OFF;
			} else {

			if ( strncmp(dp->currp->end, 
           lcbuf+epos(index_ele[dp->table][dp->key-1][0] ,file_ele[dp->table]), 
				strlen(dp->currp->end) ) < 0 ) {
				if ( next_range( dp->currp ) == NULL ) {
					dp->lock_flag = NEXT_LOCK;
					break;
				}
				dp->currp = next_range( dp->currp );
				find_rcd( dp->table, dp->key, dp->currp->start, lcbuf );
				skip_flag = ON;
			} else	skip_flag = OFF;

			}
		} else {
			if ( dp->currp->start == NULL ) {
				skip_flag = OFF;
			} else {

			if ( strncmp(dp->currp->start, 
           lcbuf+epos(index_ele[dp->table][dp->key-1][0] ,file_ele[dp->table]), 
				strlen(dp->currp->start) ) > 0 ) {
				if ( prev_range( dp->rangep, dp->currp ) == NULL ) {
					dp->lock_flag = PREV_LOCK;
					break;
				}
				dp->currp = prev_range( dp->rangep, dp->currp );
				find_rcd( dp->table, dp->key, dp->currp->end, lcbuf );
				skip_flag = ON;
			} else  skip_flag = OFF;

			}
		}

	}

	free(lcbuf);
	return(cnt);
}

RANGE	*first_range( RANGE *head )
{
	return( head );
}

RANGE	*last_range( RANGE *head )
{
	RANGE *tmp;

	tmp = head;
	while( tmp->next != NULL ) tmp = tmp->next;

	return( tmp );
}

RANGE	*next_range( RANGE *rcell )
{
	return( rcell->next );
}

RANGE	*prev_range( RANGE *head, RANGE *rcell )
{
	RANGE *tmp;

	tmp = head;

	if ( tmp == rcell ) return( NULL );

	while( tmp->next != NULL ) {
		if ( tmp->next == rcell ) return( tmp );
		tmp = tmp->next;
	}
}

/* 정상적으로 수행되었으면 OK를 아니면 ERROR를 return한다 */
int	execsql( WORD32 *idesp, WORD32 *size )
{
	char	delim[5] = { ' ','\t','\0' };
	char	token[20];
	char	*cmdpos;
	int	tmp;
	DESP	*dp;

	
	cmdpos = cmdbuf;

	cmdpos = skip_white( cmdpos );
	get_token( delim, &cmdpos, token, 19 );

	switch( search_cmd_table(token) ) {

	case INSERT :
			if ( insert_op( cmdpos ) == MY_ERROR ) 
				return MY_ERROR;
			break;
	case SELECT :
			if ( select_op( cmdpos, idesp ) == MY_ERROR )
				return MY_ERROR;
			break;
	case UPDATE :

	case VIEW :
			if ( view_op( cmdpos, idesp , size) == MY_ERROR )
				return MY_ERROR;
			break;
	case SEARCH :

	case DELETE :
			if ( delete_op( cmdpos, idesp ) == MY_ERROR ) 
				return MY_ERROR;
			dp = int_to_desp( *idesp );
			tmp = delete_get_page( dp );
			closesql(*idesp);
			*idesp = tmp;
			break;

	case MY_ERROR : 
			glb_err = SYNTAX_ERROR;
			return MY_ERROR;
	}

	return OK;
}

int	view_op( char *cmdpos, WORD32 *idesp, WORD32 *size )
{
        char    delim[5] = { ' ','\t','\0' };
	char	token[51];
	char	filepath[256];
        int	fd;
	DESP	*dp;

	get_token( delim, &cmdpos, token, 50 );
	strcpy( filepath, DATA_DIR );strcat( filepath, "/file/" );
	strcat( filepath, token );

	if ( (fd = open( filepath, O_RDONLY )) < 0 ) {
		glb_err = VIEW_OPEN_ERROR;
		return MY_ERROR;
	}

	if ( (dp = alloc_desp()) == NULL ) {
		glb_err = DESP_FULL;
		return MY_ERROR;
	}

	/* 파일의 크기를 구한다 */
	*size = lseek( fd, 0, SEEK_END );

	dp->fcode = VIEW;
	dp->table = fd;

	*idesp = desp_to_int( dp );
	return OK;
}

int	select_op( char *cmdpos, int *idesp )
{
        char    delim[5] = { ' ','\t','\0' };
	char	token[20];
        int     table, len, i;
	char	*fp;
	DESP	*dp;

        if ( (dp = alloc_desp()) == NULL ) {
                glb_err = DESP_FULL;
                return MY_ERROR;
        }

/* select다음부터 from사이의 값을 뽑아낸다 */
	if ( get_field( &cmdpos, &fp ) == MY_ERROR ) {
		free_desp(dp);
                return MY_ERROR;
	}

	get_token( delim, &cmdpos, token, 19 );
        if ( strcmp( token, "from" ) != 0 ) {
                glb_err = SYNTAX_ERROR;
		free_desp(dp);
                return MY_ERROR;
        }

	get_token( delim, &cmdpos, token, 19 );
        if ( (table = filename(token)) == MY_ERROR ) {
                glb_err = TABLE_NOT_EXIST;
		free_desp(dp);
                return MY_ERROR;
        }

	dp->fcode = SELECT;
	dp->table = table;

	if ( field_manu( dp, fp ) == MY_ERROR ) {
		free_desp(dp);
		return(MY_ERROR);
	}

/* where문이 없을때 처리하는 루틴으로 key는 primary key로 search영역은
전체로 잡는다. */
	if ( *cmdpos == '\0' ) {
		dp->key = 1;
		dp->lock_flag = NORMAL;
		dp->rangep = (RANGE*)malloc(sizeof(RANGE));
		dp->rangep->next = NULL;
		dp->rangep->start = NULL;
		dp->rangep->end = NULL;
		dp->currp = dp->rangep;
		*idesp = desp_to_int( dp );
		return( OK );
	}
        
	get_token( delim, &cmdpos, token, 19 );
        if ( strcmp( token, "where" ) != 0 ) {
                glb_err = SYNTAX_ERROR;
		free_desp(dp);
                return MY_ERROR;
        }

	dp->where = (char*)malloc( strlen(cmdpos)+1 );
	dp->rangep = NULL;
	if ( del_brace( &cmdpos ) == MY_ERROR ) {
		free_desp(dp);
		return MY_ERROR;
	}
	strcpy( dp->where, cmdpos );
	dp->key = find_key( dp->where, dp->table );
	dp->lock_flag = NORMAL;
	if ( dp->key != KEY_NOT_FOUND ) {
		if ( extract_range( dp->where, &(dp->rangep), dp ) == MY_ERROR ) {
			free( dp->where );
			free_desp( dp );
			return MY_ERROR;
		}
	} else {
                dp->rangep = (RANGE*)malloc(sizeof(RANGE));
                dp->rangep->next = NULL;
                dp->rangep->start = NULL;
                dp->rangep->end = NULL;
		dp->key = 1;
	}

	dp->currp = dp->rangep;

	*idesp = desp_to_int( dp );
	return OK;
}

int get_field( char **cmdpos, char **fpos )
{
	char	token[20];
	int	i, len;
	char	*fp;

	fp = *cmdpos;
	len = strlen(*cmdpos);
	for( i=0;;i++) {
		if ( strncmp( fp+i, "from", 4 ) == 0 ) {
			if ( i == 0 ) {
       	                	glb_err = SYNTAX_ERROR;
                        	return MY_ERROR;
			}
			*(fp+i-1) = '\0'; /* fp는 field를 가리키고, *cmdpos는*/
			*cmdpos = fp+i;   /* from의 f를 가리킨다 */
			*fpos = fp;
			return OK;			
		}	

		if ( i >= len - 4 ) {
                        glb_err = SYNTAX_ERROR;
                        return MY_ERROR;
		}
	}
}


/* select와 from사이에 오는 문장을 분석하여 dp->fieldp에 값을 채우는 역할을
한다. dp->fieldp는 lineked list의 head로서 출력할 field 및 계산식을
저장하는 역할을 하며, 향후 get page 수행시 , 찾아진 값은 이것에 의하여
filtering되어 진다. 
  
현재는 *와 count(*)만을 체크하는 기능만 있다. 추가적인 기능을 위하여는
확장하여야 한다.*/
int 	field_manu( DESP *dp, char *fp )
{
        char    delim[5] = { '(', ')', ',', ' ', '\0' };
	char	token[20];
	char	uptoken[20];
	int	i, len, field;
	FIELD_SPEC *fs;

	get_token( delim, &fp, token, 19 );

       	if ( strcmp( token, "*" ) == 0 ) {
		get_token( delim, &fp, token, 19 );
		if ( *token == '\0' ) 
			return OK;
		else {
               		glb_err = SYNTAX_ERROR;
			return MY_ERROR;
       		}
	}

       	if ( strcmp( token, "count" ) == 0 ) {
		get_token( delim, &fp, token, 19 );
		if ( strcmp( token, "*" ) == 0 ) {
			get_token( delim, &fp, token, 19 );
			if ( *token == '\0' ) {
				fs = (FIELD_SPEC*)malloc(sizeof(FIELD_SPEC));	
				fs->next = NULL;
				fs->spec = F_COUNT;
				fs->field_name = NO_FIELD;
				dp->fieldp = fs;
				return OK;
			 } else	{
       	        		glb_err = SYNTAX_ERROR;
				return MY_ERROR;
       		 	}
		}

		if ( strcmp( token, "distinct" ) == 0 ) {
			get_token( delim, &fp, token, 19 );
        		name_cvt( uptoken, token );
        		if ( search_field( uptoken, &field, dp ) == MY_ERROR ) 
				return MY_ERROR;
			get_token( delim, &fp, token, 19 );
			if ( *token == '\0' ) {
				fs = (FIELD_SPEC*)malloc(sizeof(FIELD_SPEC));	
				fs->next = NULL;
				fs->spec = F_COUNT;
				fs->field_name = field;
				dp->fieldp = fs;
				return OK;
			 } else	{
       	        		glb_err = SYNTAX_ERROR;
				return MY_ERROR;
       		 	 }
		}
       	}

        glb_err = SYNTAX_ERROR;
	return MY_ERROR;
}

int	delete_op( char *cmdpos, int *idesp )
{
        char    delim[5] = { ' ','\t','\0' };
	char	token[20];
        int     table, len, i;
	DESP	*dp;

	get_token( delim, &cmdpos, token, 19 );
        if ( strcmp( token, "from" ) != 0 ) {
                glb_err = SYNTAX_ERROR;
                return MY_ERROR;
        }

	get_token( delim, &cmdpos, token, 19 );
        if ( (table = filename(token)) == MY_ERROR ) {
                glb_err = TABLE_NOT_EXIST;
                return MY_ERROR;
        }

	if ( (dp = alloc_desp()) == NULL ) {
		glb_err = DESP_FULL;
		return MY_ERROR;
	}

/* where문이 없을때 처리하는 루틴으로 key는 primary key로 search영역은
전체로 잡는다. */
	if ( *cmdpos == '\0' ) {
		dp->fcode = DELETE;
		dp->table = table;
		dp->key = 1;
		dp->lock_flag = NORMAL;
		dp->rangep = (RANGE*)malloc(sizeof(RANGE));
		dp->rangep->next = NULL;
		dp->rangep->start = NULL;
		dp->rangep->end = NULL;
		dp->currp = dp->rangep;
		*idesp = desp_to_int( dp );
		return( OK );
	}

	get_token( delim, &cmdpos, token, 19 );
        if ( strcmp( token, "where" ) != 0 ) {
                glb_err = SYNTAX_ERROR;
                return MY_ERROR;
        }

	dp->fcode = DELETE;
	dp->table = table;
	dp->where = (char*)malloc( strlen(cmdpos)+1 );
	dp->rangep = NULL;
	if ( del_brace( &cmdpos ) == MY_ERROR )
		return MY_ERROR;
	strcpy( dp->where, cmdpos );
	dp->key = find_key( dp->where, dp->table );
	dp->lock_flag = NORMAL;
	if ( extract_range( dp->where, &(dp->rangep), dp ) == MY_ERROR ) {
		free( dp->where );
		free_desp( dp );
		return MY_ERROR;
	}
	if ( dp->rangep == (RANGE*)~0 ) {
                dp->rangep = (RANGE*)malloc(sizeof(RANGE));
                dp->rangep->next = NULL;
                dp->rangep->start = NULL;
                dp->rangep->end = NULL;
		dp->key = 1;
	}
	dp->currp = dp->rangep;

	*idesp = desp_to_int( dp );
	return OK;
}

int	insert_op( char *cmdpos )
{
	char	delim[5] = { ' ','\t','\0' };
	char	*token;
	int	table, len, i, tsize = 50;
	char	*rcdbuf;

	for(i=0;;i++) {
		if ( denames[i] == 0 ) break;
		tsize = MAX( tsize, ellen[i] );
	}
	token = (char*)malloc( tsize + 1 );
	
	get_token( delim, &cmdpos, token, tsize );
	if ( strcmp( token, "into" ) != 0 ) {
		glb_err = SYNTAX_ERROR;
		free(token);
		return MY_ERROR;
	}

	get_token( delim, &cmdpos, token, tsize );
	if ( (table = filename(token)) == MY_ERROR ) {
		glb_err = TABLE_NOT_EXIST;
		free(token);
		return MY_ERROR;
	}
	
	delim[2] = '(';
	delim[3] = '\0';	
	get_token( delim, &cmdpos, token, tsize );
	if ( strcmp( token, "values" ) != 0 ) {
		glb_err = SYNTAX_ERROR;
		free(token);
		return MY_ERROR;
	}
	cmdpos = skip_white(cmdpos);
	len = strlen(cmdpos);
	if ( *(cmdpos + len - 1) != ')' ) {
		glb_err = SYNTAX_ERROR;
		free(token);
		return MY_ERROR;
	}
	*(cmdpos + len - 1) = '\0';

	len = rlen(table);
	rcdbuf = (char*)malloc(len);
	init_rcd( table, rcdbuf );

	delim[0] = '|';
	delim[1] = '\0';
	i = 0;
	while( file_ele[table][i] != 0 ) {
		get_token( delim, &cmdpos, token, tsize );
		if ( token == '\0' ) break;
		rcd_column_fill( rcdbuf, table, file_ele[table][i], token );
		i++;
	}

	if ( add_rcd( table, rcdbuf ) == MY_ERROR ) {
		free(token);
		free(rcdbuf);
		return MY_ERROR;
	}

	free(token);
	free(rcdbuf);
	return OK;
}

int	find_key( char *wh, int	tb )
{
	char	delim[5] = { ' ','\t','(', ')', '\0' };
	char	token[20];
	char	uptoken[20];
	char	*wpos;
	int	key, save_key = KEY_NOT_FOUND;

	wpos = wh;
	while( *wpos != '\0' ) {

		get_token( delim, &wpos, token, 19 );
		name_cvt( uptoken, token );

		for( key=1;;key++ ) {
			if ( index_ele[tb][key-1] == 0 ) break;

	/* 현재 compound key는 search key로 제공하지 않는다. 그래서 compound key
	   이면 아래와 같이 비교를 하지않고 건너뛴다. */
			if ( index_ele[tb][key-1][1] == 0 ) {
				if ( strcmp( uptoken, denames[index_ele[tb][key-1][0]-1] ) == 0 ) {
					save_key = MIN( key, save_key );					
				}
			}
		}
	}

	return( save_key );
}

int	search_cmd_table( char *tok )
{
	int	i;

	for( i=0; *table[i].command; i++)
		if ( !strcmp(table[i].command, tok) ) return table[i].tok;
	return MY_ERROR;
}

void	initialize()
{
	desp_init();
	dbfunc_init();
	cqcomm_init();
}
