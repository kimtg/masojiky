


class CSplitDoc;

class CSelect 
{

public:
	
	DATA4  far * m_pData_file [10];
	FIELD4     * m_pField_ref [20];
	
	int        * m_rc; 
    
    int          m_length;
    
    int        * m_len;    
    
    MEMINFO    * m_pMeminfo;
    int          m_memory_flag; 
   
    int          m_index;
    
    int          m_result;
   ///////////////////////
   
    union    { char    m_ptr[4];
               char ** m_ptr2 ; };
               
   ////////////////////////    
   
public :    
    
    TOTbuf     * m_pTotbuf ;
    
    CSplitDoc  * m_pDoc  ;

public :

    //char * m_outText ;

public:

    CSelect ( CSplitDoc * pDoc);
    ~CSelect ();
    
    int Run (TOTbuf * pTotbuf );

protected :
    
    int Do ();
    int Init ();
    int Memory ();
    int MemoryFree ();
    int TitleSave ();
    int Save ();

private :
	
	int  Eval1 ( int cond_index);
	int  Eval1 ( condTag * condtag ) ;
	
	int  Eval2 ( int cond_index);
	int  Eval3 ( int cond_index);
    int  Eval4 ( int cond_index);
    
    int  myStrcmp ( char *str1, char *str2 );
};

