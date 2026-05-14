#include "stdafx.h"
#include "d4all.h"
#include "header.h"
#include "parse.h" 
#include "code.h"
#include "sel.h"
#include "splitdoc.h"

#include < direct.h >
#include < windowsx.h >
#include < dos.h >
#include <ctype.h>


////////////////////////////////////////////////////////
///////////////////////////////////////////////////////
////////////my parsing class member function .........

CMystring :: CMystring ()
{
	m_index = 0;
}

CMystring :: CMystring (  CString  string )
{
	 m_sql_string = string ;
     m_index = 0;
     save_ii =0;
}

CMystring :: CMystring ( TAB_INFO * tab_info , FLAG_INFO * flag_info, char far * fieldname_buf,TAG_INFO * tag_info,char far * field_string, UPDATE_INFO *update_info )
{
	m_tab_info  = tab_info ;
	m_flag_info = flag_info ;
    m_fieldname_buf = fieldname_buf ;
    m_tag_info = tag_info ;
    m_field_string = field_string;
    m_update_info = update_info;
    //m_tagname_buf = tagname_buf ;
    pTotbuf = NULL;
    save_ii = 0;
}


CMystring :: ~CMystring ()
{
	delete pTotbuf ;
}   

void  CMystring :: parse (CString  string, CSplitDoc * pDoc )
{
	m_pDoc = pDoc;
	m_sql_string = string ;
	m_index = 0;
	m_codenum = ERRORCODE;
	
	if ( match ( "database" ) ) {
		if ( ! dbparse () ) return ;    
	    m_codenum = DATABASE ;
	}
	else  
		if ( match( "close" ) ) {
			if ( ! closedbparse () ) return ;
			m_codenum = CLOSEDB;
		}
	else if ( match ( "list" ) ) {
		if ( match ( "database" ))	m_codenum = LISTDB;
		else if ( match ( "table" ) ) m_codenum = LISTTB;
		else if ( match ( "field" ) ) {
			if ( !listfieldparse () )return ;
			m_codenum = LISTFD;
		}
	}
	else {
		if (m_index != 0 ) m_index = 0;
		if ( match ( "create" ) ) {
			if ( match ( "database" )){
				if ( ! dbparse()) return; /// dbname error found 
		    	m_codenum = CREATEDB;
		    }
		    else if ( match ( "table" )){
		    	if ( !createtbparse () ) return  ;  //table logic error found 
		    	m_codenum = CREATETB;
		    }
		}
		else if ( match ("insert" ) ) {
			if ( match ( "into" )) {
				if ( ! insertparse () ) return; // insert parsing error 
				m_codenum = INSERT ;
			}
		}
		else if ( match ("drop" ) ) {
			if ( match ( "database" ) ){
				if ( ! dbparse () ) return ;
				m_codenum = DROPDB;
			}
			else if ( match ( "table" )){
				if ( ! droptbparse () ) return ;
				m_codenum = DROPTB;
			}
		}
		else {
			if (m_index != 0 ) m_index = 0;
			if ( match ( "delete" ) ) {
				if ( match ( "from" ) ) {
					if ( ! delparse () ) return ;
					m_codenum = DELETE;
				}
			}
			else if ( match ( "update" ) ) {
				if ( ! updateparse () ) return ;
				m_codenum = UPDATE;
			}
			else if ( match ( "select" ) ) {
				if (!selectparse () ) return ;
				m_codenum = SELECT ;
			}
		}
	}
}


void  CMystring :: blank()
{
	if ( m_sql_string.GetLength () <= m_index ) return ; //does not exist string ...
	while ( m_sql_string [m_index] == ' '|| m_sql_string [m_index] == '\t' )
    if ( m_sql_string.GetLength() <= (++m_index) )      break;
    return ;
}


int CMystring :: strequal ( char * lit )
{
	int k = 0;
	
	if ( m_sql_string.GetLength () <= m_index ) return  FALSE ; //does not exist string ...
	
	while ( lit[k] ) {
		if ( m_sql_string [m_index] != lit[k] ) {
		          if ( k !=0 ) m_index -= k;
		          return FALSE ; /// DO NOT MATCH SQL STRING ...
	    }
	    k ++; 
	    if ( m_sql_string.GetLength() <= (++m_index) )    break; 
	}
    if ( k != strlen(lit) ) return FALSE;
    
    return k;
}


int  CMystring :: match (char * lit)
{
	blank ();
	int k;
	if ( k= strequal ( lit) ) return k;
	
	return FALSE;         
}

int CMystring :: getstr ( char   far * sendbuffer )
{
	blank ();
	int i = 0;
	char ch;
	
	if ( m_sql_string.GetLength () <= m_index ) {
	   sendbuffer [i] =  0;
	   return i ;
	}
	while ( i < 8 && ( ch = m_sql_string [m_index] ) != 0 &&  ch != ' ' && ch != '\t' && ch != '\'' && ch != ','&& ch != '=' ) {
		sendbuffer[i] = ch;
		i++;
		if ( m_sql_string.GetLength() <= (++m_index) )  break;
	}
	sendbuffer [i] = 0;
	return i ;
}

