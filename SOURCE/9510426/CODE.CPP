#include "stdafx.h"


#include "d4all.h"                             
#include "header.h"

#include "code.h"

//#include "splitdoc.h"

#include < direct.h >
#include < windowsx.h >
#include < dos.h >


/*#define ERRORCODE -1
#define CREATEDB 1
#define CREATETB 2
#define DROPDB 3
#define DROPTB 4 
#define DATABASE 5
#define INSERT 6
#define DELETE 7
#define UPDATE 8

#define SUCCESS 1
#define FAIL    0
#define RECORDFIND    2
*/


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
///////////////my codebase class member function ..........


Codebase::Codebase()
{
	     
    d4init ( & code_base );
    code_base.open_error = 0;
    code_base.safety = 0;
    
    code_base.lock_attempts = 1;     //
    code_base.exclusive = 0;
    code_base.read_only = 0;
    
    d4unlock_files ( &code_base );   //
    d4close_all ( &code_base );      //
    
    m_flag =0;
}


Codebase::~Codebase()
{
    d4close_all ( &code_base );
}


///////////////////////////////////////////////////////////

int Codebase :: opendb ( char * DbName )
{
    makename (DbName);
    
	if ( ! readuser_db () ) return FALSE ;//does not exist dbname in user_db.dbf....
    
    _chdir ( directory );
    
    m_flag =1;
    
    return TRUE ;
} 

int Codebase:: closedb ()
{
	d4close_all ( & code_base );
	m_flag =0;
	return TRUE;
}



int   Codebase :: createdb ( char * DbName )
{
	makename (DbName);
	
	if ( OpenCreateUserDb () != SUCCESS ) return FAIL;

    createFile01 ();
    createFile02 () ;
    ifUseDb = 1;
    addUserDb () ;
    
    m_flag =1;
    return  SUCCESS;
}


int  Codebase :: createtb (TAB_INFO * tab_info, FLAG_INFO * flag_info, TAG_INFO * tag_info  ) 
{
    if ( ! m_flag ) return FALSE ;
    m_tab_info = tab_info ;    
    
    m_flag_info = flag_info ;  
    m_tag_info  = tag_info ;
    
	createtableFile ();
	addFile01 ();
	addFile02 () ;  
    
    return SUCCESS;
}

int Codebase :: insert (TAB_INFO * tab_info, char far * fieldname_buf, char far * field_string)
{
	if ( ! m_flag ) return FALSE ;
	m_tab_info = tab_info;
	m_fieldname_buf = fieldname_buf ;
	m_field_string =  field_string ;
	
	_chdir ( directory );
	
	strcpy ( m_TableFileName, m_tab_info->TableName ); 
	strcat ( m_TableFileName, ".dbf" );
	
	if ( ! addTableFile ()) return FALSE ;
	
	return TRUE ;
}

int Codebase :: dropdb ( char * DbName )
{
	//if ( ! m_flag ) return FALSE ;
	makename ( DbName );
    if  (! readuser_db () ) return FALSE;
    if ( ! deltbfile ( ) ) return FALSE ;
    if ( ! deldb () ) return FALSE ;
    
    return TRUE ;
}
		 
int Codebase :: droptb ( TAB_INFO * tab_info )
{
	if ( ! m_flag ) return FALSE ;
	
	m_tab_info = tab_info ;
	
	if ( ! delfile () ) return FALSE ; 
	if ( ! delfile02 () ) return FALSE ;
	if ( ! delfile01 () ) return FALSE ;
	
	return TRUE ;
}

int Codebase :: update (TAB_INFO * tab_info, char far * fieldname_buf, UPDATE_INFO * update_info )
{
	if ( ! m_flag ) return FALSE ;
	
	m_tab_info = tab_info ;
	m_fieldname_buf = fieldname_buf ;
	m_update_info = update_info;
	
	_chdir ( directory );
	
	strcpy ( m_TableFileName, m_tab_info->TableName ); 
	strcat ( m_TableFileName, ".dbf" );
	
	if ( ! updatefind () ) return FALSE ;
	
	return TRUE;
}

