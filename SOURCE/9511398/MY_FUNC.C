#include "my_func.h"

extern FILE *fp;

BOOL p_set(PSTR pString,int size)
    {
    PSTR       pStr;
    int        i;
    
    for (i=0,pStr=pString;i<size;pStr++,i++)
        *pStr  = 0;
    return TRUE;
    }
                    
int entry_search( char what[15] )
{
 char *temp;
 char buf[15] = {'\0'};
 
 do{ temp = fgets( buf, 15, fp);}
 while ( (strcmp( buf, what) ) !=0 && temp != NULL);
 
 if( temp == NULL ) return (0);
 else return (1);
 
}            
                    