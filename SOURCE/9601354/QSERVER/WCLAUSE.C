
/* $Log: wclause.c,v $
 * Revision 1.1  1995/11/06  06:03:00  satan
 * Initial revision
 *
*/

#include <string.h>
#include "../dbms/errdef.h"
#include "../dbms/ddldef.h"
#include "descriptor.h"


#define		AND		1
#define		OR		2
#define		ATOM		3


#define		S_STATE		1
#define		R_OTHER_WH	2
#define		L_WH		3
#define		L_OUTER		4


#define		RIGHT		10
#define		LEFT		11

extern	int	glb_err;
extern	char	*skip_white( char* );

int     extract_range( char *, RANGE **, DESP * );
int     extract_atom( char *, RANGE **, DESP * );
int     cdn_cvt( char *, int * );
int     search_field( char *, int *, DESP * );
int     separateAB( char *, char **, char **, int * );
int     del_brace( char ** );
RANGE   *alloc_range( int , char *, int );
void    free_range( RANGE * );
RANGE   *range_and( RANGE *, RANGE * );
RANGE   *range_or( RANGE *, RANGE * );
RANGE   *cvt_and_range( CALC_CELL * );
RANGE   *cvt_or_range( CALC_CELL * );
void    insert_range( RANGE **, RANGE * );
void    sort_cell( CALC_CELL * );
int     val_cmp( CALC_CELL *, CALC_CELL * );
void    add_cell( CALC_CELL **, RANGE *, int  );
void    free_cell( CALC_CELL * );


/***************************************************************************
    이 module에서 구현된 recursive는 다음과 같은 BNF form을 구현한 것이다

    where := (where) | A and B | A or B | atom
     atom := field 조건(>,<,>=,<=,==,!=) 비교값
****************************************************************************/

int	extract_range( char *wclause, RANGE **rg, DESP *dp )
{
	char	*A = NULL, *B = NULL;
	int	logic, rtn;
	RANGE	*rA = NULL, *rB = NULL;

/* where문 뒤에 아무것도 오지않을 경우를 체크하여 syntax error를 return한다. */ 
	if ( wclause == NULL ) {
		glb_err = SYNTAX_ERROR;
		return MY_ERROR;
	}

	if ( del_brace( &wclause ) == MY_ERROR ) return MY_ERROR;

	if ( separateAB( wclause, &A, &B, &logic ) == MY_ERROR ) return MY_ERROR;

	switch( logic ) {

	case AND :
			if ( (rtn = extract_range( A, &rA, dp )) == MY_ERROR ) {
				free_range(rA);
				break;
			}
			if ( (rtn = extract_range( B, &rB, dp )) == MY_ERROR ) {
				free_range(rA);free_range(rB);
				break;
			}
			if ( rA == (RANGE*)~0 && rB == (RANGE*)~0 ) {
				*rg = (RANGE*)~0;break;
			}
			if ( rA == (RANGE*)~0 && rB != (RANGE*)~0 ) {
				*rg = rB;break;
			}
			if ( rA != (RANGE*)~0 && rB == (RANGE*)~0 ) {
				*rg = rA;break;
			}
			*rg = range_and( rA, rB );
			free_range(rA);free_range(rB);
			break;
	case OR :
			if ( (rtn = extract_range( A, &rA, dp )) == MY_ERROR ) {
				free_range(rA);
				break;
			}
			if ( (rtn = extract_range( B, &rB, dp )) == MY_ERROR ) {
				free_range(rA);free_range(rB);
				break;
			}
			if ( rA == (RANGE*)~0 && rB == (RANGE*)~0 ) {
				*rg = (RANGE*)~0;break;
			}
			if ( rA == (RANGE*)~0 && rB != (RANGE*)~0 ) {
				*rg = rB;break;
			}
			if ( rA != (RANGE*)~0 && rB == (RANGE*)~0 ) {
				*rg = rA;break;
			}
			*rg = range_or( rA, rB );
			free_range(rA);free_range(rB);
			break;
	case ATOM :	
			if ( (rtn = extract_atom( A, &rA, dp )) == MY_ERROR ) break;
			*rg = rA;
			break;
	}

	free(A);free(B);
	return rtn;
}

