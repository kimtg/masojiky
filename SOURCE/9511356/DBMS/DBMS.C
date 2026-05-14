/*
	DBMS.C : DBMS server의 main루틴이다. 이 부분은 Query server에서
 		 message를 받아 dbms의 각subfunction으로 multiplexing하는 기능을
		 한다.
*/

/* Qserver와 DBMS간에 통신을 하는 message의 format */

/* Qserver와 message를 주고받을때의 내부 구조

type MSG_HEAD

Qserver --> DBMS : +---------------------------------------------+
		   | process ID | function code | file n | key n | + record
		   +---------------------------------------------+
				    
DBMS --> Qserver : +---------------------------------------------+
		   | error code |  error code   | empty  | empty | + record
		   +---------------------------------------------+
				    detail
*/

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include "errdef.h"
#include "cdata.h"
#include "qdcomm.h"

#define         MAX( x, y )     (((x) >= (y)) ? (x) : (y))

/* dbms와 qserver와 data를 주고받을때 편리성을 위하여 주고받는 record중에서
   가장 큰 size로 항상 data를 받는다. 이값을 저장하는 변수 */ 
extern  int     max_rcd_size;

extern  int     qserver_fd[];
extern  int     dbms_fd;
extern  int     manage_fd;

char	*buf;	/* DBMS와 Qserver간에 정보를 주고 받는 globle buffer */

void	initialize();
int	funcmultiplexing();
void	receive();
void	send();
static	void	sig_handler(int);


main()
{
	int	pid;

	initialize();

	for(;;)	{
		receive(buf); /* 도착한 message가 없으면 계속해서 waiting
				    한다 */

		pid = (((MSG_HEAD *)buf)->info);
		funcmultiplexing(buf);

		send( pid, buf );
	}
}


int	funcmultiplexing( buffer )
char	*buffer;
{

/* 여기의 define문은 입력을 단순하게 하기위하여 정의한 것이다. */

#define		PID		(((MSG_HEAD *)buffer)->info)
#define		ERR_CODE	(((MSG_HEAD *)buffer)->info)
#define		FCODE		(((MSG_HEAD *)buffer)->fcode)
#define		FILEN		(((MSG_HEAD *)buffer)->filen)
#define		KEYN		(((MSG_HEAD *)buffer)->keyn)
#define		PT_DATA         (buffer+sizeof(MSG_HEAD))

	int     retcode;

/* call한 Qserver를 identfy한다. 이값마다의 고유의 state를 btree모듈에서
   가지고 있어 한번 search한 상태를 계속해서 process마다 가지고 있다. */
	currproc = PID;

	switch( FCODE ) {

	case ADD_RCD :	retcode = add_rcd( FILEN, PT_DATA );
			break;

	case FIND_RCD :	retcode = find_rcd( FILEN, KEYN, PT_DATA, PT_DATA );
			break;

	case VERIFY_RCD : retcode = verify_rcd( FILEN, KEYN, PT_DATA );
			  break;

	case FIRST_RCD :  retcode = first_rcd( FILEN, KEYN, PT_DATA );
			  break;

	case LAST_RCD :   retcode = last_rcd( FILEN, KEYN, PT_DATA );
			  break;

	case NEXT_RCD :   retcode = next_rcd( FILEN, KEYN, PT_DATA );
			  break;

	case PREV_RCD :   retcode = prev_rcd( FILEN, KEYN, PT_DATA );
			  break;

	case RTN_RCD :	retcode = rtn_rcd( FILEN, PT_DATA );
			break;

	case DEL_RCD :	retcode = del_rcd(FILEN);
			break;

	case SEQRCD :   retcode = seqrcd( FILEN, PT_DATA );
			break;

	case DB_CLS :	db_cls();

	default :	printf("\n WARING!!! : call a not exist function");

	}

	if ( retcode == ERROR) FCODE = errdetail;

	ERR_CODE = retcode;
}

void	receive( char *buf )
{
	low_receive( dbms_fd, buf );
}


void	send( int pid, char *buf )
{
	if ( pid == MANAGER ) 
		low_send( manage_fd, buf );
	else 
		low_send( qserver_fd[pid], buf );
}

void	initialize()
{
	int	tsize = 0, i = 0;

	if ( signal( SIGUSR1, sig_handler ) == SIG_ERR ) {
		printf("\n can't catch SIGUSR1");
		exit();
	}

/* 정의된 각 table의 record size를 조사하여, 그 중 가장 큰 record size를
   구해 Qserver와 DBMS간에 통신시 통신하는 message의 크기로 사용한다. */

	while( file_ele[i] ) {
		tsize = MAX( tsize, rlen(i) );
		i++;
	}

	max_rcd_size = tsize;

	buf = (char *)malloc( max_rcd_size + sizeof(MSG_HEAD) );

	qdcomm_init();
	db_open();
}

void	sig_handler( int signo )
{
	if ( signo == SIGUSR1 ) {
		db_cls();
		printf("\n dbms shutdown safely!!!\n");
		exit();
	}
}

