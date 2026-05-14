
/* $Log: TF_wclause.c,v $
 * Revision 1.1  1995/11/06  06:02:57  satan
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

extern	char 	*skip_white( char * );

/***************************************************************************
    이 module에서는 조건문에 따라서 읽혀진 buf의 내용을 검사하여 조건에
   만족하면 true(1)을 아니면 false(0)를 돌려준다.
****************************************************************************/
int	TF_wclause( DESP *dp, char *wclause, char *buf )
{
	char	*A = NULL, *B = NULL;
	int	logic, rtn;

	if ( wclause == NULL ) return(1);

	if ( del_brace( &wclause ) == MY_ERROR ) return MY_ERROR;

	if ( separateAB( wclause, &A, &B, &logic ) == MY_ERROR ) return MY_ERROR;

	switch( logic ) {

	case AND :
			if ( TF_wclause( dp, A, buf ) && 
					TF_wclause( dp, B, buf ) ) 
				rtn = 1;
			else    rtn = 0;
			break;
	case OR :
			if ( TF_wclause( dp, A, buf ) || 
					TF_wclause( dp, B, buf ) ) 
				rtn = 1;
			else    rtn = 0;
			break;
	case ATOM :	
			rtn =  TF_atom( dp, A, buf );
			break;
	}

	free(A);free(B);
	return rtn;
}

int	TF_atom( DESP *dp, char *wclause, char *buf )
{
	char	delim[3] = { ' ', '\t', '\0' };
	char	token[20];
	char	uptoken[20];
	char	*wpos, *value, *fbuf;
	char	*cvalue;
	int	field, cdn, fdsize, rtn;
	char	*opt, *ipt, *ocmp;

	wpos = wclause;
	get_token( delim, &wpos, token, 19 );

	name_cvt( uptoken, token );
	search_field( uptoken, &field, dp );

	get_token( delim, &wpos, token, 19 );
	cdn_cvt( token, &cdn );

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

	default :
		get_token( delim, &wpos, value, fdsize - 1 );
		get_token( delim, &wpos, token, 19 );
		break;
	}

	fbuf = buf+epos( field, file_ele[dp->table] );

	switch( cdn ) {

	case EQ :
		cvalue = skip_white(value);
		fbuf = skip_white(fbuf);
		if ( strncmp( fbuf, cvalue, fdsize - 1 ) == 0 )   
			rtn = 1;
		else 	rtn = 0;
		break;

	case NE :
		if ( strncmp( fbuf, value, fdsize - 1 ) != 0 )   
			rtn = 1;
		else 	rtn = 0;
		break;

	case GT :
		if ( strncmp( fbuf, value, fdsize - 1 ) > 0 )   
			rtn = 1;
		else 	rtn = 0;
		break;

	case GE :
		if ( strncmp( fbuf, value, fdsize - 1 ) < 0 )
			rtn = 0;
		else 	rtn = 1;
		break;

	case LT :
		if ( strncmp( fbuf, value, fdsize - 1 ) < 0 )
			rtn = 1;
		else 	rtn = 0;
		break;

	case LE :
		if ( strncmp( fbuf, value, fdsize - 1 ) > 0 )
			rtn = 0;
		else 	rtn = 1;
		break;

	case IN :
		opt = fbuf;
		ipt = value;

		while( *opt != '\0' ) {
			if ( *opt == *ipt ) {
				ocmp = opt;
				while( *ocmp == *ipt ) {
					if ( *ipt  == '\0' ) break;
					ocmp++;ipt++;
				}
				if ( *ipt == '\0' ) {
					free(value);
					return(1);
				}
				ipt = value;
			}
			opt++;
		}

		free(value);
		return(0);

	case POS :
		opt = fbuf;
		ipt = value;

		while( *opt != '\0' ) {
			if ( (*opt != *ipt) && ( *ipt != '?' ) ) {
				free(value);
				return(0);
			}
			opt++;ipt++;
		}					
		
		free(value);
		return(1);

	case AST :
		if ( strncmp( fbuf, value, strlen(value) ) == 0 )   
			rtn = 1;
		else	rtn = 0;
		break;
	}

	free(value);
	return(rtn);
}

