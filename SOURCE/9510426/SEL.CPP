#include "stdafx.h"
                   
#include "d4all.h"                   
#include "header.h"
#include "code.h"
#include "splitdoc.h"

//#include "c:\codebase\source\d4all.h"
//#include "header.h"
//#include "d4all.h"
#include "sel.h"
//#include "splitdoc.h"
//#include "c:\codebase\source\d4all.h"

#include < direct.h >
#include < windowsx.h >

//#include < dos.h >
 

CSelect :: CSelect (CSplitDoc * pDoc)
{
	m_pDoc = pDoc; //(CSplitDoc*)(CSplitApp*)AfxGetApp())->GetActiveDocument()
	
	d4close_all ( &(m_pDoc->database.code_base) );
	
	m_pMeminfo =  ( MEMINFO  * ) GlobalAllocPtr ( GMEM_MOVEABLE, sizeof (MEMINFO )  );

	
	m_pMeminfo->memCnt = 0;
	m_pMeminfo->memTot = 0;
	
	m_memory_flag = 0;
    m_length = 0;
    m_result = 1;
    
    m_rc  =  ( int  * ) GlobalAllocPtr ( GMEM_MOVEABLE, sizeof ( int ) * 20 );
    m_len  =  ( int  * ) GlobalAllocPtr ( GMEM_MOVEABLE, sizeof ( int ) * 20 );

}

CSelect :: ~CSelect ()
{
    int i;
    //delete  m_pMeminfo;
    
    GlobalFreePtr  ( m_pMeminfo );
    GlobalFreePtr  ( m_rc );
    GlobalFreePtr  ( m_len );
    
    /*if ( m_memory_flag ) {
    	for ( i = 0 ; i < m_pMeminfo->memCnt; i ++ ) {
    		GlobalFreePtr ( m_pMeminfo->ptr[i] ) ;
    	}
    }*/
}

int CSelect :: Run ( TOTbuf * pTotbuf )
{
	if ( ! m_pDoc->database.m_flag ) return FALSE;  
	m_pTotbuf = pTotbuf ;
	
	MemoryFree ();
	
	if ( ! Init() ) return FALSE ;
    
    start1:
    
    Do();
    
    for ( int i = m_pTotbuf->tabptr.TableCount-1 ; i > -1 ; i -- ){
		m_rc [i] = d4skip ( m_pData_file [i], 1L );
		if ( m_rc [i] == r4success ) goto start1;
        else m_rc [i] = d4top ( m_pData_file [i] );
    }
    return TRUE;

}


int CSelect :: Init ()
{
	int i; int j;
	
	m_pMeminfo->memCnt = 0;
	m_pMeminfo->memTot = 0;
	
    m_length = 0;
    m_result = 1;

	_chdir ( m_pDoc->database.directory );
	
	for (  i = 0 ; i < m_pTotbuf->tabptr.TableCount  ; i ++ ) {
		
		char tablefilename [20];
		
		strcpy ( tablefilename , m_pTotbuf->tabptr.TableList[i].TabName  ); 
	    strcat ( tablefilename , ".dbf" );
	    
	    if ( ( m_pData_file[i] = d4open ( &(m_pDoc->database.code_base), tablefilename )) == 0 ) return FALSE ;
	    
	}
    
    for ( i = 0 ; i < m_pTotbuf->tabptr.TableCount ; i ++ ){
    	m_rc [i] = d4top ( m_pData_file[i] );
    }
    
    for (  i = 0 ; i < m_pTotbuf->colptr.ColCount2 ; i ++ ){
        m_pField_ref[i] = d4field ( m_pData_file [m_pTotbuf->colptr.ColList[i].TableIndex], 
                                    m_pTotbuf->colptr.ColList[i].ColName );
        
    }
    
    if ( m_pTotbuf->colptr.sw == 2 ) {
		
		for ( i = 0 ; i < m_pTotbuf->tabptr.TableCount ; i ++ ) {
			
			for ( j = 1 ; j <= d4num_fields ( m_pData_file [i] ) ; j ++ ) {
				FIELD4 * l_field_ref = d4field_j ( m_pData_file [i], j ) ;
				m_len [i] =  ( f4len ( l_field_ref ) + f4decimals ( l_field_ref ) )+1 ;
				m_length += ( f4len ( l_field_ref ) + f4decimals ( l_field_ref ) )+1 ;
			}
		}
	}else{
		
		for(i = 0 ; i < m_pTotbuf->colptr.ColCount1 ; i++ ) {
			m_len [i] =  ( f4len ( m_pField_ref [i] ) + f4decimals ( m_pField_ref [i] ) )+1;
			m_length += ( f4len ( m_pField_ref [i] ) + f4decimals ( m_pField_ref [i] ) )+1;
		}
	}
	//if ( m_pTotbuf->colptr.sw == 2 ) 
	
	if ( ! Memory () ) return TRUE ; 
    
    //TitleSave ()  ;
    
    return TRUE;
}


