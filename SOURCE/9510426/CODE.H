// sssview.h : header file
//

/////////////////////////////////////////////////////////////////////////////


// CSssView view

//////////////////////////////////




/////////////////////////////////
/*#ifndef _code_h_
#define _code_h_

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

#endif 
*/  

//////////////////////////////////
/////////////////////////////////
/////////my codebase class header 


class Codebase 
{

public:
	
	char            m_DatabaseName [8];
	char            m_User[8];
	unsigned char   ifUseDb;
	char            m_File01Name [13];
	char            m_File02Name [13];
	char            directory[21];
	
	char            m_TableFileName [13];
	
    TAB_INFO      * m_tab_info ;
    FLAG_INFO     * m_flag_info;
    TAG_INFO      * m_tag_info ;
    
    char  far     * m_fieldname_buf ;
    char  far     * m_field_string ;
    
    UPDATE_INFO   * m_update_info ;
    
    CODE4     far   code_base;
    int             m_flag;
    
public:
	
	Codebase ();
	~Codebase ();
    
    int   opendb (char * DbName );
    int   createdb ( char * DbName ); 
    int   createtb (TAB_INFO * tab_info, FLAG_INFO * flag_info , TAG_INFO *tag_info ) ;
   
    int   dropdb (char * DbName);
    int   droptb (TAB_INFO * tab_info ) ;
    
    int   insert ( TAB_INFO * tab_info, char far * fieldname_buf, char far * field_string );
    int   update ( TAB_INFO * tab_info, char far * fieldname_buf, UPDATE_INFO * update_info );
    int   delrecord (TAB_INFO * tab_info, char far * fieldname_buf, UPDATE_INFO * update_info );
    int   closedb ();
    
    int listfield (TAB_INFO * tab_info);
protected:
	int   readuser_db ();    

protected:  /////database function.......
    
    int   OpenCreateUserDb ();
    int createFile01 ();
    int createFile02 ();
    int addUserDb ();

protected :  /////////table function........
    
    int  createtableFile ();
    int  addFile01 ();
    int  addFile02();

protected :   ////////insert fuction....
    int addTableFile ();

protected : //////////drop function.......
	 
	 int deltbfile ();
	 int deldb ();
     
     int delfile ();
     int delfile01 ();
     int delfile02 ();
     
protected : /////////update delete function

     int updatefind ();
     int delfind ();
     
private:    
    
    void makename (char * DbName);
    int  MyOpen   (DATA4 *, char * FileName );
    
public:
    int readfile ( char * tablename );
    int readfile ( char far * tablename, char far * fieldname ); 
    
    int Getfieldnum ( char * tablename );
    int Getfieldname ( char * tablename , int i ,char * fieldname);
} ;