int Codebase :: delrecord (TAB_INFO * tab_info, char far * fieldname_buf, UPDATE_INFO * update_info )
{
	if ( ! m_flag ) return FALSE ;
	
	m_tab_info = tab_info ;
	m_fieldname_buf = fieldname_buf ;
	m_update_info = update_info;
	
	_chdir ( directory );
	
	strcpy ( m_TableFileName, m_tab_info->TableName ); 
	strcat ( m_TableFileName, ".dbf" );
	
	if ( ! delfind () ) return FALSE ;
	
	return TRUE;

}
//////////////////////protected updatefunction......
int Codebase :: updatefind ()
{
	DATA4 * data_file=0 ;
	DATA4 * data_file1 = 0;
	EXPR4 * expr ;
	char buffer[30];
	int value = 1 ;
	
	//if (  MyOpen ( data_file , m_TableFileName )  != 1  ) return FALSE ;
	
	if (  ( data_file = d4open ( &code_base , m_TableFileName ) ) == NULL ) return FALSE ;
	
	for ( int rc = d4top ( data_file ) ; rc == r4success ; rc = d4skip ( data_file,1L )) {
		
		value = 1;
		
		for ( int i = 1 ; m_update_info[i].andor != '*' ; i++ ){
			strcpy ( buffer, &m_fieldname_buf[i*30]  );
			strcat ( buffer, m_update_info[i].condstr );
			/*    
			if ( f4type ( d4field( data_file ,&m_fieldname_buf[i*30]) ) == 'N' ) {
				for ( int j = 0 ; buffer [j] != NULL ;  j++ ){
					if ( buffer [j] == '\'' ) buffer [j] =' ';
				}
			}*/
			
			expr = expr4parse ( data_file,  buffer );       
		    int k = expr4true ( expr );
		    if ( m_update_info [i].andor == 'A' ){
			if ( value && k ) value =1;
			else value =0;
		    }
		    else {
			if ( value || k ) value =1;
			else value =0;
		    }
		}       
	    if ( value ){
		if ( m_update_info[0].andor == 'C' )
			f4assign ( d4field( data_file ,&m_fieldname_buf[0] ) , m_update_info[0].condstr ) ;
		else 
		    f4assign_int  ( d4field( data_file ,&m_fieldname_buf[0] ) , atoi ( m_update_info[0].condstr )) ;
	    }
	}
	//d4unlock ( data_file );
	
	d4close ( data_file );
	return TRUE;
}

int Codebase :: delfind ()
{
	DATA4 * data_file=0 ;
	EXPR4 * expr ;
	char buffer[30];
	int value = 1 ;
	
	if ( ( data_file = d4open ( &code_base , m_TableFileName ) ) == NULL ) return FALSE ;
	
	for ( int rc = d4top ( data_file ) ; rc == r4success ; rc = d4skip ( data_file,1L )) {
		
		value = 1;
		
		for ( int i = 0 ; m_update_info[i].andor != '*' ; i++ ){
			strcpy ( buffer, &m_fieldname_buf[i*30]  );
			strcat ( buffer, m_update_info[i].condstr );
			    
			/*if ( f4type ( d4field( data_file ,&m_fieldname_buf[i*30]) ) == 'N' ) {
				for ( int j = 0 ; buffer [j] != NULL ;  j++ ){
					if ( buffer [j] == '\'' ) buffer [j] =' ';
				}
			}*/
			
			expr = expr4parse ( data_file,  buffer );       
		    int k = expr4true ( expr );
		    if ( m_update_info [i].andor == 'A' ){
			if ( value && k ) value =1;
			else value =0;
		    }
		    else {
			if ( value || k ) value =1;
			else value =0;
		    }
		}       
	    if ( value ){
		d4delete ( data_file );
	    }
	}
	
	d4pack ( data_file );
	d4close ( data_file );
	return TRUE;
}