/*************************************************************************
  입력된 문장이 더이상 분해될수 없는 문장인지를 체크하고 atomic이 아니면
  error를 return한다. 또한 atomic한 문장인 경우 각각의 syntax를 체크하고
  정확하고 field가 range를 구할려는 field인 경우 range를 계산하여 돌려
  준다. field가 원하는 것이 아닐경우 range는 NULL을 return한다.
**************************************************************************/
int	extract_atom( char *wclause, RANGE **rg, DESP *dp )
{
	char	delim[3] = { ' ', '\t', '\0' };
	char	fillc;
	char	token[20];
	char	uptoken[20];
	char	*wpos, *value, *tvalue;
	int	field, cdn, fdsize, n, i;

	*rg = NULL;
	wpos = wclause;
	get_token( delim, &wpos, token, 19 );

	name_cvt( uptoken, token );
	if ( search_field( uptoken, &field, dp ) == MY_ERROR ) return MY_ERROR;

	get_token( delim, &wpos, token, 19 );
	if ( cdn_cvt( token, &cdn ) == MY_ERROR ) return MY_ERROR;

	fdsize = ellen[field-1] + 1;
	value = (char*)malloc(fdsize);

	switch( eltype[field-1] ) {

	case 'A' :
		delim[0] = '"';
		delim[1] = '\0';
		get_token( delim, &wpos, value, fdsize - 1 );
		get_token( delim, &wpos, value, fdsize - 1 );
		delim[0] = ' ';delim[1] = '\t';delim[2] = '\0';
		get_token( delim, &wpos, token, 19 );
		break;

	case 'N' :
	case 'Z' :
		*(value+fdsize-1) = '\0';
		tvalue = (char*)malloc(fdsize);		
		get_token( delim, &wpos, tvalue, fdsize - 1 );
		get_token( delim, &wpos, token, 19 );

/* column type이 숫자( Z = 입력되지 않은 앞 부분을 0으로 채운다,
                        N = 입력되지 않은 앞 부분을 공백으로 채운다 )라면 */
                tvalue = skip_white(tvalue);
                if ( eltype[field-1] == 'Z' ) 
                        fillc = '0';
                if ( eltype[field-1] == 'N' ) 
                        fillc = ' '; 
                n = strlen(tvalue) - 1;
                for( i = ellen[field-1]; i > 0; i-- ) {
                        if ( n < 0 ) {
                                *(value + i - 1) = fillc;
                        } else  *(value + i - 1) = *(tvalue + n--);
                }
		free(tvalue);
		break;

	default :
		get_token( delim, &wpos, value, fdsize - 1 );
		get_token( delim, &wpos, token, 19 );
		break;
	}

	if ( *token != '\0' ) {
		glb_err = SYNTAX_ERROR;
		free(value);
		return MY_ERROR;
	}
	
	if ( *index_ele[dp->table][dp->key-1] != field ) {
		free(value);
		*rg = (RANGE*)~0;
		return OK;
	}

	*rg = alloc_range( cdn, value, field );
	free(value);
	return OK;
}

int 	cdn_cvt( char *pt, int *cdn )
{
	if ( (*pt == '>') && (*(pt+1) == '\0') ) {
		*cdn = GT;
		return OK;
	}

	if ( ( *pt == '>' && *(pt+1) == '=' && *(pt+2) == '\0' ) ||
	     ( *pt == '=' && *(pt+1) == '>' && *(pt+2) == '\0' ) ) {
		*cdn = GE;
		return OK;
	}

	if ( *pt == '<' && *(pt+1) == '\0' ) {
		*cdn = LT;
		return OK;
	}

	if ( (*pt == '<' && *(pt+1) == '=' && *(pt+2) == '\0' ) ||
	     (*pt == '=' && *(pt+1) == '<' && *(pt+2) == '\0' ) ) {
		*cdn = LE;
		return OK;
	}

	if ( *pt == '=' && *(pt+1) == '=' && *(pt+2) == '\0' ) {
		*cdn = EQ;
		return OK;
	}

	if ( *pt == '!' && *(pt+1) == '=' && *(pt+2) == '\0' ) {
		*cdn = NE;
		return OK;
	}

	if ( *pt == 'i' && *(pt+1) == 'n' && *(pt+2) == '\0' ) {
		*cdn = IN;
		return OK;
	}

	if ( *pt == 'p' && *(pt+1) == 'o' && *(pt+2) == 's' 
		&& *(pt+3) == '\0' ) {
		*cdn = POS;
		return OK;
	}

	if ( *pt == 'a' && *(pt+1) == 's' && *(pt+2) == 't' 
		&& *(pt+3) == '\0' ) {
		*cdn = AST;
		return OK;
	}

	glb_err = SYNTAX_ERROR;
	return MY_ERROR;
}

