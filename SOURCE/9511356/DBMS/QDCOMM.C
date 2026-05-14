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
#include "qdcomm.h"

#define         PERMS           0666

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

int     qserver_fd[QSERVER_NUM];
int     dbms_fd;
int     manage_fd;
int     max_rcd_size;   /* 여러 table중에서 record size가 가장 큰 값을 저장
                           한다. */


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

int     qdcomm_init()
{       
        int     i;
        char    tstr[200];
        char    nstr[200];

/* Qserver와 DBMS간에 통신을 하기위하여 FIFO를 사용하는데 여기서는 FIFO가
   존재한는지를 check하고 만약존재하지 않으면 FIFO를 만든다. 
   만들어진 fifo를 read와 write로 open한다. 여기서 read/write로 두번
open하는
   것은 dbms나 qserver중 하나가 죽어도 다른 process가 영향을 받지않게
하기위해
   서다 */

        strcpy(nstr, FIFOPATH);
        strcpy(tstr, nstr);

        if (access(MANAGEFIFO, F_OK)) {
                if(mkfifo(MANAGEFIFO, PERMS)){ 
                        printf("\nCan't make fifos, so can't proceed");
                        exit();
                }
        }       
        manage_fd = open(MANAGEFIFO, O_RDWR);
        if ( manage_fd == -1 ) {
                printf("\nCan't open manage.fifo!!!");
                exit();
        }
        

        if (access(DBMSFIFO, F_OK)) {
                if(mkfifo(DBMSFIFO, PERMS)){ 
                        printf("\nCan't make fifos, so can't proceed");
                        exit();
                }
        }       
        dbms_fd = open(DBMSFIFO, O_RDWR);
        if ( dbms_fd == -1 ) {
                printf("\nCan't open dbms.fifo!!!");
                exit();
        }

        for( i = 0; i < QSERVER_NUM; i++ ) { 
                strcpy(tstr, nstr);
                if (access((const char*)strcat(tstr, fifoname[i]),F_OK)) {
                        if(mkfifo(tstr, PERMS)){ 
                                printf("\nCan't make fifos, so can't proceed");
                                exit();
                        }
                }
                qserver_fd[i] = open(tstr, O_RDWR);
                        if ( qserver_fd[i] == -1 ) {
                                printf("\nCan't open qserver.fifo!!!");
                                exit();
                        }
        }
}