int CSelect :: Memory ()
{
	
	m_pMeminfo->memTot += sizeof ( char * ) * 100 + ( m_length ) * 100; 
	m_pMeminfo->ptr [m_pMeminfo->memCnt ++] = ( char * ) GlobalAllocPtr ( GMEM_MOVEABLE, sizeof ( char * ) * 100 );
	
	for ( int i = 0 ; i < 4 ; i ++ ) {
		m_ptr [i] = 
		m_pMeminfo->ptr2 [ ( m_pMeminfo->memCnt-1 ) * 4 + i ]; 
	}
	
	m_pMeminfo ->ptr [ m_pMeminfo->memCnt ++ ] = ( char * ) GlobalAllocPtr ( GMEM_MOVEABLE, ( m_length ) * 100 ) ;
	
	for (  i = 0 ; i < 100 ; i ++ ) {
		( m_ptr2 ) [i]	= & m_pMeminfo->ptr [m_pMeminfo->memCnt -1][m_length * i];
	}
	
	m_memory_flag = 1;
    
    m_index = 0;
    
    return TRUE;
}

int CSelect :: MemoryFree ()
{
	int i =0;
	
	if ( m_memory_flag ) {
    	for ( i = 0 ; i < m_pMeminfo->memCnt; i ++ ) {
    		GlobalFreePtr ( m_pMeminfo->ptr[i] ) ;
    	}
    }
	m_memory_flag = 0;
    
    return TRUE;
}


int CSelect :: TitleSave ()
{
   int index = 0;
   
   if ( m_pTotbuf -> colptr.sw == 2 ) {
		
		for ( int i = 0 ; i < m_pTotbuf ->tabptr.TableCount ; i ++ ) {
			
			for ( int j = 1 ; j <= d4num_fields ( m_pData_file [ i ] ) ; j ++ ) {
				
				FIELD4 * l_field_ref = d4field_j ( m_pData_file [i], j );
				int len = ( f4len ( l_field_ref ) + f4decimals ( l_field_ref ) ) ;
				                     char ssss [20] ;         
				 strcpy (    ssss,  f4name(l_field_ref) ) ;
				strncpy ( & ( ( m_ptr2 )[m_index][index] ), f4name(l_field_ref), len );
				index += len;
				(m_ptr2) [ m_index ][index-1] = '*' ;
			}
		}
	}else{
		
		for ( int i = 0 ; i < m_pTotbuf->colptr.ColCount1 ; i ++ ) {
			
			//int tableindex = m_pTotbuf->colptr.ColList [i] .TableIndex ;
			int len = ( f4len ( m_pField_ref [i] ) + f4decimals ( m_pField_ref[i] ) );
			char ssss [20] ;         
				 strcpy (    ssss,  f4name ( m_pField_ref [i] )) ;
			strncpy ( & ( (m_ptr2)[m_index][index] ), f4name( m_pField_ref [i] ), len ) ;
			index +=len;
			(m_ptr2)[ m_index ][index-1]='*';
		}
	}
    
    for ( int i = 0; i < m_length ; i ++ ) {
    	if ( (m_ptr2)[m_index][i] == 0 )  (m_ptr2)[m_index][index] = ' ';
    }
	( m_ptr2 ) [ m_index ] [ m_length-1 ] = 0 ;
	
	++ m_index;
	
	return TRUE; ;
}  