///////////////////protectd dropdb function////////////////

int Codebase :: deltbfile ()
{
	struct _find_t filename;
	_chdir ( directory );
	_dos_findfirst ( "*.*", _A_NORMAL, &filename );
	remove (filename.name );
	while ( _dos_findnext ( &filename )== 0 )  
	 remove  (filename.name ) ;
	return  TRUE;
}
			      

int Codebase :: deldb ()
{
	DATA4 *dbfile =0;
	
	_chdir ( "c:\\database" );
    _rmdir ( directory ) ;
	
	if ( ( dbfile = d4open ( &code_base, "user_db.dbf" )) == NULL ) return FALSE ;
	
	char buffer[17];
    strncpy ( buffer, m_DatabaseName, 8 );
    strcpy ( &buffer[8], "host     " );
    for ( int i = 0 ; i < 16 ; i ++ )
    {
	if  ( ! buffer [i] ) buffer [i] = ' ';
    }
    buffer [16] = NULL ;   
    
    TAG4 far *tag= d4tag ( dbfile, "DBNAME_USER_TAG" );
    d4tag_select ( dbfile, tag ); 
    int  rc = d4seek ( dbfile, buffer  );
    
    if ( rc !=0 ) {
	d4close ( dbfile );  
	return FALSE ; 
    
    }    
    d4delete ( dbfile );                  
    d4pack   ( dbfile );
	
	d4close ( dbfile );
	return TRUE ;
}
//////////protected droptb function ///////////////////////

int Codebase :: delfile ()
{
	_chdir ( directory );
	
	strcpy ( m_TableFileName, m_tab_info->TableName ); 
	strcat ( m_TableFileName, ".dbf" );
	remove ( m_TableFileName );
	
	strcpy ( m_TableFileName, m_tab_info->TableName ); 
	strcat ( m_TableFileName, ".mdx" );
	remove ( m_TableFileName );   
	
	return TRUE;            
}

int Codebase :: delfile01 ()
{
	DATA4 * data_file = 0 ;
	
	if ( ( data_file = d4open ( &code_base , m_File01Name ) ) == NULL ) return FALSE ;
	
	TAG4 far * tag = d4tag ( data_file, "TBNAME_TAG" );
	
	d4tag_select ( data_file , tag );
	
	int rc = d4seek ( data_file , m_tab_info->TableName );
	if ( rc != 0 )  {
	    d4close ( data_file );
		return FALSE ;
	}    
	d4delete ( data_file );
	d4pack   ( data_file );
	d4close ( data_file );
	
	return TRUE;
}

int Codebase :: delfile02 ()
{
	DATA4 * db02file  = 0;
    
    _chdir ( directory  );
    
    if ( ( db02file = d4open ( &code_base , m_File02Name ) ) == NULL ) {
    
	return FAIL ;////DB02FILE IS NOT EXIST .......
    }
    char   aa[8] ;
    strcpy  ( aa, m_tab_info->TableName );
    strcat  ( aa, "      " ); 
		
    
    for ( int rc = d4top ( db02file ) ; rc == r4success ; rc = d4skip ( db02file,1L )) {
	
	int j =  f4int ( d4field_j ( db02file, 4 ) );
	int flag = 0;
	
	for ( int i = 0 ; i < j; ++i ){
	///////////////////////////////
		if ( flag )
		     f4assign ( d4field_j ( db02file, 5+i), f4str ( d4field_j(db02file, 6+i )) ) ;
		
		else if ( strncmp ( aa ,f4str ( d4field_j (db02file, 5+i ) ), 8 )==0 ){
		
				if ( ( f4int ( d4field_j ( db02file, 4 ) ) ) == 1 ) {
				d4delete ( db02file );
			}
			else {
				f4assign_int ( d4field_j ( db02file,4 ), f4int ( d4field_j ( db02file, 4 ) )-1 );
				f4assign ( d4field_j ( db02file, 5+i), f4str ( d4field_j(db02file, 6+i )) ) ;
		
				//f4blank ( d4field_j ( db02file, 5+i ));
			flag = 1;
			}
			 }                      
	////////////////////////////////
	}       
    }   
    d4pack ( db02file );
    d4close ( db02file );               
	return TRUE;
}


