
#include "resource.h"


#define IDM_ABOUT 100


#define IDC_ON        408
#define IDC_OFF       409

#define IDC_SOLID     410
#define IDC_DASH      411
#define IDC_DOT       412
#define IDC_DASHDOT   413


 struct tag_layer{
                  char           name[32];
                  int            color;
                  int            line_type;
                  int            width;
                  BOOL           onoff;
                };



int PASCAL WinMain(HANDLE, HANDLE, LPSTR, int);
BOOL InitApplication(HANDLE);
BOOL InitInstance(HANDLE, int);
long FAR PASCAL MainWndProc(HWND, unsigned, WORD, LONG);
BOOL FAR PASCAL About(HWND, unsigned, WORD, LONG);
BOOL FAR PASCAL Layer(HWND, unsigned, WORD, LONG);
BOOL b_CreateBrush( void );
BOOL b_DestroyBrush( void );
BOOL get_Openfilename(HWND);
extern BOOL p_set(PSTR ,int );
BOOL get_Dxfvalue(HWND);
extern int  entry_search( char *);
BOOL extract_layer( void );
void line_skip( int );
void draw_entities( HWND );
int find_entity( void );
HPEN set_style( int);     
void draw_line( HWND );       
void draw_polyline( HWND );
void draw_circle(HWND );
void draw_text( HWND );
void draw_arc( HWND );

