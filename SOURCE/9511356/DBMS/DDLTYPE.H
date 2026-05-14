
/* ------------- CBS ------------ */

char *denames [] = {
	"B_NO",
	"B_NAME",
	"B_ADDRESS",
	"B_TEL",
	"V_NO",
	"V_TITLE",
	"V_DUEFROM",
	"V_DUETO",
	0
};

char eltype [] = "NAAANANN";

char *elmask [] = {
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	""
};

char *dbfiles [] = {
	"BOLLOWER",
	"TAPE",
	0
};

/* ------------- CBS ------------ */


int ellen [] = {
	5,8,50,12,6,50,4,4
};


int f_bollower [] = {
	B_NO,
	B_NAME,
	B_ADDRESS,
	B_TEL,
	0
};

int f_tape [] = {
	V_NO,
	V_TITLE,
	V_DUEFROM,
	V_DUETO,
	B_NO,
	0
};

int *file_ele [] = {
	f_bollower,
	f_tape,
	0
};

int x1_bollower [] = {
	B_NO,
	0
};

int *x_bollower [] = {
	x1_bollower,
	0
};

int x1_tape [] = {
	V_NO,
	0
};

int x2_tape [] = {
	V_DUEFROM,
	0
};

int x3_tape [] = {
	V_DUETO,
	0
};

int *x_tape [] = {
	x1_tape,
	x2_tape,
	x3_tape,
	0
};

int **index_ele [] = {
	x_bollower,
	x_tape,
	0
};
