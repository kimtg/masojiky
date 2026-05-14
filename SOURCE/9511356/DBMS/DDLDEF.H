
/* ------------- CBS ------------ */

#define B_NO 1
#define B_NAME 2
#define B_ADDRESS 3
#define B_TEL 4
#define V_NO 5
#define V_TITLE 6
#define V_DUEFROM 7
#define V_DUETO 8

#define BOLLOWER 0
#define TAPE 1

struct bollower {
	char b_no [6];
	char b_name [9];
	char b_address [51];
	char b_tel [13];
};

struct tape {
	char v_no [7];
	char v_title [51];
	char v_duefrom [5];
	char v_dueto [5];
	char b_no [6];
};

extern char *denames [];
extern char eltype [];
extern char *elmask [];
extern char *dbfiles [];

extern int ellen [];

extern int f_bollower [];

extern int f_tape [];

extern int *file_ele [];
extern int x1_bollower [];
extern int *x_bollower [];
extern int x1_tape [];
extern int x2_tape [];
extern int x3_tape [];
extern int *x_tape [];
extern int **index_ele [];