int CMystring ::  getstr1 ( char * sendbuffer, char * lim )
{
	int val = 0;
	int length = strlen ( lim );
	char  ch;
	int i = 0;
	
	blank ();
	
	if ( m_sql_string.GetLength () <= m_index ) {
	   sendbuffer [i] =  0;
	   return i ;
	}
	
	if ( isalpha (  m_sql_string [ m_index ] ) ) val = 1;
	
	while ( (ch = m_sql_string [ m_index ]) != 0 ) {
	    	
	    for ( int index= 0 ; index < length ; index++ ){
	    	if ( ch == lim [ index ] ) {
	    		sendbuffer [i] = 0;
	    		return i;
	    	}
	    }
	    
	    sendbuffer[i] = ch;
	    i++;
	    if ( m_sql_string.GetLength() <= (++m_index) )  break;
	    
	    ch = m_sql_string [ m_index ] ;
	    
	    if (  val   && ! ( isalpha ( ch ) || isdigit ( ch ) || ch == '_' ) ) break;
	    if ( val==0 &&   ( isalpha ( ch ) || isdigit ( ch ) || ch == '_' ) ) break;
	}
	
	sendbuffer [i] = 0;
	return i ;
}
 
int CMystring ::  getstr2 ( char * sendbuffer, char * lim )
{
	int val = 0;
	int length = strlen ( lim );
	char  ch;
	int i = 0;
	
	blank ();
	
	if ( m_sql_string.GetLength () <= m_index ) {
	   sendbuffer [i] =  0;
	   return i ;
	}
	
	if ( isalpha (  m_sql_string [ m_index ] ) ) val = 1;
	
	while ( (ch = m_sql_string [ m_index ]) != 0 ) {
	    	
	    for ( int index= 0 ; index < length ; index++ ){
	    	if ( ch == lim [ index ] ) {
	    		sendbuffer [i] = 0;
	    		return i;
	    	}
	    }
	    
	    sendbuffer[i] = ch;
	    i++;
	    if ( m_sql_string.GetLength() <= (++m_index) )  break;
	    
	    //ch = m_sql_string [ m_index ] ;
	    
	    //if (  val   && ! ( isalpha ( ch ) || isdigit ( ch ) || ch == '_' ) ) break;
	    //if ( val==0 &&   ( isalpha ( ch ) || isdigit ( ch ) || ch == '_' ) ) break;
	}
	
	sendbuffer [i] = 0;
	return i ;
}

int CMystring :: getindex  ( char   far * sendbuffer )
{
	blank ();
	int i = 0;
	char ch;
	
	if ( m_sql_string.GetLength () <= m_index ) {
	   sendbuffer [i] =  0;
	   return i ;
	}
	while ( i < 8 && ( ch = m_sql_string [m_index] ) != 0 &&  ch != ' ' && ch != '\t'  && ch != ',' ) {
		sendbuffer[i] = ch;
		i++;
		if ( m_sql_string.GetLength() <= (++m_index) )  break;
	}
	sendbuffer [i] = 0;
	return i ;
}



int CMystring :: getint ( char far * sendbuffer )
{
    blank ();
	int i = 0;
	while ( m_sql_string [m_index] >= '0' &&  m_sql_string [m_index]<= '9') {
		sendbuffer[i] = m_sql_string[m_index] ;
		i ++;
	    if ( m_sql_string.GetLength() <= (++m_index) )      break;
	}
	sendbuffer [i] = 0;
	return i ;
}

int CMystring :: pushbuffer ()
{
	if ( save_ii == 9 ) return FALSE ;
	m_save_index [save_ii++] = m_index ;
	return TRUE;
}

int CMystring :: popbuffer ()
{
	if ( --save_ii <0 ) return FALSE ;
	m_index = m_save_index [save_ii] ;
	return TRUE;
}

int CMystring :: skipbuffer ()
{
	if ( --save_ii < 0 ) return FALSE ;
	m_save_index [save_ii] = m_index ;
	return TRUE;
}


int  CMystring :: dbparse ()
{
	 char nullstring [10];
	 
	 if ( ! getstr ( db_name  ) ) return FALSE ;  //does not exist dbname ...
	 if ( getstr ( nullstring ) ) return FALSE ;  //
	 
	 return TRUE ;
}

int CMystring :: listfieldparse ()
{
	char nullstring [10];
	 
	 if ( ! getstr ( m_tab_info->TableName  ) ) return FALSE ;  //does not exist dbname ...
	 if ( getstr ( nullstring ) ) return FALSE ;  //
	 
	 return TRUE ;	
}

