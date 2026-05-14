
/* $Log: qsqdcomm.c,v $
 * Revision 1.1  1995/11/06  06:03:00  satan
 * Initial revision
 *
*/

/*
	QDCOMM.C : 이 file은 Query server와 DBMS와의 통신을 담당하는 module이다
		   이 부분은 communication 방법을 abstraction하므로써 다른
		   프로그램 환경으로의 전환시 이 부분만 그 환경에 맞게 재
		   coding하면 되게 구현한다.
		   현재는 UNIX상의 환경과 MS-WINDIWS상의 환경, 두 가지를
		   지원하는 것으로 한다.
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "../dbms/qdcomm.h"

/* dbms와 qserver와 data를 주고받을때 편리성을 위하여 주고받는 record중에서
   가장 큰 size로 항상 data를 받는다. 이값을 저장하는 변수 */ 
extern int max_rcd_size; 

void	low_send( int fd, char *buf )
{
        int     count;

        count = write( fd, buf, max_rcd_size + sizeof(MSG_HEAD) );
        if ( count == -1 ) {
                printf("\n during sending a data to a fifo, a error occur ");
                exit();
        }

}

void	low_receive( int fd, char *buf )
{
	int	count;

	count = read( fd, buf, max_rcd_size + sizeof(MSG_HEAD) );
	if ( count == -1 ) {
		printf("\n during receiving a data from a fifo, a error occur ");
		exit();
	}
}