int	search_field( char *pt, int *field, DESP *dp )
{
	int	i=0;

	while( file_ele[dp->table][i] != 0 ) {
		if ( strcmp( pt, denames[file_ele[dp->table][i]-1] ) == 0 ) {
			*field = file_ele[dp->table][i];
			return OK;
		}
		i++;
	}

	glb_err = FIELD_NOT_EXIST;
	return MY_ERROR;
}

/* wclause에서는 조건문을 받아들여 이문장이 and나 or로 연결되어 있을 경우
   두문장으로 쪼개어 A,B에 넣어 돌려준다. and나 or로 쪼개어지지 않는 문장
   일 경우, A에 전체문장을 , B에는 NULL을 돌려준다 */
int	separateAB( char *wclause, char **A, char **B, int *logic )
{
	int	n, bcnt = 0;
	int	tlen;

	wclause = skip_white( wclause );
		
	tlen = strlen( wclause );
	n = tlen - 1;
	while(1) {

		if ( *(wclause+n) == ')' ) bcnt++;
		if ( *(wclause+n) == '(' ) bcnt--;

		if ( *(wclause+n) == 'd' && bcnt == 0 ) {
			if ( *(wclause+n+1) == ' ' && *(wclause+n-1) == 'n' &&
			     *(wclause+n-2) == 'a' && *(wclause+n-3) == ' ' ) {
				*A = (char *)malloc( n-2 );
				mov_mem( *A, wclause, n-3 );
				*(*A+n-3) = '\0';
				*B = (char *)malloc( tlen - n - 1 );
				mov_mem( *B, wclause+n+2, tlen - n - 2 );
				*(*B+tlen-n-2) = '\0';
				*logic = AND;
				return OK;
			}
		}

		if ( *(wclause+n) == 'r' && bcnt == 0 ) {
			if ( *(wclause+n+1) == ' ' && *(wclause+n-1) == 'o' &&
			     *(wclause+n-2) == ' ' ) {
				*A = (char *)malloc( n-1 );
				mov_mem( *A, wclause, n-2 );
				*(*A+n-2) = '\0';
				*B = (char *)malloc( tlen - n - 1 );
				mov_mem( *B, wclause+n+2, tlen - n - 2 );
				*(*B+tlen-n-2) = '\0';
				*logic = OR;
				return OK;		
			}
		}

		if ( n == 0 ) {
			if ( bcnt != 0 ) {
				glb_err = BRACE_MISMATCH;
				return MY_ERROR;
			}

			*A = (char*)malloc( tlen + 1 );
			strcpy( *A, wclause );
			*B = (char*)0;
			*logic = ATOM;
			return OK;
		}
		n--;
	}
}

/* 입력된 문장이 맨가 양쪽이 괄호로 대어 있을 경우 이것을 제거하는 역할을
   한다. 추가적으로 양가의 공백및 탭문자등을 제거하기도 한다. 
   양가가 괄호가 아닐경우는 공백및 탭문자만 제거하고 return한다. */
int	del_brace( char **pt )
{
	int	i, len, checkv = 0;

	*pt = skip_white(*pt);
	len = strlen(*pt);

	if ( **pt == '(' && *(*pt+len-1) == ')' ) {

		for( i=1; i < len-1; i++ ) {
			if ( *(*pt+i) == '(' ) checkv++;
			if ( *(*pt+i) == ')' ) checkv--;

			if ( checkv < 0 ) return OK;
		}

		if ( checkv != 0 ) {
			glb_err = BRACE_MISMATCH;
			return MY_ERROR;
		}

		*(*pt+len-1) = '\0';
		(*pt)++;
	}

	return OK;
}


