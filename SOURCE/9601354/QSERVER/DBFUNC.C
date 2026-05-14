
/* $Log: dbfunc.c,v $
 * Revision 1.1  1995/11/06  06:02:57  satan
 * Initial revision
 *
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "../dbms/ddldef.h"
#include "../dbms/qdcomm.h"

#define         MAX( x, y )     (((x) >= (y)) ? (x) : (y))

extern	int	glb_err; /* 상세한 error정보를 저장한다. */
extern  int     qserver_id; 

static	char	*buf;  /* qserver와 dbms간에 data를 주고받는 buffer */
int	max_rcd_size; /* qserver와 dbms간에 한번에 주고받는 data의 크기
			 message의 head size는 제외되어 있다 */

char    *fifoname[] = { "qserver0.fifo",
                        "qserver1.fifo",
                        "qserver2.fifo",
                        "qserver3.fifo",
                        "qserver4.fifo",
                        "qserver5.fifo",
                        "qserver6.fifo",
                        "qserver7.fifo",
                        "qserver8.fifo",
                        "qserver9.fifo",
                        "qserver10.fifo",
                        "qserver11.fifo",
                        "qserver12.fifo",
                        "qserver13.fifo",
                        "qserver14.fifo",
                        "qserver15.fifo"
                        };

int	dbms_fd;
int	qserver_fd;

void	qs_receive();
void	qs_send();
void    bytecopy();

int	add_rcd( int f, char *bf )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = ADD_RCD;
	(((MSG_HEAD *)buf)->filen) = f;
	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( tmpbuf, bf, rlen(f) );

	qs_send( buf );
	qs_receive( buf );

	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	find_rcd( int f, int k, char *key, char *bf )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = FIND_RCD;
	(((MSG_HEAD *)buf)->filen) = f;
	(((MSG_HEAD *)buf)->keyn) = k;
	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( tmpbuf, key, klen(f, k) );

	qs_send( buf );
	qs_receive( buf );

	bytecopy( bf, tmpbuf, rlen(f) );
	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	verify_rcd( int f, int k, char *key )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = VERIFY_RCD;
	(((MSG_HEAD *)buf)->filen) = f;
	(((MSG_HEAD *)buf)->keyn) = k;
	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( tmpbuf, key, klen(f, k) );

	qs_send( buf );
	qs_receive( buf );

	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	first_rcd( int f, int k, char *bf )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = FIRST_RCD;
	(((MSG_HEAD *)buf)->filen) = f;
	(((MSG_HEAD *)buf)->keyn) = k;

	qs_send( buf );
	qs_receive( buf );

	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( bf, tmpbuf, rlen(f) );
	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	last_rcd( int f, int k, char *bf )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = LAST_RCD;
	(((MSG_HEAD *)buf)->filen) = f;
	(((MSG_HEAD *)buf)->keyn) = k;

	qs_send( buf );
	qs_receive( buf );

	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( bf, tmpbuf, rlen(f) );
	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	next_rcd( int f, int k, char *bf )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = NEXT_RCD;
	(((MSG_HEAD *)buf)->filen) = f;
	(((MSG_HEAD *)buf)->keyn) = k;

	qs_send( buf );
	qs_receive( buf );

	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( bf, tmpbuf, rlen(f) );
	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	prev_rcd( int f, int k, char *bf )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = PREV_RCD;
	(((MSG_HEAD *)buf)->filen) = f;
	(((MSG_HEAD *)buf)->keyn) = k;

	qs_send( buf );
	qs_receive( buf );

	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( bf, tmpbuf, rlen(f) );
	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	rtn_rcd( int f, char *bf )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = RTN_RCD;
	(((MSG_HEAD *)buf)->filen) = f;
	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( tmpbuf, bf, rlen(f) );

	qs_send( buf );
	qs_receive( buf );

	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	del_rcd( int f )
{
	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = DEL_RCD;
	(((MSG_HEAD *)buf)->filen) = f;

	qs_send( buf );
	qs_receive( buf );

	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

int	seqrcd( int f, char *bf )
{
	char	*tmpbuf;

	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = SEQRCD;
	(((MSG_HEAD *)buf)->filen) = f;

	qs_send( buf );
	qs_receive( buf );

	tmpbuf = (buf+sizeof(MSG_HEAD));
	bytecopy( bf, tmpbuf, rlen(f) );
	glb_err = (((MSG_HEAD *)buf)->fcode);
	return( (((MSG_HEAD *)buf)->info) );
}

void	db_cls()
{
	(((MSG_HEAD *)buf)->info) = qserver_id;
	(((MSG_HEAD *)buf)->fcode) = DB_CLS;

	qs_send( buf );
	qs_receive( buf );
}

void	bytecopy( char *dst, char *src, int count )
{
	while(count--) 
		*dst++ = *src++;
}

void	qs_receive( char *buffer )
{
	low_receive( qserver_fd, buffer );
}


void	qs_send( char *buffer )
{
	low_send( dbms_fd, buffer );
}

void	dbfunc_init()
{
        int     tsize = 0, i = 0;
	char	fifopath[128];
	char	filepath[128];
	char	dbmsfifo[128];

#define		PERMS		0755

/* file 디렉토리가 있는지 보고 없으면 만든다 */
        strcpy( filepath, DATA_DIR );strcat( filepath, "/file" );
        if ( access( filepath, F_OK ) ) {
                if(mkdir(filepath, PERMS)){ 
                        printf("\nCan't make a file directory, so can't proceed");
                        exit();
                }
        }

	strcpy( fifopath, DATA_DIR );strcat( fifopath, "/fifo/" );
	strcpy( dbmsfifo, DATA_DIR );strcat( dbmsfifo, "/fifo/dbms.fifo" );

/* 정의된 각 table의 record size를 조사하여, 그 중 가장 큰 record size를
   구해 Qserver와 DBMS간에 통신시 통신하는 message의 크기로 사용한다. */

        while( file_ele[i] ) {
                tsize = MAX( tsize, rlen(i) );
                i++;
        }

        max_rcd_size = tsize;

        buf = (char *)malloc( max_rcd_size + sizeof(MSG_HEAD) );

	dbms_fd = open(dbmsfifo, O_WRONLY);
        if ( dbms_fd == -1 ) {
                printf("\nCan't open dbms.fifo!!! in qserver%d", qserver_id );
                exit();
        }

	strcat(fifopath, fifoname[qserver_id]);
	qserver_fd = open(fifopath, O_RDONLY);
        if ( qserver_fd == -1 ) {
		printf("\nCan't open qserver.fifo!!!");
                exit();
        }
}