int  CMystring :: createtbparse ()
{
    int  i=0;
    char * field_size = new char [99];
    
    if ( ! getstr ( m_tab_info->TableName ))  { delete field_size; return FALSE ; }
	if ( ! match("(") ) { delete field_size; return FALSE ; } // "(" error... 
	
	while (1) {
		
		if ( ! getstr ( & m_fieldname_buf [i*30] ) ) { delete field_size; return FALSE ;}//does not exist fieldname....
		m_flag_info[i].FieldName = &m_fieldname_buf [i*30];
		strcpy ( m_tab_info->Col[i], m_flag_info[i].FieldName );
		
		m_tag_info[i].field_name = & m_fieldname_buf [i*30];
		//strcpy (&m_tagname_buf[i*30] , &m_fieldname_buf [i*30]); 
		//strcat ( &m_tagname_buf[i*30], "_tag" ); 
		m_tag_info[i].tag_name  = & m_fieldname_buf [i*30];
		
		for ( int j = 0 ; j < i ;  j++ ){
			if ( ! strcmp ( ( const char _far * ) & m_flag_info[j].FieldName[0],  
				  ( const char _far * ) & m_flag_info[i].FieldName[0] ) ) 
		    {delete field_size; return FALSE ;} ///redefine field name .....
		}
		
		if ( match ( "char" )  ){
			
			m_flag_info[i].Attribute = 'C';
			m_flag_info[i].Blank     =  0; 
			if ( ! match ( "(" ) ) {delete field_size; return FALSE ; } // logic error :does not exist "("
			if ( ! getint( & field_size [0] ) ) { delete field_size; return FALSE ;}
			if ( ( m_flag_info [i].Length = atoi ( field_size ) ) <= 0 ) {delete field_size; return FALSE;}//
		    if ( ! match ( ")" )  ) {delete field_size; return FALSE ; } // logic error :does not exist ")"
		
		}
		else if ( match ( "int" )) {
		     
			m_flag_info[i].Attribute = 'N';
				m_flag_info[i].Blank     =  0; 
				if ( ! match ( "(" ) ) {delete field_size; return FALSE ; } // logic error :does not exist "("
				if ( ! getint ( & field_size [0] ) ) {delete field_size; return FALSE ; }
				if ( ( m_flag_info [i].Length = atoi ( field_size ) ) <= 0 ) {delete field_size; return FALSE;}//
			if ( ! match ( ")" )  ) {delete field_size; return FALSE ; } // logic error :does not exist ")"
		}  
		else if ( match ( "bmp" ) ){
			
			m_flag_info[i].Attribute = 'C';
			m_flag_info[i].Blank     =  0; 
			if ( ! match ( "(" ) ) {delete field_size; return FALSE ; } // logic error :does not exist "("
			if ( ! getint( & field_size [0] ) ) { delete field_size; return FALSE ;}
			if ( ( m_flag_info [i].Length = atoi ( field_size ) ) <= 0 ) {delete field_size; return FALSE;}//
		    if ( ! match ( ")" )  ) {delete field_size; return FALSE ; } // logic error :does not exist ")"
		
		} 
		else { delete field_size; return FALSE ; } // type does not match ....
	    
	    m_tag_info[i].blank1=0;
	    m_tag_info[i].blank2=0;
	    m_tag_info[i].blank3=0; 
	    
	    if ( match ( ")" ) ) break;
	    else if ( match ( "," )) i ++;
		 else  { delete field_size; return FALSE ; } //create table logic error...does not exist "," ")"
	}
	m_flag_info[++i].FieldName = "star_flag";
	m_flag_info[  i].Attribute = 'C';
	m_flag_info[  i].Length    = 1;
	m_flag_info[  i].Blank     = 0;
	
	m_tag_info [i].tag_name   = "star_flag_tag";
	m_tag_info [i].field_name = "star_flag";
	m_tag_info [i].blank1     = 0;
	m_tag_info [i].blank2     = 0;
	m_tag_info [i].blank3     = 0;
	
	m_tab_info->ColCnt  = i++ ;
	
	m_flag_info[i].FieldName = 0;
	m_flag_info[i].Attribute = 0;
	m_flag_info[i].Length    = 0;
	m_flag_info[i].Blank     = 0;
	
	m_tag_info [i].tag_name   = 0;
	m_tag_info [i].field_name = 0;
	m_tag_info [i].blank1     = 0;
	m_tag_info [i].blank2     = 0;
	m_tag_info [i].blank3     = 0;
	
	return TRUE ;
}

int  CMystring :: droptbparse ()
{
     char nullstring [10];
	 
	 if ( ! getstr ( m_tab_info->TableName ) ) return FALSE ;  //does not exist dbname ...
	 if ( getstr ( nullstring ) ) return FALSE ;  //
	 
	 return TRUE ;
}


