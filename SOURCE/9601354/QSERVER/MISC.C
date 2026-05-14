
/* $Log: misc.c,v $
 * Revision 1.1  1995/11/06  06:02:57  satan
 * Initial revision
 *
*/

/* 여기에 정의되는 함수들은 원래 Cdata base development에 있는 함수들인데 
   dbms에서 data및 index file을 직접 access하는 평션들은 그냥두고 프로그램을
   짜는데 유용한 평션이나 완전히 독립된 평션들은 속도와 사용의 편리성등을 
   고려하여 dbms와 qserver와 client에 각각 똑같은 function을 둔다. 
   qserver에서는 여기에 그 평션들을 모아 놓았다 */

#include "../dbms/ddldef.h"
#include "../dbms/errdef.h"

void    get_token( char *, char **, char *, int  );
int rcd_column_fill( char *, int , int , char * );
char    *skip_white(char *);
int klen( int , int  );
int rlen( int );
int epos( int, int *);
void init_rcd( int, char *);
void clrrcd( char*, int *);
int filename( char* );
void name_cvt( char*, char*);
void mov_mem( char*, char*, int);


/* cmdpos가 가리키는 string을 parsing하여 token을 return한다. 여기서 
   input parameter는 
		delim = delimeter로 사용될 strings
		cmdpos = parsing할 문장을 가리키는 포인터
		token = token이 return되는 포인터
		tkmlen = token이 저장할수 있는 maximum값
			( sting의 맨끝 '\0'은 제외한 길이)
*/
void    get_token( char *delim, char **cmdpos, char *token, int tkmlen )
{
        int     i = 0;

        while( **cmdpos != '\0' ) {
                if ( strchr( delim, **cmdpos ) ) {
                        while( strchr( delim, **cmdpos ) ) {
				if ( **cmdpos == '\0' ) break;

				(*cmdpos)++;
			}
                        *(token+i) = '\0';
                        return;
                }

		if ( i < tkmlen ) {
	                *(token+i) = **cmdpos;
       		         i++;
		}
                (*cmdpos)++;
        }

        *(token+i) = '\0';
}


/* record buffer와 그 record에서 setting하기를 원하는 column number, 
   setting할 값을 가지고 이 평션을 부르면 해당하는 column을 data로
   채워준다. data는 NULL문자열을 받아들이지 않는다.*/

int rcd_column_fill( char *rcdbf, int tb, int column, char *data )
{ 
	char	*pt, fillc;
	int	i, n;

	pt = rcdbf + epos( column, file_ele[tb] );

/* column type이 숫자( Z = 입력되지 않은 앞 부분을 0으로 채운다,
   			N = 입력되지 않은 앞 부분을 공백으로 채운다 )라면 */	
	if ( eltype[column-1] == 'Z' || eltype[column-1] == 'N' ) {
	
		data = skip_white(data);
		if ( eltype[column-1] == 'Z' ) 
			fillc = '0';
		if ( eltype[column-1] == 'N' ) 
			fillc = ' '; 
		n = strlen(data) - 1;
		for( i = ellen[column-1]; i > 0; i-- ) {
			if ( n < 0 ) {
				*(pt + i - 1) = fillc;
			} else  *(pt + i - 1) = *(data + n--);
		}
	}

/* column type이 영숫자(alphanumeric)라면 */
	if ( eltype[column-1] == 'A' ) {
		for( i=0; i < ellen[column-1]; i++ ) {
			if ( *(data + i) == '\0' ) break;
			*(pt + i) = *(data + i);
		}
	}
}


char	*skip_white(char *pt)
{
	int	n;
	char	*tpt;

	tpt = pt;
/* 앞의 공백문자 제거 */
	while( *tpt == ' ' || *tpt == '\t' ) tpt++;

/* 뒤의 공백문자 제거 */
	n = strlen(tpt) - 1;
	while( *(tpt + n) == ' ' || *(tpt + n) == '\t' ) {
		n--;
	}
	*(tpt + n + 1) = '\0';

	return tpt;
}


/* ----------- compute key length ------------------------- */
int klen( int f, int k )
{
	return( epos(0, index_ele[f][k-1]) );
}

/* ----------- compute file record length ----------------- */
int rlen(f)
int f;
{
        return epos(0, file_ele [f]);
}

/* -------- compute relative position of
                                a data element within a record -----*/
int epos(el, list)
int el;                 /* element number */
int *list;              /* record element list */
{
        int len = 0;

        while (el != *list)
                len += ellen [(*list++)-1] + 1;
        return len;
}

/* ---------- initialize a file record buffer ------------ */
void init_rcd(f, bf)
int f;                  /* file number */
char *bf;               /* buffer */
{
        clrrcd(bf, file_ele[f]);
}

/* -------- set a generic record buffer to blanks --------- */
void clrrcd(bf, els)
char *bf;               /* buffer */
int *els;               /* data element list */
{
        int ln, i = 0, el;
        char *rb;

        while (*(els + i))      {
                el = *(els + i);
                rb = bf + epos(el, els);
                ln = ellen [el - 1];
                while (ln--)
                        *rb++ = ' ';
                *rb = '\0';
                i++;
        }
}

/*
 * Convert a file name into its file token.
 * Return the token,
 * or ERROR if the file name is not in the schema.
 */
int filename(fn)
char *fn;
{
        char fname[32];
        int f;
        void name_cvt();

        name_cvt(fname, fn);
        for (f = 0; dbfiles [f]; f++)
                if (strcmp(fname, dbfiles [f]) == 0)
                        break;
        if (dbfiles [f] == 0)   
                return MY_ERROR;
        
        return f;
}

/* ----------- convert a name to upper case ---------- */
void name_cvt(c2, c1)
char *c1, *c2;
{
        while (*c1)     {
                *c2 = toupper(*c1);
                c1++;
                c2++;
        }
        *c2 = '\0';
}

/* ---------- Move a block -------- */
void mov_mem( d, s, l)
char *d, *s;
int l;
{
        if (d > s)
                while (l--)
                        *(d + l) = *(s + l);
        else
                while (l--)
                        *d++ = *s++;
}


