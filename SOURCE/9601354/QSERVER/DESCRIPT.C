
/* $Log: descriptor.c,v $
 * Revision 1.1  1995/11/06  06:03:00  satan
 * Initial revision
 *
*/

#include <stdio.h>
#include "descriptor.h"

/* 한번에 open할 수 있는 execsql수를 가리킨다.  프로그램 디자인상
   실제로 open할수 있는 최대수는 ddl에 define된 table수 만큼이다. */
#define		DESP_NUM	30

DESP	desp_pool[DESP_NUM];

void	desp_init()
{
	int	i;

	for( i=0; i < DESP_NUM; i++ )
		desp_pool[i].fcode = 0;
}

DESP	*alloc_desp()
{
	int	i;

	for( i=0; i < DESP_NUM; i++ ) 
		if ( desp_pool[i].fcode == 0 ) {
			desp_pool[i].table = 0;
			desp_pool[i].key = 0;
			desp_pool[i].fieldp = NULL;
			desp_pool[i].rangep = NULL;
			desp_pool[i].where = NULL;
			return( &desp_pool[i] );
		}
	return NULL;
}


void	free_desp( DESP *dp )
{
	dp->fcode = 0;
}

DESP	*int_to_desp( int a )
{
	return( &desp_pool[a] );
}

int	desp_to_int( DESP *a )
{
	int	i;

	for( i=0; i < DESP_NUM; i++ )
		if ( &desp_pool[i] == a ) return i;
}