int CMystring :: insertparse ()
{
	int k; 
    int i=0; int j = 0;
    
    if ( ! getstr ( m_tab_info->TableName ) ) return FALSE ;  //does not exist tbname ...
	
	if ( k =  match ("(" )) {
	     while (1) {
		  if ( ! getstr ( & m_fieldname_buf [i*30] ) ) return FALSE ;
		  if (    match ( ")" )  ) break;
		  if ( !  match ( "," ) ) return FALSE ;
		  i++;
	     }
	     m_fieldname_buf [++i*30] = 0;
	     if ( ! match ("value" ) ) return FALSE ;
	} 
	else  {  m_index -= k;
		 if ( ! match ( "values" )) return FALSE ;
		 m_fieldname_buf [i*30] = '*';
	}      
	if ( ! match ("(" ) )  return FALSE ;
	while (1) {
		if ( match ( "\'" ) ) {
			m_field_string  [j*30] = 'C';
			if ( ! getstr2 ( & m_field_string [j*30+1],")\'," ))    return FALSE ;
			if ( ! match ( "\'") ) return FALSE ;   
		}
	    else  {
		m_field_string  [j*30] = 'N';
			if ( ! getstr2 ( & m_field_string [j*30+1], ") \', " ))    return FALSE ;
	    }
	    if (  match  ( ")" ) ) break;
	    if ( !match ( ",") ) return FALSE ;
	    j ++;
	}
	char nullstring [10];
    if ( getstr ( nullstring ) ) return FALSE ;  
	 
	return TRUE ;
}

int CMystring :: delparse ()
{
	int i = 0;  
	int k =0;
	if ( ! getstr ( m_tab_info->TableName ) ) return FALSE ;  //does not exist tbname ...
	
	char nullstring [10];
	
	if ( ! ( k = getstr ( nullstring )) ) {
	    m_update_info [i].andor = '*';
		return TRUE;              
	}
	
	m_index -= k;
	if ( ! match ( "where" ) ) return FALSE ;
	m_update_info [i].andor = 'A';
	
	while (1) {
		
		if ( ! getstr ( & m_fieldname_buf [i*30] ) )     return FALSE ;
	    
	    if ( ! getstr1 ( m_update_info[i].condstr , "\ ") ) return FALSE ;
	    
	    char buf [20];
	    
	    if ( ! getstr2 (buf, "\t " ) ) return FALSE ;
                strcat ( m_update_info[i].condstr, buf );
	    
	    if ( ! ( k = getstr ( nullstring )) ) break;              
	    
	    if ( strcmp ( nullstring , "and" ) == 0 ) {
			m_update_info[++i].andor = 'A' ;
	    }
	    
	    else if ( strcmp(nullstring , "or" ) == 0 ){
			
			m_update_info[++i].andor = 'O' ;
		}
		
		else return FALSE ; 
	}
	m_update_info[++i].andor  = '*';
	
	return TRUE;
}


int CMystring :: closedbparse ()
{
	if ( ! match ("database" ) ) return FALSE ;
	return TRUE;	
}

int CMystring :: updateparse ()
{
	
	//if ( m_update_info == NULL ) delete m_update_info;
	
	//m_update_info =  new UPDATEINFO ;
	
	
	int  i =0; int k ;
	
	if ( ! getstr ( m_tab_info ->TableName ) ) return FALSE ;
	if ( ! match ("set" ) )  return FALSE ;
	if ( ! getstr ( & m_fieldname_buf [i*30] ) ) return FALSE ;
    if ( ! match ( "=" )  ) return FALSE ;
	if ( match ( "\'" ) ) {
			m_update_info[i].andor = 'C';
			if ( ! getstr ( m_update_info[i] .condstr ) )   return FALSE ;
			if ( ! match ( "\'") ) return FALSE ;   
		}
	    else  {
		m_update_info[i].andor = 'N';
			if ( ! getstr ( m_update_info [i]. condstr ) )  return FALSE ;
	    }
	char nullstring [10];
	if ( ! ( k = getstr ( nullstring )) ) {
	    m_update_info [++i].andor = '*';
		return TRUE;              
	}
	m_index -= k;
	if ( ! match ( "where" ) ) return FALSE ;
	m_update_info [++i].andor = 'A';
	
	while (1) {
		
		if ( ! getstr ( & m_fieldname_buf [i*30]) )     return FALSE ;
	    if ( ! getstr1 ( m_update_info[i].condstr, "\ " ) ) return FALSE ;
	    
	    char buf[20]; 
	    if ( ! getstr2 ( buf, "\t " ) ) return FALSE;
	    	strcat ( m_update_info[i].condstr, buf );
	    if ( ! ( k = getstr ( nullstring )) ) break;              
	    	  
	    //m_index -= k;
	    if ( strcmp ( nullstring , "and" ) == 0 ) {
		m_update_info[++i].andor = 'A' ;
	    }
	    else if ( strcmp(nullstring , "or" ) == 0 ){
			m_update_info[++i].andor = 'O' ;
		 }
		else return FALSE ; 
	}
	
	m_update_info[++i].andor  = '*';
	return TRUE;
}

