
#include < direct.h >
#include < windowsx.h >
#include < dos.h >



#define ERRORCODE -1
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
}

CMystring :: CMystring ( TAB_INFO * tab_info , FLAG_INFO * flag_info, char far * fieldname_buf,TAG_INFO * tag_info,char far * field_string)
{
	m_tab_info  = tab_info ;
	m_flag_info = flag_info ;
    m_fieldname_buf = fieldname_buf ;
    m_tag_info = tag_info ;
    m_field_string = field_string;
    //m_tagname_buf = tagname_buf ;
}


CMystring :: ~CMystring ()
{
}   

void  CMystring :: parse (CString  string )
{
	m_sql_string = string ;
	m_index = 0;
	m_codenum = ERRORCODE;
	
	if ( match ( "database" ) ) {
		if ( ! dbparse () ) return ;    
	    m_codenum = DATABASE ;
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
			else if ( match ( "update" ) ){
				if ( ! updateparse () ) return ;
				m_codenum = UPDATE;
			     }
	  }
       }
}


void  CMystring :: blank()
{
	if ( m_sql_string.GetLength () <= m_index ) return ; //does not exist string ...
	while ( m_sql_string [m_index] == ' '|| m_sql_string [m_index] == '\t' )
    if ( m_sql_string.GetLength() <= (++m_index) )      break;
}


int CMystring :: strequal ( char * lit )
{
	int k = 0;
	while ( lit[k] ) {
		if ( m_sql_string [m_index] != lit[k] ) return FALSE ; /// DO NOT MATCH SQL STRING ...
	    k ++; 
	    if ( m_sql_string.GetLength() <= (++m_index) )      break;
	}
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



int  CMystring :: dbparse ()
{
	 char nullstring [10];
	 
	 if ( ! getstr ( db_name  ) ) return FALSE ;  //does not exist dbname ...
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
			if ( ! getstr ( & m_field_string [j*30+1] ))    return FALSE ;
			if ( ! match ( "\'") ) return FALSE ;   
		}
	    else  {
		m_field_string  [j*30] = 'N';
			if ( ! getstr ( & m_field_string [j*30+1] ))    return FALSE ;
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
	int i = 0;  int k =0;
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
		if ( ! getstr ( & m_fieldname_buf [i*30]) )     return FALSE ;
	    if ( ! getindex ( m_update_info[i].condstr ) ) return FALSE ;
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

int CMystring :: updateparse ()
{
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
	    if ( ! getindex ( m_update_info[i].condstr ) ) return FALSE ;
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