/////////protected opendb function ///////////////////////

int Codebase ::  readuser_db ()
{
	DATA4 * dbfile = 0;
	TAG4  *tag;
	
	_chdir ( "c:\\database" );
	
	if ((   dbfile = d4open ( &code_base, "user_db.dbf") )==NULL)
		return FALSE ;  ////does not exit user_db.dbf ....
    
    tag= d4tag ( dbfile, "DBNAME_TAG" );
    d4tag_select ( dbfile, tag ); 
    int  rc = d4seek ( dbfile, m_DatabaseName );
    
    if ( rc == 0 ) {
		d4close ( dbfile );
		return TRUE; // exist dbname in user_db.dbf.....
    }
    
    d4close ( dbfile );
    return FALSE ;   ///does not exist dbname in user_db.dbf...
}


//////////////////////////////////////////////////////////

////////protected database function ..////////////////////////////

int Codebase :: OpenCreateUserDb ()
{
    DATA4   * dbfile= 0;
    TAG4    * tag;    
	
    FIELD4INFO db_field_info []={
					
			{"DBNAME",'C', 8,0},   
			{"USER",  'C', 8,0},
			{"POWER", 'C', 8,0},
			{0,0,0,0},
	};
    
    TAG4INFO db_tag_info []= {
		
		{"DBNAME_TAG", "DBNAME", 0,0,0 },
		{"DBNAME_USER_TAG", "DBNAME+USER",0,0,0 },
		{0,0,0,0 },
    };
    
    _mkdir( "c:\\database" ) ;
    
    _chdir ( "c:\\database" );
    
    if ((   dbfile = d4open ( &code_base, "user_db.dbf") )==NULL)
    {
	if ( ( dbfile = d4create ( &code_base, "user_db.dbf",db_field_info, db_tag_info ) )==NULL ){
		//error_print (3) ;
		return FAIL ;
	} 
	d4close ( dbfile );
	return SUCCESS;
    
    }
		       
    char buffer[18];
    strncpy ( buffer, m_DatabaseName ,8);
    strcpy ( &buffer[8], "host     " );
    for ( int i = 0 ; i < 16 ; i ++ )
    {
	if  ( ! buffer [i] ) buffer [i] = ' ';
    }
    buffer [16] = 0;
    
    
    tag= d4tag ( dbfile, "DBNAME_USER_TAG" );
    d4tag_select ( dbfile, tag ); 
    int  rc = d4seek ( dbfile, buffer  );
    if ( rc == 0 )
    {
		d4close ( dbfile );
		return f4int ( d4field_j ( dbfile, 3 ));
    }
    
    d4close ( dbfile );
    
    return SUCCESS;  
    
}

int  Codebase :: createFile01()
{
	DATA4 far * tbfile= 0;
	
	_mkdir ( directory );
	
	_chdir ( directory );
	
	if (( tbfile = d4open ( &code_base, "m_File01Name") ) == NULL )
    {
    
		FIELD4INFO field_info []={
		
		{"TBNAME", 'C', 8, 0 },
		{"COL_CNT",'N', 3, 0 },
		
		{"COL1",   'C', 8, 0 }, 
		{"COL2",   'C', 8, 0 },
		{"COL3",   'C', 8, 0 },
		{"COL4",   'C', 8, 0 },
		{"COL5",   'C', 8, 0 },
		{"COL6",   'C', 8, 0 },
		{"COL7",   'C', 8, 0 },
	    {"COL8",   'C', 8, 0 },    
	    {"COL9",   'C', 8, 0 },
	    {"COL10",  'C', 8, 0 },
	    {"COL11",  'C', 8, 0 },
	    {"COL12",  'C', 8, 0 }, 
	    {0,0,0,0},
	};
    
	TAG4INFO tag_info []={
		
		{"TBNAME_TAG", "TBNAME",0,0,0},
		{0,0,0,0,0},
	};
	
		if (( tbfile = d4create ( &code_base, m_File01Name, field_info, tag_info ) ) == NULL ){
		    return  FAIL;
		
		}
	    
	    d4close ( tbfile );
	}
	return SUCCESS;

}