int CSelect :: Do ()
{
	m_result = 1;
	
	for ( int i = 0 ; i < m_pTotbuf->condptr.condcnt ; i++ ) {
		
		int retvalue;
		
		if ( m_pTotbuf->condptr.condtag[i].Condsw == 1 ) {
			
			if ( ( retvalue = Eval1 (i) ) < 0 ) {
				strcpy ( ( m_ptr2 ) [ m_index++], "expression failure" ) ; 
				return FALSE ;
			}
		}
		else if ( m_pTotbuf->condptr.condtag[i].Condsw == 2 ) {
			
				if ( ( retvalue = Eval2 (i) ) < 0 ) {
					strcpy ( ( m_ptr2 ) [ m_index++], "expression failure" ) ; 
					return FALSE ;
				}
		}
		else if ( m_pTotbuf->condptr.condtag[i].Condsw==3 ) {
				if ( ( retvalue = Eval3 (i) ) < 0 ) {
					strcpy ( ( m_ptr2 )[m_index++],"expression failure" );
					return FALSE ;
				}
		}
		else if ( m_pTotbuf->condptr.condtag[i].Condsw == 4 ) {
				if ( ( retvalue = Eval4 (i) ) < 0 ) {
					strcpy ( ( m_ptr2 )[m_index++],"expression failure");
					return FALSE ;
				}
		}
		
		if ( retvalue > 0 ) {
			if ( m_pTotbuf->condptr.condtag[i].AndOrsw ) {
				if ( m_result ) m_result = 1 ;
				else m_result = 0 ;
			}
			else m_result = 1 ;
		}
		else{
			if ( m_pTotbuf->condptr.condtag[i].AndOrsw ) m_result = 0 ;
			else {
				if ( m_result ) m_result = 1 ;
				else m_result = 0 ;
		    }
		}
	}
    
    if ( m_result ) Save ();
    
    return TRUE;
}   


int CSelect :: Save ()
{
	int index = 0 ;
	
	if ( m_pTotbuf->colptr.sw == 2 ) {
		
		for ( int i = 0 ; i < m_pTotbuf->tabptr.TableCount ; i ++ ) {
			
			for ( int j = 1 ; j <= d4num_fields ( m_pData_file [i] ) ; j ++ ) {
				
				FIELD4 * l_field_ref = d4field_j ( m_pData_file [ i], j ) ;
				d4skip ( m_pData_file [i], 0L ) ;
				
				if ( f4type ( l_field_ref ) == 'C' ) {
					strcpy ( &( (m_ptr2) [m_index][index] ), f4str ( l_field_ref ) );
				}
				else{
					char * buf;
					itoa ( f4int ( l_field_ref), buf, 10 );
				    strcpy ( &( (m_ptr2)[m_index][index]),buf );
				}
				
				index += ( f4len ( l_field_ref ) + f4decimals ( l_field_ref ) ) + 1 ;
			}
		}
	}
	
	else {
		
		for ( int i = 0 ; i < m_pTotbuf->colptr.ColCount1 ; i ++ ) {
			
			d4skip ( m_pData_file [ m_pTotbuf->colptr.ColList[i].TableIndex ], 0L );
			
			if ( f4type (m_pField_ref [i]) == 'C' ) {
				strcpy ( &( (m_ptr2) [m_index][index] ), f4str ( m_pField_ref [i] ) ) ;
			}
			else{
				char  buf[10];
				itoa ( f4int ( m_pField_ref [i] ), buf, 10 );
			    strcpy ( &( (m_ptr2)[m_index][index]),buf );
			}
			
			index += ( f4len ( m_pField_ref [i]) + f4decimals ( m_pField_ref [i] ) )+1;
		} 
	}
	//for ( int i = 0 ; i < m_length ; i ++ ){
	//	if ( ( m_ptr2 )[m_index][index] == 0 ) ( m_ptr2)[m_index][index] = ' ' ;
	//}
	//(m_ptr2)[m_index][ m_length - 1 ] = 0 ;
	
	if ( ++ m_index > 99 ) Memory ();
    
    return TRUE;
}	


