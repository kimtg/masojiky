
/* $Log: descriptor.h,v $
 * Revision 1.1  1995/11/06  06:03:03  satan
 * Initial revision
 *
*/

/* 작거나, 크거나등의 조건을 나타내는 define */
#define		LT		1
#define		LE		2
#define		GT		3
#define		GE		4
#define		EQ		5
#define		NE		6
#define		IN		7
#define		POS		8
#define		AST		9 /* astrisk(*)의 구현 */

typedef struct rcell {
		char	*start;
		char	*end;
		struct	rcell *next;
} RANGE;


typedef struct calc {
		char	whichfd;
		char	side;
		char	*value;
		struct calc *next;
} CALC_CELL;

/* select field1, field2, count(*), MAX(x), MIN(x), SUM(x) etc from ...
   위와같이 select와 from사이에 오는 정보를 저장하기 위하나 data structure
   이다. */

/* 아래의 data structure에 쓰이는 define문은 다음과 같고,
   향후 확장될 예정이다. */
#define		NO_FIELD	(-1) /* field를 상술할 필요가 없을때 
					field_name에 들어가는 값이다.
					상술할 필요가 있을때는 ddldef.h에
					선언된 필드이름을 사용한다. */

/* spec에 들어가는 값으로 수행할 함수를 나타낸다. */
#define		F_COUNT		1
#define		F_MAX		2
#define		F_MIN		3
#define		F_SUM		4


typedef struct _field_spec {
	int field_name;		  /* 필드이름을 나타낸다. */
	int spec;		  /* 필드이름외에 count나, MAX, MIN등이 올때
				     나타내기 위하여 사용 */
	struct _field_spec *next;
} FIELD_SPEC;


typedef	struct	desp {

	int	fcode;
	int	table;
	int	key;
	int	lock_flag;
	FIELD_SPEC *fieldp;
	RANGE	*rangep;
	RANGE	*currp;
	char	*where;

} DESP;


