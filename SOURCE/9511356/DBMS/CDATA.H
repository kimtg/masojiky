
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#include <ctype.h>

extern int errdetail;

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#define OPENMODE O_RDWR
#undef CMODE
#define CMODE 0644

long lseek();

#define NODE 512     	/* length of a B-tree node      */
#define RPTR long		/* B-tree node and file address */

#define MXFILS   11	/* maximum files in a data base		*/
#define MXELE   100	/* maximum data elements in a file	*/
#define MXINDEX   5	/* maximum indexes per file			*/
#define MXKEYLEN 80	/* maximum key length for indexes */

#ifndef SCHEMA
/* --------- schema as built for the application --------- */
extern char *dbfiles [];		/* file names			*/
extern char *denames [];		/* data element names	*/
extern char *elmask  [];		/* data element masks	*/
extern char eltype [];			/* data element types	*/
extern int ellen [];			/* data element lengths	*/
extern int *file_ele [];		/* file data elements	*/
extern int **index_ele [];		/* index data elements	*/

void mov_mem(), set_mem(), fatal();
void cls_file();
void build_b();
void put_char(), clear_screen(), cursor();
void error_message(), clear_notice(), post_notice();

/* ------------- data base function definitions ---------- */
void db_open(),db_cls(),dberror(),init_rcd(),
	 clrrcd(),rcd_fill(),build_index();

/* ---------- screen driver function definitions --------- */
void init_screen(),protect(),edit(),
	 display_template(),tally(),put_field();
#endif

/* ---------- file header --------------- */
typedef struct fhdr	{
	RPTR first_record;
	RPTR next_record;
	int record_length;
} FHEADER;

/* 여기서 부터는 기능 확장을 위하여 본래의 C database development에 추가한는 
   것이다.
*/
/*
extern	int	add_rcd();
extern	int	find_rcd();
extern	int	verify_rcd();
extern	int	first_rcd();
extern	int	last_rcd();
extern	int	next_rcd();
extern	int	prev_rcd();
extern	int	rtn_rcd();
extern	int	del_rcd();
extern	int	seqrcd();
extern 	void 	db_cls();
*/

/* 이 변수는 CDATA에 멀티유저 기능을 추가하기 위하여 각 프로세스 마다에 대한
   로켤 information을 저장하기 위하여 추가되는 변수로 각각의 프로세스마다 
   여러 table에 대한 정보를 CDATA는 내부적으로 저장하게 된다. 
*/
extern	int	currproc;



 