int CMystring :: selectparse  ()
{
    pTotbuf  = new TOTbuf ;
	
	char  buf [10];
	
    initialize ();
    
    int index = m_index;
    
    if ( fnCol( 0 )&&  fnTab()&&
		 match("where ") && fnWhe() && fnGror()&& ! getstr ( buf ) ) return TRUE ;
	
	else{  
	
		m_index = index;
	
    	if ( initialize () &&fnCol( 0 )&& fnTab()&&
	         fnGror()&& !getstr ( buf ) )   return TRUE;
	
		else return FALSE ;
	}
}


int CMystring :: initialize ()
{
	
	pTotbuf->colptr.sw=0;
	pTotbuf->tabptr.TableCount=0;
	pTotbuf->colptr.ColCount1=0;
	pTotbuf->colptr.ColCount2=0;
	pTotbuf->condptr.condcnt=0;
	pTotbuf->condptr.condtag[0].AndOrsw=1;     //and
	pTotbuf->grorptr.OrderCount=0;
	pTotbuf->grorptr.GROUPorORDER=3;
	
    return TRUE ;
}

int CMystring :: fnCol  ( int  sw )
{
	int k=0;
	
	static int old_index ;
	
	if ( sw == 0 ) {
		old_index = m_index ;
		do {
			m_index -= k ;
			if ( ++ m_index > 100 )  return FALSE ;
		} 
		while ( ! ( k = match ( "from" ) ) );
	}
	else if ( sw == 1 ) { return fnCol1 ( old_index ); }
	
	return TRUE ;
}

int CMystring  :: fnCol1 ( int old_index )
{
    int index ;
    char fieldstr [20];
    
    index = m_index ;
    m_index = old_index ;
    
    if ( match ( "all" ) )  pTotbuf->colptr.sw = 0;
    else if ( match ( "distinct" ) || match ( "unique" ) ) pTotbuf->colptr.sw = 0;
    else if ( match ( "*" ) ) {
    	
    	//pTotbuf->colptr.sw =2;
    	
    	for ( int i = 0 ; i < pTotbuf->tabptr.TableCount ; i ++ ) {
    	    char buf[20] ;
    	    int num ;
    	    if ( ( num =  m_pDoc->database.Getfieldnum ( pTotbuf->tabptr.TableList[i].TabName ) )> 0 )
    	    	for ( int j = 1; j < num; j++ ){
    	    		m_pDoc->database.Getfieldname ( pTotbuf->tabptr.TableList[i].TabName, j , buf ); 
    	        	pTotbuf->colptr.ColList [pTotbuf->colptr.ColCount1].TableIndex = i	;
    	            strcpy ( pTotbuf ->colptr.ColList [pTotbuf->colptr.ColCount1++].ColName, buf );
   
    	    	}
    	    else return FALSE ;
    	}
    	
    	pTotbuf->colptr.ColCount2 = pTotbuf->colptr.ColCount1;
    	m_index = index ;
    	return TRUE;  
    
    }
    int retvalue;
    
    while (1){
    	if ( ( retvalue = getColumn ( fieldstr ) ) < 0) return FALSE ;		
        pTotbuf->colptr.ColList [pTotbuf->colptr.ColCount1].TableIndex = retvalue; 
        int sw =1;
        
        for ( int i = 0 ; i < pTotbuf->colptr.ColCount1 ; i++ ){
        	
        	if ( ! strcmp ( pTotbuf ->colptr.ColList[i].ColName , fieldstr ) &&
        	                pTotbuf ->colptr.ColList[i].TableIndex == pTotbuf ->colptr.ColList[pTotbuf->colptr.ColCount1].TableIndex ) 
        	{                
            	sw = 0;
            	break;
            }
        }
        
        if ( sw ){
            strcpy ( pTotbuf ->colptr.ColList [pTotbuf->colptr.ColCount1++].ColName, fieldstr );
        }
        else return FALSE ;
        if ( !match ( "," )) break;
    }    
    pTotbuf->colptr.ColCount2 = pTotbuf->colptr.ColCount1;
    m_index = index ;
    return TRUE;
}



int CMystring ::  fnTab    ()
{
	char tablestr [20];
	
	while (1) {
		
		getstr ( tablestr );
	    
	    if (  ! m_pDoc->database.readfile ( tablestr )  )  return FALSE ;
	    
	    int sw = 1;
	    
	    for ( int  i = 0 ; i < pTotbuf->tabptr . TableCount ; i++ ){
	    	if ( ! strcmp ( pTotbuf->tabptr.TableList [i].TabName, tablestr ) ) { sw = 0; break; }
	    }
	    if ( sw ) strcpy ( pTotbuf->tabptr.TableList [pTotbuf->tabptr.TableCount++]. TabName, tablestr );
	    
	    else return FALSE ;
	    
	    if (! match ( "," ) ) break;
	}
	
	return fnCol ( 1 ) ;
}