RANGE 	*alloc_range( int cdn, char *value, int field )
{
	int	n, i;
	RANGE	*rg;

	rg = (RANGE*)malloc( sizeof(RANGE) );

	switch( cdn ) {

	case LE :
	case LT :
			rg->start = NULL;
			rg->end = (char*)malloc( strlen(value) + 1 );
			strcpy( rg->end, value );
			break;
	case GT :
	case GE :
			rg->start = (char*)malloc( strlen(value) + 1 );
			strcpy( rg->start, value );
			rg->end = NULL;
			break;
	case EQ :
			rg->start = (char*)malloc( strlen(value) + 1 );
			rg->end = (char*)malloc( strlen(value) + 1 );
			strcpy( rg->start, value );
			strcpy( rg->end, value );
			break;							
	case NE :
			rg->start = NULL;
			rg->end = NULL;
			break;
	case IN :
			free(rg);
			return((RANGE*)~0);
	case POS :
			free(rg);
			return((RANGE*)~0);

/* 이 부분은 문장을 field ast "한글" 처럼 했을때 field에서 "한글"로 시작하는
   모든 record를 찾아준다. 여기서 범위를 설정할때 low bound는 "한글"로
   잡고 uppper bound는 "한글"+~0+0으로 잡는다. 이것으로 "한글"로 시작하는 
   range를 설정할수 있다.*/
        case AST :
                        rg->start = (char*)malloc( ellen[field]+1 );
                        rg->end = (char*)malloc( ellen[field]+1 );
			
                        strcpy( rg->start, value );
                        strcpy( rg->end, value );

			i = strlen(value);
			while( i < ellen[field] ) {
				*((rg->start)+i) = 0;
				*((rg->end)+i) = ~0;
				i++;
			}
			
			*((rg->start)+i) = *((rg->end)+i) = 0;
                        break;                     
	}

	rg->next = NULL;
	return( rg );
}


void	free_range( RANGE *rg )
{
	if ( rg == NULL ) return;

	if ( rg->next != NULL ) 
		free_range( rg->next );

	free( rg->start );
	free( rg->end );
	free( rg );
	return;
}


RANGE	*range_and( RANGE *a, RANGE *b )
{
	CALC_CELL *head = NULL;	
	RANGE	*rg;

	rg = a;
	while( rg != NULL ) {
		add_cell( &head, rg, 1 );
		rg = rg->next;
	}

	rg = b;
	while( rg != NULL ) {
		add_cell( &head, rg, 2 );
		rg = rg->next;
	}

	sort_cell( head );

	rg = cvt_and_range( head );

	free_cell( head );
	return( rg );
}


RANGE	*range_or( RANGE *a, RANGE *b )
{
        CALC_CELL *head = NULL; 
        RANGE   *rg;

        rg = a;
        while( rg != NULL ) {
                add_cell( &head, rg, 1 );
                rg = rg->next;
        }

        rg = b;
        while( rg != NULL ) {
                add_cell( &head, rg, 2 );
                rg = rg->next;
        }

        sort_cell( head );

        rg = cvt_or_range( head );

        free_cell( head );
        return( rg );
}
	
RANGE	*cvt_and_range( CALC_CELL *head )
{
	CALC_CELL *cc;
	CALC_CELL *start, *end;
	RANGE	*top = NULL, *trg; 
	int	curr_wh;
	int	state = S_STATE;

	cc = head;
	while( cc != NULL ) {

		switch ( state ) {

		case S_STATE :
			if ( cc->side == RIGHT ) {
				curr_wh = cc->whichfd;
				state = R_OTHER_WH;
				break;
			}
			break;
		
		case R_OTHER_WH :
			if ( cc->side == LEFT && cc->whichfd == curr_wh ) {
				state = S_STATE;
				break;
			}
			if ( cc->side == RIGHT && cc->whichfd != curr_wh ) {
				start = cc;
				state = L_WH;
				break;
			} 

		case L_WH :
			if ( cc->side == LEFT ) {
				if ( cc->whichfd == curr_wh ) {
					end = cc;
					state = S_STATE;
				} else {
					end = cc;
					state = R_OTHER_WH;
				}

				trg = (RANGE*)malloc(sizeof(RANGE));
				if ( start->value == NULL ) {
					trg->start = NULL;
				} else {
					trg->start = (char*)malloc( strlen(start->value)+1 );
					strcpy( trg->start, start->value );
				}
				if ( end->value == NULL ) {
					trg->end = NULL;
				} else {
					trg->end = (char*)malloc( strlen(end->value)+1 );
					strcpy( trg->end, end->value );
				}
				trg->next = NULL;

				insert_range( &top, trg );
				break;
			}
		}
		cc = cc->next;
	}

	return( top );
}

