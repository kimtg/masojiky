

//#include "c:\codebase\source\d4all.h"


/////////////////////////////////
/*#define NAMELEN   (10)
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



#ifndef _parse_h_
#define _parse_h_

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

//////////////////////////////////////////////
//////////////////////////////////////////////
////SELECTBUFFER ..................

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



#endif                  
*/
////////////////////////////////
////////////////////////////////
////// my parsing class header     

class CSplitDoc ;
 
class CMystring  
{

private:        
	
	CString        m_sql_string ;
    int            m_index ;
    CSplitDoc *     m_pDoc ;
    
    int  m_save_index [10];
    int  save_ii;

    
public :    
    
    int            m_codenum;
    char           db_name [8];
    
    
    TAB_INFO      * m_tab_info ;
    FLAG_INFO     * m_flag_info ;
    TAG_INFO      * m_tag_info;
    
    char far      * m_fieldname_buf ;
    char far      * m_field_string ;
    
    UPDATE_INFO   * m_update_info;
    
    TOTbuf        * pTotbuf ;


    
public:
    
    CMystring ();
    CMystring ( CString string);
    CMystring ( TAB_INFO * tab_info, FLAG_INFO *flag_info, char far * fieldname_buf, TAG_INFO *tag_info,char far *field_string, UPDATE_INFO * update_info);
    ~CMystring  ();
    
    void parse ( CString string , CSplitDoc * pDoc);

protected:
    
    void blank ();
    
    int  strequal ( char * lit);
    
    int  getstr (char  far * sendbuffer);
    int  getstr1 ( char * sendbuffer, char * lim ); 
    int  getstr2 ( char * sendbuffer, char * lim ); 
    int  getint (char  far * sendbuffer);
    int  getindex (char  far * sendbuffer);
    
    int  match (char * lit);
    

private :
    int pushbuffer ();
    int popbuffer ();
    int skipbuffer ();

////////////////////////////////////    
    int listfieldparse ();
    int  dbparse ();
    int  createtbparse ();
    int  droptbparse ();
    
    int  insertparse ();
    int  delparse ();
    int  updateparse ();
    int  selectparse ();
    
    int  closedbparse ();
    
private:

	int initialize ();
    int fnCol ( int sw );
    int fnCol1 ( int old_index );
    int fnTab ();
    int fnGror ();
    int getColumn ( char * fieldstr );
    
    int fnWhe  ();
    int fnWhe1 ();
    int fnWhe2 ();
    int fnWhe3 ();
    int fnWhe4 ();
};



