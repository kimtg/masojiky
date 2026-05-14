
#define ERRORCODE -1
#define CREATEDB 1
#define CREATETB 2
#define DROPDB 3
#define DROPTB 4 
#define DATABASE 5
#define INSERT 6
#define DELETE 7
#define UPDATE 8
#define SELECT 9
#define CLOSEDB 10
#define LISTDB 11
#define LISTTB 12
#define LISTFD 13

#define SUCCESS 1
#define FAIL    0
#define RECORDFIND    2


#define NAMELEN   (10)
#define NAMELEN1  (10+2)
#define INTEXT_MAXLEN    (199)
#define MAXFILE   (10)
#define MAXFIELD  (20)
#define MAXFIELD2 (20)
#define MAXCOND   (10)
#define MAXCOND2  (10)
#define MAXORDER  (8)

#define MAXCONDSTR    (20)
#define MAXIN2        (10)
#define MAXINLEN      (20)
#define MAXIN         (2)
#define MAXBETWEENLEN (20)
#define MAXBETWEEN    (2)
#define MAXMATCHLEN   (20)
#define MAXMATCH      (2)



typedef struct 
	{
		
		char far * FieldName;
		int  Attribute;  
		int  Length;
		int  Blank;

	}FLAG_INFO  ;

typedef struct
	{
		char far * tag_name;
		char far * field_name;
		char *  blank1;
		int  blank2;
		int  blank3;
	}TAG_INFO ;

typedef  struct
	{
		char        TableName[8];
		int         ColCnt;
		char        Col[3][9] ;
    
    }TAB_INFO;

typedef struct 
   {
		char  andor ;
		char  condstr[20] ;
   
   }UPDATE_INFO;


typedef struct{
	int TableIndex;
	char ColName[NAMELEN+1];
}COLTAG;
typedef struct{
	COLTAG ColList[MAXFIELD];
	int ColCount1;
	int ColCount2;
	int sw;   //0,1,2->*
}SELECTbuf;
//////////////////////
typedef struct{
	char TabName[NAMELEN+1];
}TABTAG;
typedef struct{
	TABTAG TableList[MAXFILE];
	int TableCount;
}FROMbuf;
//////////////////////
typedef struct{
	int CondOrStrsw;            //col->0,str->1
	union{
		
		char condStr[MAXCONDSTR];
		
		struct TAG{
			int TableIndex;
			int ColIndex;
		
		}tag;
	};
}RELATIONTAG;
//////////////////////
typedef struct{
	int Notsw;  //1->not
	int inCnt;
	int TableIndex;
	int ColIndex;
	char inStr[MAXIN2][MAXINLEN];
}INTAG;
//////////////////////
typedef struct{
	int Notsw;  //1->not
	int TableIndex;
	int ColIndex;
	char BETWEENStr1[MAXBETWEENLEN];
	char BETWEENStr2[MAXBETWEENLEN];
}BETWEENTAG;
//////////////////////
typedef struct{
	int Notsw;  //1->not
	int TableIndex;
	int ColIndex;
	char MATCHStr[MAXMATCHLEN];
}MATCHTAG;
//////////////////////
typedef struct{
	union{
		RELATIONTAG relationtag[MAXCOND2];
		INTAG       intag;
		BETWEENTAG  betweentag;
		MATCHTAG    matchtag;
	};
	int relationCnt;
	int AndOrsw;            //AND->1,OR->0
	int Condsw;            //1-relation,2-in,3-between,4-match
}condTag;
typedef struct{
	condTag condtag[MAXCOND];
	int condcnt;
}WHEREbuf;
//////////////////////
typedef struct{
	int ASCorDESC;            //asc->0,desc->1
	int ColIndex;
}ORDERTAG;
typedef struct{
	ORDERTAG OrderList[MAXORDER];
	int OrderCount;
	int GROUPorORDER;    //group->0,order->1,else->2
}GROUP_ORDER_BYbuf;
//////////////////////
typedef struct{
	SELECTbuf colptr;
	FROMbuf tabptr;
	WHEREbuf condptr;
	GROUP_ORDER_BYbuf grorptr;
}TOTbuf;
//////////////////////


/*typedef union {
	char* ptr[100];
	char* ptr2[400];
} aaa;
*/
typedef struct {
	char memCnt ;
	long memTot ;
	union {
		char * ptr  [100];
		char  ptr2 [400];
	};
	
}MEMINFO;





