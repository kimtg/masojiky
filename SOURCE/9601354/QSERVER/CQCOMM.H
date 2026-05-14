
/* $Log: cqcomm.h,v $
 * Revision 1.1  1995/11/06  06:03:03  satan
 * Initial revision
 *
*/

/* client와 qserver는 서로 다른 머신에 존재하기 때문에 head file을 공유할 
   경우 data type의 사이즈가 머신마다 다를수 있다. 그러므로 머신마다의 
   data type의 사이즈를 맞추어주는 것이 필요하고 아래와 같은 선언을 이용하여
   이 문제를 해결한다. */

typedef	char	BYTE;
typedef short	WORD16;
typedef	int	WORD32;

/* qserver가 받아들이는 명령어 code */

#define		INIT		1
#define		EXECSQL		2
#define		CLOSESQL	3
#define		GETPAGE		4
#define		SETPOSITION	5
#define		CLOSEDBMS	6

/* get_page이 실행시 옵션의 정의 */
#define		FIRST		0x10
#define		LAST		0x11
#define		NEXT		0x12
#define		PREV		0x13

/* setposition실행시 옵션의 정의 */
#define		DB_SEEK_SET	1
#define		DB_SEEK_CUR	2
#define		DB_SEEK_END	3


typedef	struct	{

	WORD32	code; /* client에서 qserver에 요구하는 명령어에 대한 code 
			 현재 받아들이는 code는 INIT, openSQL, closeSQL
			 getPAGE등이 있다. */
	WORD32	desp; /* SQL문이 open될 경우 그것에 대한 descriptor */
	WORD32	flag; /* 현재는 getPAGE의 flag로 쓰인다. NEXT, PREV, FIRST,
			 LAST등 */
	WORD32	size; /* message가 뒤 따르는 경우 뒤에 따라오는 message의
			 size를 가리킨다. */

} CQ_MSG;