int  Codebase :: createFile02 ()
{
	DATA4 far * fieldfile= 0;
	
	
	FIELD4INFO field_info []={
		
		{"COLNAME",   'C', 8, 0 },
		{"TYPE_WIDTH",'C', 3, 0 },
		{"SWITCH",    'N', 3, 0 },
		{"TB_CNT",    'N', 3, 0 },
		
		{"TBL1",      'C', 8, 0 }, 
		{"TBL2",      'C', 8, 0 },
		{"TBL3",      'C', 8, 0 },
		{"TBL4",      'C', 8, 0 },
		{"TBL5",      'C', 8, 0 },
		{"TBL6",      'C', 8, 0 },
		{"TBL7",      'C', 8, 0 },                                                                
		{"TBL8",      'C', 8, 0 },    
	    {"TBL9",      'C', 8, 0 },
	    {0,0,0,0},
    };
    
    TAG4INFO tag_info []={
		
		{"COLNAME_TAG", "COLNAME",0,0,0},
		{"COLTYPE_TAG", "COLNAME+TYPE_WIDTH",0,0,0},
		{0,0,0,0,0},
    };
	
	
	if (( fieldfile = d4create ( &code_base, m_File02Name, field_info, tag_info ) ) == NULL ){
		    return  FAIL;
		
	}
	
	d4close ( fieldfile );
	return SUCCESS;
    
}


int Codebase :: addUserDb ()
{
	DATA4 *dbfile = 0;
	
	
	_chdir  ( "c:\\database" );
	
	if ( ( dbfile = d4open ( &code_base, "user_db.dbf" )) == NULL ){
			return FAIL ;
					   
	}
	
	char buffer[17];
    strncpy ( buffer, m_DatabaseName, 8 );
    strcpy ( &buffer[8], "host     " );
    for ( int i = 0 ; i < 16 ; i ++ )
    {
	if  ( ! buffer [i] ) buffer [i] = ' ';
    }
    buffer [16] = NULL ;   
    
    TAG4 far *tag= d4tag ( dbfile, "DBNAME_USER_TAG" );
    d4tag_select ( dbfile, tag ); 
    int  rc = d4seek ( dbfile, buffer  );
    
    if ( rc == 0 )
    {
		f4assign     ( d4field_j ( dbfile,1 ), buffer );
		f4assign     ( d4field_j ( dbfile, 2 ), &buffer [8] );
		f4assign_int ( d4field_j ( dbfile, 3 ), 8 );   
    }
    else   
    {
		d4append_start ( dbfile, 0 );
		
		f4assign     ( d4field_j ( dbfile ,1 ), buffer );
		f4assign     ( d4field_j ( dbfile, 2 ), &buffer [8] );
		f4assign_int ( d4field_j ( dbfile, 3 ),   ifUseDb );
	    
	    d4append ( dbfile );
    }
	d4close ( dbfile );
	
	return SUCCESS;
}

////protected table function ////////////////////////////////////////


