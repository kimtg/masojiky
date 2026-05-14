
/* QDCOMM.H
   : 이 파일의 목적은 Query server와 DBMS간이 원할한 통신을 위하여 공통적으로
     가지는 globle변수 및 define문을 정의한다.
*/

/* Query server을 identify하기 위한 define문
   이 define문은 DBMS와 Query server간에 data를 주고받을때 상대방의 process를
   지칭하기 위하여 쓰인다. */

#define		QSERVER0	0
#define		QSERVER1	1
#define		QSERVER2	2
#define		QSERVER3	3
#define		QSERVER4	4
#define		QSERVER5	5
#define		QSERVER6	6
#define		QSERVER7	7
#define		QSERVER8	8
#define		QSERVER9	9
#define		QSERVER10	10
#define		QSERVER11	11
#define		QSERVER12	12
#define		QSERVER13	13
#define		QSERVER14	14
#define		QSERVER15	15

#define		QSERVER_NUM	16	/* 지원하는 전체 Query server(즉
					   clients들의 수 */
#define		MANAGER		1000

/* function identfy code :
   Query server는 DBMS에 function call을 요구하게 되는데 Query server와
   DBMS는 서로 다른 process이므로 function pointer를 넘길 수 없다.
   그래서 공통적으로 통하는 code를 선언하고 이것을 통하여 서로 어떤 function
   을 지칭하는지를 알게 한다.
*/

#define		ADD_RCD		0
#define		FIND_RCD	1
#define		VERIFY_RCD	2
#define		FIRST_RCD	3
#define		LAST_RCD	4
#define		NEXT_RCD	5
#define		PREV_RCD	6
#define		RTN_RCD		7
#define		DEL_RCD		8
#define		SEQRCD		9
#define		DB_CLS		10

#define		FUNC_NUM	11 /* 지원하는 전체 평션수를 나타낸다 */

/* DB_OPEN : 이것은 db를 초기화하는 프로그램에서 사용한다.
   RCD_FILL, EPOS, RLEN, INIT_RCD, CLRRCD : 이것은 datafile이나
   index file을 건드리지 않으므로 Query server에서도
   똑같은 function을 만들어 사용하자 */


/* Qserver와 message를 주고받을때의 내부 구조

Qserver --> DBMS : +---------------------------------------------+
                   | process ID | function code | file n | key n | + record
                   +---------------------------------------------+
                                    
DBMS --> Qserver : +---------------------------------------------+
                   | error code |  error code   | empty  | empty | + record
                   +---------------------------------------------+
                                    detail
*/

/* Qserver <==> DBMS로 보내는 message format */
typedef	struct {
	int	info;		/* Qserver ==> DBMS 일때, process id
				   DBMS ==> Qserver 일때, error code */
	int	fcode;		/* function code */
	int	filen;		/* file 번호 */
	int	keyn;		/* index key 번호 */
	} MSG_HEAD;

/* 각 client와 server가 통신을 하기위하여 서로알아야 하는 정보를 정의한다.*/
#define		MANAGEFIFO	"/usr/database/fifo/manage.fifo"
#define 	DBMSFIFO	"/usr/database/fifo/dbms.fifo"
#define		FIFOPATH	"/usr/database/fifo/" 
#define		DBDATAPATH	"/usr/database/data/"