int CMystring :: getColumn ( char * fieldstr )
{
	int fieldsw=0 ;
	int sw = 1;
	char tablestr [20] ;
	
	int index = m_index ;
	
	getstr1 ( tablestr , "\t. " ) ;
	
	if ( ! match ( "." )  ) fieldsw = 1;
	
	getstr1 ( fieldstr, "\t " ) ;
	
	if ( tablestr[0] == NULL ) fieldsw = 1;
	
	if ( fieldsw ==0 ){
		
		if ( ! m_pDoc->database.readfile ( tablestr ) || m_pDoc->database.readfile( tablestr, fieldstr ) ) fieldsw = 1;
	
		for ( int i =0; i < pTotbuf->tabptr.TableCount ; i ++ ){
			if ( ! strcmp ( pTotbuf->tabptr.TableList[i].TabName, tablestr ) )
			{
				sw =0;
				break;
			}
		}
		if ( sw ) { m_index = index ;   return -1; }
		else return i ;
	}
	else {
		m_index = index;			
	    int tabcnt =0, tableindex;
	    getstr1 ( fieldstr, "\t " ) ;
	    
	    for ( int i =0; i < pTotbuf->tabptr.TableCount ; i ++ ){
			if ( m_pDoc->database.readfile ( pTotbuf->tabptr.TableList [i].TabName, fieldstr ) )
			{
				//sw = 0;
				//break;
			    tabcnt ++;
			    tableindex = i ;
			}
		}
	    if (tabcnt != 1 ) { m_index = index ; return -1;  }
	    else return tableindex;
	}
	
}                                    

int CMystring ::    fnWhe ()
{
    int sw=0;
	
	char buff[20] ;
	
	while ( 1 ){
		
		pushbuffer();
		
		if ( getstr1 ( buff, "\t. " ) <= 0 )   break;
		
		popbuffer();
		
		pushbuffer();
		
		sw=1;
		
		if      ( fnWhe2    () )  skipbuffer ();
		
		else if ( popbuffer () && pushbuffer () && fnWhe3() ) skipbuffer();
		
		else if ( popbuffer () && pushbuffer () && fnWhe4() ) skipbuffer();
		
		else if ( popbuffer () && pushbuffer () && fnWhe1 ()) skipbuffer();
		
		else {
			
			skipbuffer () ;
			return FALSE ;
		}
		
		if     ( match ( "and " )|| match("AND ") ) {
			pTotbuf->condptr.condcnt++;
			pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].AndOrsw=1;
		}
		else if ( match ( "or " ) ) {
			 	pTotbuf->condptr.condcnt++;
				pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].AndOrsw=0;
		     }
		else if ( match ( "group by " ) || match ( "order by " ) ) {
					skipbuffer();
					break;
			  }
	}
	
	if ( sw ) pTotbuf->condptr.condcnt++;
	
	return TRUE;
}


int CMystring ::    fnWhe1 ()
{
    pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].Condsw=1;
	pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationCnt=0;
	
	char fieldstr1[20], fieldstr2[20];		
	
	int retvalue;
	
	while ( 1 ) {
		
		int rel_i = pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationCnt;
		
		if ( ( retvalue = getColumn ( fieldstr1 ) ) >=0 ) {
		    
		    pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].relationtag[rel_i].CondOrStrsw=0;
		    pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].relationtag[rel_i].tag.TableIndex = retvalue;
			
			int sw=1;
			
			for ( int i = 0 ; i < pTotbuf->colptr.ColCount2 ; i++ ){
				
				if( 0 == strcmp ( pTotbuf->colptr.ColList[i].ColName, fieldstr1 ) && 
				    
				    pTotbuf->colptr.ColList[i].TableIndex==
				    pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].relationtag[rel_i].tag.TableIndex) {
				    	sw=0;
				    	break;
				    }
			}
			
			if(sw){
				
				pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationtag[rel_i].tag.ColIndex=
				                 pTotbuf->colptr.ColCount2;
				
				strcpy(pTotbuf->colptr.ColList[pTotbuf->colptr.ColCount2].ColName,fieldstr1 ) ;
				pTotbuf->colptr.ColList [ pTotbuf->colptr.ColCount2++].TableIndex=
				pTotbuf->condptr.condtag[ pTotbuf->condptr.condcnt].relationtag[rel_i].tag.TableIndex;
			
			}
			else {
				pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationtag[rel_i].tag.ColIndex = i;
			}
			
			pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationCnt++;
		}
		else{
			if( getstr1 ( fieldstr2, "\t. " ) <= 0 ) break;
			
			if( rel_i > 0 && 1 == pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationtag[rel_i-1].CondOrStrsw){
				strcat(pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationtag[rel_i-1].condStr, fieldstr2 );
			}
			else{
				pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationtag[rel_i].CondOrStrsw=1;
				strcpy(pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationtag[rel_i].condStr, fieldstr2);
				pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].relationCnt++;
			}
		}
	    int index = m_index ;
		
		if(  match("and") || match ( "or" ) || match ( "group by" ) || match ("order by" ) )  { m_index = index ;break; }
	
	}
	return TRUE;
}