int Codebase :: createtableFile ( )
{
	DATA4 * table_file ;
	
	FIELD4INFO *tmp_field_info ;
	tmp_field_info = ( FIELD4INFO * ) m_flag_info  ;
	
	TAG4INFO * tmp_tag_info ;
	tmp_tag_info= ( TAG4INFO * ) m_tag_info ;
	
	_chdir ( directory );
	
	strcpy ( m_TableFileName, m_tab_info->TableName ); 
	strcat ( m_TableFileName, ".dbf" );
	
	if ( ( table_file  = d4open ( & code_base , m_TableFileName  ) )==NULL  ){
		if (( table_file = d4create ( & code_base,  m_TableFileName , tmp_field_info , 0 ))  == NULL )
		{
			//d4close ( table_file );
			return FAIL ;  //// DOES NOT EXIST CREATE TABLE ......
		} 
	} 
    else {
		d4close ( table_file );
		return FAIL ;  //// EXIST TABLEFILE.........
    }
    
    d4close ( table_file );
    return SUCCESS ;

}



int Codebase :: addFile01 ()
{
    DATA4 * dbfile=0;
    
    _chdir ( directory  );
    
    if ( ( dbfile = d4open ( &code_base , m_File01Name ) ) == NULL ) {
    
	return FAIL ; ////DB01FILE DOES NOT EXIST .......
    }
    
    TAG4 * tag = d4tag ( dbfile , "TBNAME_TAG" );
    d4tag_select ( dbfile , tag );
    int rc = d4seek ( dbfile , m_tab_info->TableName ) ;
    if ( rc == 0 ){
		d4close ( dbfile );
		return  RECORDFIND ;////TABLE EXIST IN DBFILE01 .........
    }  
    else 
    {                
	
	d4append_start ( dbfile , 0 );
	
	f4assign     ( d4field_j ( dbfile, 1 ), m_tab_info->TableName );
	f4assign_int ( d4field_j ( dbfile, 2 ), m_tab_info->ColCnt );
	for ( int i = 0 ; i < m_tab_info->ColCnt ; i ++ ){
		f4assign ( d4field_j ( dbfile, i + 3 ), m_tab_info->Col[i] );
	}
	d4append ( dbfile );
    }    
    
    d4close ( dbfile );         
    return SUCCESS;
}