int CSelect :: Eval1 ( int cond_index )
{
	condTag  * condtag = ( condTag * ) & m_pTotbuf ->condptr.condtag[ cond_index ];
	char far * result;
	EXPR4 * expr;
	char parseBuf[50]={""};
	
	for ( int j=0 ; j < condtag->relationCnt; j++ ) {
		
		if ( condtag->relationtag[j].CondOrStrsw ) {
			
			strcat ( parseBuf, condtag->relationtag[j].condStr ) ;
		}
		else {
			
			d4skip ( m_pData_file [ condtag->relationtag[j].tag.TableIndex ], 0L ) ;
			
			if ( f4type ( m_pField_ref [condtag->relationtag[j].tag.ColIndex] ) =='C' )
			
			strcat( parseBuf, "\"" ) ;
			
			expr = expr4parse ( m_pData_file [condtag->relationtag[j].tag.TableIndex],
			                    f4name(m_pField_ref[condtag->relationtag[j].tag.ColIndex]));
			expr4vary ( expr, &result ) ;
			
			result [ f4len ( m_pField_ref [condtag->relationtag[j].tag.ColIndex] ) +
			         f4decimals ( m_pField_ref [condtag->relationtag[j].tag.ColIndex])]=0;
			
			strcat(parseBuf,result);
			
			d4skip ( m_pData_file [ condtag->relationtag[j].tag.TableIndex ], 0L ) ;
			if ( f4type ( m_pField_ref [condtag->relationtag[j].tag.ColIndex] ) =='C' )
			
			strcat( parseBuf, "\"" ) ;
		
		}
		strcat(parseBuf," ");
	}
	
	if ( ( expr = expr4parse ( m_pData_file[0], parseBuf)) ==0 ) {
		expr4free(expr); 
		return -1;
	}
	int trueorfalse  = expr4true ( expr ) ;
	
	expr4free ( expr ) ; 
	return trueorfalse  ;	
}


int CSelect :: Eval1 ( condTag *  condtag  )
{
	//condTag  * condtag = ( condtag * ) & m_pTotbuf ->condptr.condtag[ cond_index ];
	char far * result;
	EXPR4 * expr;
	char parseBuf[50]={""};
	
	for(int j=0 ; j < condtag->relationCnt; j++ ) {
		
		if ( condtag->relationtag[j].CondOrStrsw ) {
			
			strcat ( parseBuf, condtag->relationtag[j].condStr ) ;
		}
		else {
			
			d4skip ( m_pData_file [ condtag->relationtag[j].tag.TableIndex ], 0L ) ;
			
			if ( f4type ( m_pField_ref [condtag->relationtag[j].tag.ColIndex] ) =='C' )
			strcat( parseBuf, "\"" ) ;
			
			if ( f4name(m_pField_ref[condtag->relationtag[j].tag.ColIndex]) == NULL ) return 0;
			
			expr = expr4parse ( m_pData_file [condtag->relationtag[j].tag.TableIndex],
			                    f4name(m_pField_ref[condtag->relationtag[j].tag.ColIndex]));
			
			expr4vary ( expr, &result ) ;
			
			result [ f4len ( m_pField_ref [condtag->relationtag[j].tag.ColIndex] ) +
			         f4decimals ( m_pField_ref[condtag->relationtag[j].tag.ColIndex])]=0;
			
			strcat(parseBuf,result);
			
			if ( f4type ( m_pField_ref [ condtag->relationtag[j].tag.ColIndex] ) == 'C' )
			
			strcat(parseBuf,"\"");
		
		}
		strcat(parseBuf," ");
	}
	
	if ( ( expr = expr4parse ( m_pData_file[0], parseBuf)) ==0 ) {
		expr4free(expr); 
		return -1;
	}
	int trueorfalse  = expr4true ( expr ) ;
	
	expr4free ( expr ) ; 
	return trueorfalse  ;	
}


int CSelect :: Eval2 ( int cond_index )
{
	condTag  * condtag = ( condTag * ) & m_pTotbuf ->condptr.condtag [ cond_index ];
	
	condTag tmp_condtag;
	tmp_condtag.relationCnt = 2;
	tmp_condtag.relationtag[0].CondOrStrsw = 0;
	tmp_condtag.relationtag[1].CondOrStrsw = 1;

	tmp_condtag.relationtag[0].tag.TableIndex = condtag->intag.TableIndex;
	tmp_condtag.relationtag[0].tag.ColIndex   = condtag->intag.ColIndex;
	
	int retvalue ;
	int result = 0;
	
	for ( int j = 0; j < condtag->intag.inCnt ; j++ ) {
		strcpy ( tmp_condtag.relationtag[1].condStr, "=" ) ;
		strcat ( tmp_condtag.relationtag[1].condStr,condtag->intag.inStr[j] ) ;
		
		if ( ( retvalue = Eval1 ( & tmp_condtag ) ) < 0 ) return -1 ;
		if( retvalue > 0 ) result = 1 ;
		else { if ( result ) result = 1 ; else result = 0 ; }
	}
	
	if ( condtag->intag.Notsw == 1 ) {
		if ( 1 == result ) return 0 ;
		else return 1;
	}
	
	else {
		
		if ( 0 == result ) return 0;
		else return 1;
	}
}