RANGE   *cvt_or_range( CALC_CELL *head )
{
        CALC_CELL *cc;
        CALC_CELL *start, *end;
        RANGE   *top = NULL, *trg; 
        int     count = 0;
        int     state = S_STATE;

        cc = head;
        while( cc != NULL ) {

                switch ( state ) {

                case S_STATE :
                        if ( cc->side == RIGHT ) {
                                state = L_OUTER;
				start = cc;
                                break;
                        }
                        break;
                
                case L_OUTER :
                        if (  count == 0 && cc->side == LEFT ) {
				end = cc;
                                state = S_STATE;

				trg = (RANGE*)malloc(sizeof(RANGE));
				if ( start->value == NULL ) {
					trg->start = NULL;
				} else {
					trg->start = (char*)malloc( strlen(start->value)+1 );
					strcpy( trg->start, start->value );
				}
				if ( end->value == NULL ) {
					trg->end = NULL;
				} else {
					trg->end = (char*)malloc( strlen(end->value)+1 );
					strcpy( trg->end, end->value );
				}
				trg->next = NULL;

				insert_range( &top, trg );
				break;
                        }
                        if ( cc->side == RIGHT ) count++;
			if ( cc->side == LEFT ) count--;
			break;
		}
		cc = cc->next;
	}

	return( top );
}


void	insert_range( RANGE **top, RANGE *rg )
{
	RANGE *tmp;

	tmp = *top;
	if ( *top == NULL ) {
		*top = rg;
		return;
	}

	while( tmp->next != NULL ) tmp = tmp->next;

	tmp->next = rg;
	return;
}

void	sort_cell( CALC_CELL *cc )
{
	CALC_CELL *firstp, *secondp;
	char	wtmp, stmp;
	char	*vtmp;

	firstp = cc;
	while( firstp != NULL ) {
		secondp = firstp->next;
		while( secondp != NULL ) {

			if ( val_cmp( firstp, secondp ) > 0) {
				wtmp = firstp->whichfd;
				stmp = firstp->side;
				vtmp = firstp->value;
				firstp->whichfd = secondp->whichfd;
				firstp->side = secondp->side;
				firstp->value = secondp->value;
				secondp->whichfd = wtmp;
				secondp->side = stmp;
				secondp->value = vtmp;
			}
			secondp = secondp->next;
		}
		firstp = firstp->next;	
	}
}

int	val_cmp( CALC_CELL *fst, CALC_CELL *snd )
{
	if ( (fst->side == RIGHT && fst->value == NULL) || 
             (snd->side == LEFT && snd->value == NULL )	 )
		return( -1 );

	if ( (fst->side == LEFT && fst->value == NULL ) ||
	     (snd->side == RIGHT && snd->value == NULL ) )
		return( 1 );

	return( strcmp( fst->value, snd->value ) );
}

void	add_cell( CALC_CELL **cc, RANGE *rg, int id )
{
	CALC_CELL *tail, *tmp;

	tail = *cc;
	if ( tail != NULL ) 
		while( tail->next != NULL ) tail = tail->next;			

	tmp = (CALC_CELL*)malloc( sizeof(CALC_CELL) );
	if ( rg->start == NULL ) {
		tmp->value = NULL;
	} else {
		tmp->value = (char*)malloc( strlen(rg->start) + 1 );
		strcpy( tmp->value, rg->start );
	}
	tmp->whichfd = id;
	tmp->side = RIGHT;
	tmp->next = NULL;

	if ( *cc == NULL ) 
		*cc = tmp;
	else 
		tail->next = tmp;

	tail = tmp;

	tmp = (CALC_CELL*)malloc( sizeof(CALC_CELL) );
	if ( rg->end == NULL ) {
		tmp->value = NULL;
	} else {
		tmp->value = (char*)malloc( strlen(rg->end) + 1 );
		strcpy( tmp->value, rg->end );
	}
	tmp->whichfd = id;
	tmp->side = LEFT;
	tmp->next = NULL;

	tail->next = tmp;
}


void	free_cell( CALC_CELL *cc )
{
	if ( cc == NULL ) return;

	if ( cc->next != NULL ) 
		free_cell( cc->next );

	free( cc->value );
	free( cc );
	return;
}