int Codebase :: addFile02 () 
{
	DATA4 * db02file=0;
    _chdir ( directory ) ;
    
    if ( ( db02file = d4open ( &code_base , m_File02Name ) ) == NULL ) {
    
	return FAIL ;////DB02FILE IS NOT EXIST .......
    }
    
    TAG4 * tag = d4tag ( db02file , "COLTYPE_TAG" );
    d4tag_select ( db02file , tag );
    
    char findbuffer[17];
    char field2 [3];
    //char *aa;
				    
    for ( int i = 0 ; i < m_tab_info->ColCnt ; i ++ ) {
    
	for ( int j = 0 ; j < 10 ; j++ )
	{
	    findbuffer [j] = ' ';
	}
	strcpy (findbuffer, m_tab_info->Col[i] );
	strcat ( findbuffer, "           " );
	field2[0]= m_flag_info[i].Attribute;
	_itoa (  m_flag_info[i].Length, &field2[1], 10 ); 
	findbuffer[8]=0;
	strcat ( &findbuffer[8], field2 );
	
	int rc = d4seek ( db02file, findbuffer ); //m_tab_info->Col[i] );
	
	if ( rc == 0 ) {
		f4assign_int ( d4field_j ( db02file, 3 ), 0 );
		f4assign     ( d4field_j ( db02file, 5 + f4int ( d4field_j ( db02file, 4 ))),m_tab_info->TableName );
	    f4assign_int ( d4field_j ( db02file, 4 ), f4int ( d4field_j ( db02file,4 ) ) +1 );
	}
	
	else {
	   
	   d4append_blank ( db02file);
	   
	   f4assign     ( d4field_j ( db02file, 1 ), m_tab_info->Col[i] );
	   f4assign     ( d4field_j ( db02file, 2 ), field2 );
	   f4assign_int ( d4field_j ( db02file, 3 ), 0 );
	   f4assign_int ( d4field_j ( db02file, 4 ), 1 );
	   f4assign     ( d4field_j ( db02file, 5 ), m_tab_info->TableName );
	   
	}
    }
    d4close ( db02file );               
    return SUCCESS;

}
/////////////protected insert function ...//////////////
int Codebase :: addTableFile ()
{
	DATA4 far *data_file=0 ;
	FIELD4 far  * field_ref;
	
	if ( ( data_file = d4open ( &code_base , m_TableFileName ) ) == NULL ) return FALSE ;///does not exist table file
	d4append_start ( data_file , 0 ) ;
		
	if ( m_fieldname_buf[0] == '*' ) 
	{
		for  ( int i = 1;  i <= d4num_fields ( data_file )-1 ; i ++ ) 
		{
			field_ref = d4field_j  ( data_file, i ) ;
			if ( f4type ( field_ref ) != m_field_string [ (i-1)*30 ] ) 
			{
				d4close ( data_file ) ;
					return FALSE ;
			}        
		    if ( f4type ( field_ref ) == 'C' ) {
			f4assign ( field_ref , ( char * ) &m_field_string [(i-1)*30 + 1] );
		    }
		    else {
			f4assign_int ( field_ref , atoi (( char * ) &m_field_string [(i-1)*30 + 1]) );
		    }
		}
	}
    else{
	
	for ( int i =0; m_fieldname_buf[i*30] != NULL ; i ++ ){
		field_ref = d4field ( data_file, &m_fieldname_buf[i*30] );
		
		if ( f4type ( field_ref ) != m_field_string [ i*30 ] ) { 
			d4close (data_file ) ; 
			return FALSE ; 
		}       
		if ( f4type ( field_ref ) == 'C' ) {
			f4assign ( field_ref , ( char * ) &m_field_string [i*30 + 1] );
		}
		else {
			f4assign_int ( field_ref , atoi (( char * ) &m_field_string [i*30 + 1]) );
		}   
	}
    
    }
    field_ref = d4field_j ( data_file, d4num_fields ( data_file ) ) ;
    f4assign ( field_ref, "*"  );
    
    d4append ( data_file );
    d4close ( data_file );
    return TRUE ;
}


////////////////////////////////////////////////////////
//////////public function......
int Codebase :: readfile ( char far * tablename )
{
	DATA4 * data_file=0;
    
    _chdir ( directory  );
    
    if ( ( data_file = d4open ( &code_base , m_File01Name ) ) == NULL ) {
    
		return FAIL ; ////DB01FILE DOES NOT EXIST .......
    }
    
    TAG4 * tag = d4tag ( data_file , "TBNAME_TAG" );
    d4tag_select ( data_file , tag );
    int rc = d4seek ( data_file , strlwr( tablename )) ;
    if ( rc == 0 ){
		d4close ( data_file );
		return  TRUE ;////TABLE EXIST IN DBFILE01 .........
    }  
    d4close ( data_file ) ;
    return FALSE ;	
}