int CSelect :: Eval3 ( int cond_index )
{
	condTag  * condtag = ( condTag * ) & m_pTotbuf ->condptr.condtag [ cond_index ];
	
	condTag tmp_condtag;
	
	tmp_condtag.relationCnt = 2 ;
	tmp_condtag.relationtag [0].CondOrStrsw = 0;
	tmp_condtag.relationtag [1].CondOrStrsw = 1;

	tmp_condtag.relationtag[0].tag.TableIndex = condtag->betweentag.TableIndex ;
	tmp_condtag.relationtag[0].tag.ColIndex   = condtag->betweentag.ColIndex;
	int retvalue, result = 1;
	
	for(int j = 0 ; j < 2 ; j ++ ) {
		
		if ( j == 0 ) strcpy ( tmp_condtag.relationtag[1].condStr, ">=" ) ;
		else strcpy (tmp_condtag.relationtag[1].condStr, "<=" ) ;
		
		if ( j == 0 ) strcat ( tmp_condtag.relationtag[1].condStr,condtag->betweentag.BETWEENStr1 );
		else strcat ( tmp_condtag.relationtag[1].condStr, condtag->betweentag.BETWEENStr2 );
		
		if ( ( retvalue = Eval1 ( & tmp_condtag ) ) < 0 ) return -1;
		if ( retvalue > 0 ) { 
			if ( result ) result = 1 ; 
			else result = 0; 
		}
		else { result = 0; }
	}
	
	if ( condtag->betweentag.Notsw == 1 ) {
		
		if ( 1 == result ) return 0;
		else return 1;
	}
	
	else {
		if ( 0 == result ) return 0;
		else return 1;
	}
}

int CSelect :: Eval4 ( int cond_index )
{
    condTag  * condtag = ( condTag * ) & m_pTotbuf ->condptr.condtag [ cond_index ];
	
    char str1[100],str2[100];
	
	d4skip ( m_pData_file [ condtag->matchtag.TableIndex ], 0L ) ;
	
	if ( f4type ( m_pField_ref [ condtag->matchtag.ColIndex ] ) == 'C' ) {
		strcpy ( &str1[0], f4str ( m_pField_ref [ condtag->matchtag.ColIndex ] ) ) ;
	}
	else{
		itoa ( f4int ( m_pField_ref [condtag->matchtag.ColIndex] ), &str1[0], 10 ) ;
	}
	
	strcpy ( &str2[0], condtag->matchtag.MATCHStr );
	
	return myStrcmp ( str1, str2 ) ;
}
    
int CSelect :: myStrcmp ( char *str1, char *str2 )
{
	int ptr1 = 0, ptr2 = 0;
	int strlen1 = strlen ( str1 ),  strlen2 = strlen ( str2 ) ;
	if ( strlen1 == 0 ||  strlen2 == 0 ) return 0;
	
	while ( 1 ) {
		
		if ( ptr1 == strlen1 && ptr2 == strlen2 ) { return 1; }
		if ( ( ptr1 == strlen2 && ptr2 != strlen2 ) || ( ptr1 != strlen1 && ptr2 == strlen2 ) ) { return 0 ; }
		if ( str2[ ptr2 ] == '*' ) {
			
			while ( str2 [ ++ptr2 ] == '*' );
			if ( str2 [ptr2] == 0 ) { return 1; }
			if ( str2 [ptr2] =='?') { ptr1++; ptr2++;}
			while ( 1 ) {
				if ( str1 [ptr1] == str2[ptr2] && myStrcmp ( &str1[ptr1], &str2[ptr2] ) ) return 1;
				if ( str1 [ptr1] == 0 ) return 0;
				ptr1++;
			}
		}
		else if ( str2[ptr2] == '?' ) { ; }
		else if ( str1[ptr1] != str2 [ptr2] ) return 0;
		ptr1++;ptr2++;
	}
	
	return 0;
}    
    
    
    
    
    
    
    
    
    
    