int CMystring ::    fnWhe2 ()
{
	pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].Condsw = 2;
	pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].intag.inCnt = 0;
	
	char fieldstr2 [20];		
	int retvalue;
	
	if ( ( retvalue = getColumn (  fieldstr2 ) ) < 0 ) return FALSE;
	
	pTotbuf->condptr.condtag [pTotbuf->condptr.condcnt].intag.Notsw = 0;
	
	if ( match("not ") ) pTotbuf->condptr.condtag [pTotbuf->condptr.condcnt].intag.Notsw = 1;
	
	if ( ! match("in") || ! match ("(") ) return FALSE ;

	pTotbuf->condptr.condtag [pTotbuf->condptr.condcnt].intag.TableIndex = retvalue;
	
	int sw=1;
	
	for ( int i = 0 ; i < pTotbuf->colptr.ColCount2; i++ ) {
		if ( 0 == strcmp ( pTotbuf->colptr.ColList[i].ColName,fieldstr2 ) && 
		     pTotbuf->colptr.ColList[i].TableIndex==
		     pTotbuf->condptr.condtag [pTotbuf->condptr.condcnt].intag.TableIndex )
		{
			sw=0;
			break;
		}
	}
	
	if ( sw ) {
		
		pTotbuf->condptr.condtag  [ pTotbuf->condptr.condcnt].intag.ColIndex = pTotbuf->colptr.ColCount2;
		strcpy(pTotbuf->colptr.ColList [ pTotbuf->colptr.ColCount2 ].ColName, fieldstr2 );
		pTotbuf->colptr.ColList [ pTotbuf->colptr.ColCount2++ ].TableIndex=
		pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].intag.TableIndex;
	
	} 
	else {
		
		pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].intag.ColIndex = i ;
	}
	
	pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].intag.inStr[
		pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].intag.inCnt][0] = 0;

	char string [20];
	
	while(1){
		
		if ( getstr1 ( string ,"),") <=0 ) return FALSE ;
		
		strcat( pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].intag.inStr[
			pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt].intag.inCnt], string );

		if(match(")"))break;
		
		else if(match(",")){
			
			pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].intag.inCnt++;
			pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].intag.inStr[
				pTotbuf->condptr.condtag[pTotbuf->condptr.condcnt ].intag.inCnt][0]=0;
		}
	}
	
	pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].intag.inCnt++;
	
	return TRUE;
}

int CMystring ::    fnWhe3 ()
{
	 
	// ptotbuf ->condptr.condtag [pTotbuf->condptr.condcnt].betweentag; 
	
	pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].Condsw=3;
	
	char fieldstr[20] ;		
	int retvalue ;
	
	if ( ( retvalue = getColumn ( fieldstr ) ) < 0 ) return FALSE ;
	
	pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].betweentag.Notsw = 0;
	
	if ( match ("not " ) ) pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].betweentag.Notsw = 1;
	
	if ( ! match ( "between " ) ) return FALSE ;

	pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].betweentag.TableIndex = retvalue;
	
	int sw=1;
	
	for ( int i = 0 ; i < pTotbuf->colptr.ColCount2 ; i++ ) {
		
		if( 0 == strcmp ( pTotbuf->colptr.ColList[i].ColName, fieldstr ) && 
		    pTotbuf->colptr.ColList[i].TableIndex==
		    pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].betweentag.TableIndex)
		{
		    sw=0;
		    break;
		}
	}
	
	if ( sw ) {
		
		pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].betweentag.ColIndex =
		              pTotbuf->colptr.ColCount2;
		strcpy ( pTotbuf->colptr.ColList [ pTotbuf->colptr.ColCount2 ].ColName, fieldstr );
		pTotbuf->colptr.ColList [ pTotbuf->colptr.ColCount2++ ].TableIndex=
		pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].betweentag.TableIndex;
	}
	else{
		
		pTotbuf->condptr.condtag [pTotbuf->condptr.condcnt].betweentag.ColIndex = i;
	}
	
	pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].betweentag.BETWEENStr1[0]=0;
	pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].betweentag.BETWEENStr2[0]=0;
    
    char string [20];
	
	while ( 1 ) {
		
		if ( getstr1 ( string , "\t " ) <= 0 ) return FALSE ;
		strcat ( pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].betweentag.BETWEENStr1, string );
		
		if ( match ( "and " ) ) {
			
			if ( getstr1 ( string,"\t " ) <= 0 ) return FALSE ;
			strcat ( pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].betweentag.BETWEENStr2, string );
			break;
		}
	}
	
	while(1){
		
		int index = m_index;
		if ( getstr1 ( string, "\t " ) <= 0 ) { m_index = index ;  break; }
		strcat ( pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].betweentag.BETWEENStr2, string );

		if ( match ( "and ") || match ("or ") || match ("group by ") || match ("order by " ) ) { m_index = index ; break;}
		//if ( getstr1 ( string, "\t " ) <= 0 ) { m_index = index ;  break; }
		//strcat ( pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].betweentag.BETWEENStr2, string );
	}
	
	return TRUE;
}