int Codebase :: readfile ( char far * tablename, char far * fieldname )
{
	DATA4 * data_file=0;
    _chdir ( directory  );
    
    strcpy ( m_TableFileName, tablename ); 
	strcat ( m_TableFileName, ".dbf" );
	
    if ( ( data_file = d4open ( &code_base , m_File02Name ) ) == NULL ) {
    
		return FAIL ; ////TABLE DOES NOT EXIST .......
    }
    
    TAG4 * tag = d4tag ( data_file , "COLNAME_TAG" );
    d4tag_select ( data_file , tag );
    int rc = d4seek ( data_file ,strlwr ( fieldname) ) ;
    //if ( f4int ( d4field_j ( data_file,4 ) ) != 1 ) rc = 1;
    
    if ( rc != 0 ){
		d4close ( data_file );
		return  FALSE  ;////FIELD DOES NOT EXIST IN DBFILE01 .........
    }  
    d4close ( data_file );  
    
   if ( ( data_file = d4open ( & code_base, m_TableFileName ) ) == NULL ) {
    	
    	return FALSE ; ////TABLE DOES NOT EXIST.........
    }
    
    char buf [20];
    
    for ( int  i = 1 ; i <=  d4num_fields( data_file ) ;  i ++ ){
    	
    	
    	if (  strcmp ( strupr ( fieldname ) , f4name ( d4field_j ( data_file, i ))	) == 0 ) {
    		
    		d4close ( data_file );
    		return i ;
        }
    }
    d4close ( data_file );
    return FALSE ;	
}
int Codebase :: Getfieldnum ( char * tablename )
{
	DATA4 * data_file=0;
    _chdir ( directory  );
    
    strcpy ( m_TableFileName, tablename ); 
	strcat ( m_TableFileName, ".dbf" );
	
    if ( ( data_file = d4open ( &code_base , m_TableFileName ) ) == NULL ) {
		return FAIL ; ////TABLE DOES NOT EXIST .......
    }
    int  i = d4num_fields( data_file ) ;
    d4close ( data_file );
    return i;
}

int Codebase :: Getfieldname ( char * tablename , int i ,char * fieldname)
{
	DATA4 * data_file=0;
    _chdir ( directory  );
    
    strcpy ( m_TableFileName, tablename ); 
	strcat ( m_TableFileName, ".dbf" );
	
    if ( ( data_file = d4open ( &code_base , m_TableFileName ) ) == NULL ) {
		return FAIL ; ////TABLE DOES NOT EXIST .......
    }
    strcpy ( fieldname , f4name ( d4field_j ( data_file, i )));
    d4close ( data_file );
    return TRUE;
}

//////////////////////////////////
/////private ....function ///////////////////////////////////////////////////////////////

void Codebase :: makename (char * DbName )
{    
	strcpy ( m_DatabaseName, DbName);        
    //strcat ( m_DatabaseName, "    " );
	
    strcpy ( m_File01Name, DbName);      
    strcat ( m_File01Name,"00000000");
    m_File01Name[7] = NULL ;
    strcat ( m_File01Name, "1.dbf" );
    //m_File01Name[12] = NULL;
    
    strcpy ( m_File02Name, DbName);      
    strcat ( m_File02Name,"00000000");
    m_File02Name[7] = NULL ;
    strcat ( m_File02Name, "2.dbf");
    //m_File02Name[12] = NULL;
    
	strcpy ( directory, "c:\\database\\" );
	//directory [14] = NULL ;
	strcat ( directory, m_DatabaseName ); 
	//strcat ( directory, "000" );
	//directory [20] = NULL;
    
}

int Codebase :: MyOpen   (DATA4 * data_file , char * FileName )
{
	data_file = 0;
	CTime StartTime = CTime :: GetCurrentTime() ;
	CTime EndTime ;   
    int TimeGap;
    int StartMinute = StartTime.GetMinute () ;
    
    if ( ( data_file = d4open ( &code_base, FileName ) ) == NULL ) return FALSE;
    
    e4exit_test  ( & code_base );
    
    int rc ;
    
    if ( ( rc = d4lock_file ( data_file )) == r4locked )  
         while (1) {
        	EndTime = CTime :: GetCurrentTime () ;
        	if ( EndTime.GetMinute() <= 2 ) StartMinute -= 60;
        	TimeGap = EndTime.GetMinute() - StartMinute;  
        
        	if ( TimeGap >= 2 ) return FALSE ;
        	if ( ( rc = d4lock_file ( data_file )) ==  0 ) break;
    	}
    return TRUE;  
    
}

int Codebase :: listfield (TAB_INFO * tab_info )
{
	m_tab_info = tab_info ;
    strcpy ( m_TableFileName, m_tab_info->TableName ); 
	strcat ( m_TableFileName, ".dbf" );
    return TRUE;
}