int CMystring ::    fnWhe4 ()
{
    pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].Condsw = 4;
	
	char string [20];		
	int retvalue;
	
	if ( ( retvalue = getColumn ( string ) ) < 0 ) return FALSE ;
	
	pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].matchtag.Notsw = 0 ;
	
	if ( match ("not ") ) pTotbuf->condptr.condtag [pTotbuf->condptr.condcnt].matchtag.Notsw = 1;
	
	if ( !match("match ") && ! match("matches ") && ! match ("like ") ) return FALSE ;

    pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].matchtag.TableIndex = retvalue;
	
	int sw=1;
	
	for ( int i = 0 ; i < pTotbuf->colptr.ColCount2; i ++ ) {
		
		if ( 0 == strcmp ( pTotbuf->colptr.ColList[i].ColName, string ) && 
		     pTotbuf->colptr.ColList[i].TableIndex==
		     pTotbuf->condptr.condtag [pTotbuf->condptr.condcnt].matchtag.TableIndex )
		{
			sw=0;
			break;
		}
	}
	
	if ( sw ) {
		
		pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].matchtag.ColIndex = pTotbuf->colptr.ColCount2;
		strcpy ( pTotbuf->colptr.ColList [pTotbuf->colptr.ColCount2].ColName, string );
		pTotbuf->colptr.ColList [ pTotbuf->colptr.ColCount2++ ].TableIndex =
		pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].matchtag.TableIndex;
	}
	else{
		
		pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt ].matchtag.ColIndex = i;
	}

	if ( getstr1 ( string ,"\t " ) <= 0 ) return FALSE ;
	
	strcpy ( pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].matchtag.MATCHStr, string ) ;
	
	while ( 1 ) {
		int index = m_index ;
		if ( match ( "and " ) || match ( "or " ) || match ( "group by ") || match ( "order by " ) ) {m_index = index ; break; }
		if ( getstr1 ( string, "\t " ) <= 0 ) break;
		strcat ( pTotbuf->condptr.condtag [ pTotbuf->condptr.condcnt].matchtag.MATCHStr, string );
	}
	
	return TRUE;
}


int CMystring ::  fnGror ()

{
	if      ( match ( "group by " ) ) pTotbuf->grorptr.GROUPorORDER = 0;
	else if ( match ( "order by " ) ) pTotbuf->grorptr.GROUPorORDER = 1;
	
	char str1[20],str2[20];		
	
	int sw=0;
	
	while ( getstr1 (str1,"\t. ") ){
		
		sw = 1 ;
		if ( ! match (".") ) return FALSE;
		
		getstr1 ( str2, "\t " );
		
		/*strcat(str1,"          ");
		str1[NAMELEN]=0;
		strcat(str2,"          ");
		str2[NAMELEN]=0;            */
		
		if ( ! m_pDoc->database.readfile ( str1 ) || ! m_pDoc->database.readfile ( str1, str2 ) ) return FALSE ;
		
		int sw=1;
		
		for ( int i = 0 ; i < pTotbuf->tabptr.TableCount ; i ++ ){
			
			if ( 0 == strcmp ( pTotbuf->tabptr.TableList[i].TabName, str1 ) ) 
			{
				sw=0;
				break;
			}
		}
		
		if ( sw  ) return FALSE;
		
		sw=1;
		
		for ( i = 0 ; i < pTotbuf->colptr.ColCount1 ; i++ ) {
			
			if ( 0 == strcmp ( pTotbuf->colptr.ColList[i].ColName, str2 ) )
			{
				sw=0;
				break;
			}
		}
		
		if ( sw ) return FALSE ;
		
		else { 
			
			pTotbuf->grorptr.OrderList [ pTotbuf->grorptr.OrderCount].ColIndex = i ;
		}
		
		if ( pTotbuf->grorptr.GROUPorORDER==0 )  break;
		else if ( match ( "asc" ) ) {
			pTotbuf->grorptr.OrderList [pTotbuf->grorptr.OrderCount].ASCorDESC = 0;
		}
		else if ( match ( "desc" ) ) {
			pTotbuf->grorptr.OrderList [ pTotbuf->grorptr.OrderCount ].ASCorDESC = 1 ;
		}
		else return FALSE ;
		
		if ( match ( "," ) ) pTotbuf->grorptr.OrderCount++;
		else break;
	}
	
	if ( sw ) pTotbuf->grorptr.OrderCount++;
	
	return TRUE ;
}





