#include <windows.h>        
#include <commdlg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <math.h>
#include <sys\types.h>
#include <sys\stat.h>

#include "dxfio.h"


#define LINE   1
#define PLINE  2
#define CIRCLE 3
#define TEXT   4
#define ARC    5
#define END   999

HANDLE     hInst;
char       szFile[256];
HGLOBAL    hg_Dxf;
HFILE      h_Dxfhandle;
FILE       *fp;


double 	      ratio;
double        zratio = 0;
double        x_scale;
double        y_scale;
BOOL          b_isopened = FALSE;
long          l_Drawstart;
int           YSCREEN,XSCREEN;
int           LetterSize;
double        min_x=0,min_y=0,max_x=0,max_y=0;
int           lcount;  
BOOL          bTrack=FALSE         ;
int           OrgX=0,OrgY=0,PrevX=0,PrevY=0,X=0,Y=0,xx1,xx2,yy1,yy2;
static int    current;
static struct tag_layer layer[100];
HBRUSH        h_myBrush[16];
HMENU         hMenu;

int PASCAL WinMain(HANDLE hInstance, HANDLE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{                
	MSG msg;

	if (!hPrevInstance)
	if (!InitApplication(hInstance))
		return (FALSE);
	
	if (!InitInstance(hInstance, nCmdShow))
		return (FALSE);
	
	while (GetMessage(&msg,	NULL,NULL,NULL)) 
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return (msg.wParam);
}



BOOL InitApplication(HANDLE hInstance)
{
    WNDCLASS  wndclass;

    wndclass.style =         CS_HREDRAW | CS_VREDRAW;
    wndclass.lpfnWndProc =   MainWndProc;
    wndclass.cbClsExtra =    0;
    wndclass.cbWndExtra =    0;
    wndclass.hInstance =     hInstance;
    wndclass.hIcon =         LoadIcon(NULL, IDI_APPLICATION);
    wndclass.hCursor =       LoadCursor(NULL, IDC_ARROW);
    wndclass.hbrBackground = GetStockObject(WHITE_BRUSH);
	wndclass.lpszMenuName =  "DXFIO_Menu";
	wndclass.lpszClassName = "DXFIO_WClass";

    return (RegisterClass(&wndclass));
}



BOOL InitInstance(HANDLE hInstance, int nCmdShow)
{
    HWND            hWnd;

    hInst = hInstance;
    hWnd = CreateWindow(
		"DXFIO_WClass",
		"DXFIO_sample",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
		640,
		480,
        NULL,
        NULL,
        hInstance,
        NULL
    );
    if (!hWnd)
        return (FALSE);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    return (TRUE);
}


long FAR PASCAL MainWndProc(HWND hWnd,unsigned message,WORD wParam,LONG lParam )
{
	FARPROC 	lpProcAbout;
	FARPROC 	lpProcLayer;
	HDC 		hDC ;
    PAINTSTRUCT ps ;
	RECT	    rt ;

    switch (message) 
    {
	    
		case WM_PAINT:
			PrevX = OrgX;
			PrevY = OrgY;
             
			BeginPaint (hWnd, &ps) ;
			EndPaint (hWnd, &ps) ;

			if( b_isopened )
			{
				_lseek( h_Dxfhandle, l_Drawstart, SEEK_SET );
				draw_entities( hWnd );
			}
			
		return (0);

		case WM_MOUSEMOVE:
		{
			RECT rect; 
			int NX,NY;
								
			if( bTrack)
			{  
				NX=LOWORD(lParam);
				NY=HIWORD(lParam);
				GetClientRect(hWnd,&rect);
				if(NX<rect.left)
					NX=rect.left;
				else if( NX>=rect.right)
					NX=rect.right-1;
				if( NY<rect.top)
					NY=rect.top;
				else if( NY>=rect.bottom)
					NY=rect.bottom-1;
				if((NX!=PrevX)||(NY!=PrevY))
				{
					hDC=GetDC(hWnd);
						SetROP2(hDC,R2_NOT);
						MoveTo(hDC,OrgX,OrgY);
						LineTo(hDC,OrgX,PrevY);
						LineTo(hDC,PrevX,PrevY);
						LineTo(hDC,PrevX,OrgY);
						LineTo(hDC,OrgX,OrgY);
						PrevX=NX; PrevY=NY;
						MoveTo(hDC,OrgX,OrgY);
						LineTo(hDC,OrgX,PrevY);
						LineTo(hDC,PrevX,PrevY);
						LineTo(hDC,PrevX,OrgY);
						LineTo(hDC,OrgX,OrgY);
						xx1=OrgX;xx2=PrevX;
						yy1=OrgY;yy2=PrevY;
					ReleaseDC(hWnd,hDC);
				}
			}
		}
		break;
				
				
		case WM_LBUTTONUP:
			bTrack=FALSE;
			ReleaseCapture( );
			X=LOWORD(lParam);
			Y=HIWORD(lParam);
			if (xx1!=xx2)
			{
				zratio=XSCREEN/(xx2-xx1);
				if ( yy2 != yy1 )
					if( (YSCREEN/(yy2-yy1))<zratio ) 
						zratio=YSCREEN/(yy2-yy1);
			} 
			else 
			{
				zratio=1;
				xx1=0;
				yy1=0;
			}
		break;
				
		case WM_LBUTTONDOWN :
			SetCapture( hWnd );

			if( OrgX!=PrevX||OrgY!=PrevY)
			{
				hDC=GetDC(hWnd);
					SetROP2(hDC,R2_NOT);
					MoveTo(hDC,OrgX,OrgY);
					LineTo(hDC,OrgX,PrevY);
					LineTo(hDC,PrevX,PrevY);
					LineTo(hDC,PrevX,OrgY);
					LineTo(hDC,OrgX,OrgY);
				ReleaseDC(hWnd,hDC);
			}
			bTrack=TRUE;
			PrevX=LOWORD(lParam);
			PrevY=HIWORD(lParam);
			OrgX=LOWORD(lParam);
			OrgY=HIWORD(lParam);
		break;
		    
		case WM_COMMAND:
         {
			switch (wParam )
			{
				case ID_FILE_OPEN :             
					b_isopened = FALSE;                
					zratio = 1;
					xx1 = 0;
					yy1 = 0;                         
					InvalidateRect( hWnd, NULL,TRUE);					
					get_Openfilename(hWnd);
					get_Dxfvalue(hWnd);
				break;
				
				case ID_VIEW_NORMAL:

					zratio = 1;      
					xx1 = 0;
					yy1 = 0;                         
					
				InvalidateRect( hWnd, NULL,TRUE);
//				_lseek( h_Dxfhandle, l_Drawstart, SEEK_SET );
//				draw_entities( hWnd );
                break;
                
				case ID_VIEW_ZOOMIN: 
					InvalidateRect( hWnd, NULL,TRUE);
//				_lseek( h_Dxfhandle, l_Drawstart, SEEK_SET );
//				draw_entities( hWnd );

				break;

				case ID_VIEW_ZOOMOUT:
					zratio = zratio * 0.7;
					xx1 = 0;
					yy1 = 0;
					InvalidateRect( hWnd, NULL,TRUE);
//				_lseek( h_Dxfhandle, l_Drawstart, SEEK_SET );
//				draw_entities( hWnd );
				break;



				case IDM_ABOUT : 
					lpProcAbout = MakeProcInstance(About, hInst);
					DialogBox(hInst,"AboutBox",hWnd,lpProcAbout);
					FreeProcInstance(lpProcAbout);
				break;
				
				  
				case ID_LAYER_LAYERCONTROL:
					lpProcLayer = MakeProcInstance( Layer,hInst);
					DialogBox(hInst,"UNTITLED3",hWnd, lpProcLayer);
					FreeProcInstance( lpProcLayer ) ;
					GetClientRect ( hWnd, &rt) ;
					InvalidateRect( hWnd, &rt,TRUE);
				break;
				                 
				case ID_FILE_EXIT:
					if( b_isopened )
					{
						fclose( fp );
						close ( h_Dxfhandle );
					}	
					PostQuitMessage(0);

				break;

				default : return (DefWindowProc(hWnd, message, wParam, lParam));
			    break;        
			}
		break;
        }
		case WM_DESTROY:
			if( b_isopened )
			{
				fclose( fp );
				close ( h_Dxfhandle );
			}	
			PostQuitMessage(0);
		break;
		    
		default:
		return (DefWindowProc(hWnd, message, wParam, lParam));
    }
    return (NULL);
    
}



BOOL FAR PASCAL About(HWND hDlg,unsigned message,WORD wParam,LONG lParam)
{
	switch (message) 
	{
		case WM_INITDIALOG:
			return (TRUE);
		
		case WM_COMMAND:
			if (wParam == IDOK	|| wParam == IDCANCEL) 
			{
				EndDialog(hDlg, TRUE);
				return (TRUE);
			}
		break;
	}
	return (FALSE);
}

BOOL FAR PASCAL Layer(HWND hDlg, unsigned message, WORD wParam, LONG lParam)
{             
	PAINTSTRUCT ps;
	int a,i,k;   
	HDC hDC;
	char tmp[32];
	  
	switch (message) 
	{
		case WM_INITDIALOG:
		{
			for( i = 0; i< lcount; i++ ){
				strncpy( tmp, " ",sizeof(tmp) );
				k = strlen( layer[i].name );
				strncat( tmp, layer[i].name, k-2 );
				SendMessage( GetDlgItem( hDlg, IDC_LIST1 )                    
				, LB_INSERTSTRING, i, (LONG)(LPSTR)(tmp) );
			}                 
			current = (int)SendDlgItemMessage( hDlg,IDC_LIST1,LB_GETCURSEL, 0, 0l );
			return (TRUE);
		}
		  
		case WM_PAINT:
		{ 
			b_CreateBrush();
			BeginPaint( hDlg, &ps );
			for( a = 0; a<8; a++)
			{           
				SelectObject( ps.hdc, h_myBrush[a] );  
				Rectangle( ps.hdc, 230,43 + a*24,260,53 + a * 24 );
				SelectObject( ps.hdc, h_myBrush[a+8] );  
				Rectangle( ps.hdc, 313,43 + a*24,343,53 + a * 24 );
			}	                 
			EndPaint( hDlg, &ps );
			b_DestroyBrush();
		break;
		}
		        
		case WM_COMMAND:
			switch ( wParam )
			{
				case IDOK : EndDialog(hDlg, TRUE);
					return ( TRUE );
				case IDCANCEL : EndDialog(hDlg, TRUE);
					return ( TRUE );
							              
				case IDC_LIST1 :
					if( HIWORD( lParam ) == LBN_SELCHANGE)
					{ 
						b_CreateBrush();
						hDC = GetDC( hDlg );
							current = (int)SendDlgItemMessage( hDlg,IDC_LIST1,LB_GETCURSEL, 0, 0l );
							SelectObject( hDC, h_myBrush[layer[current].color - 1] );
							Rectangle( hDC,100,255,160,280 );
												
							CheckRadioButton( hDlg, IDC_RADIO1, IDC_RADIO16, IDC_RADIO1 + layer[current].color -1 );                              
							CheckRadioButton( hDlg, IDC_RADIO17, IDC_RADIO18, IDC_RADIO17 + (int)(layer[current].onoff ));   
							CheckRadioButton( hDlg, IDC_RADIO19, IDC_RADIO22,IDC_RADIO19 + layer[current].width );                              
							CheckRadioButton( hDlg, IDC_RADIO23, IDC_RADIO26,IDC_RADIO23 + layer[current].line_type);                              
						ReleaseDC( hDlg, hDC );
						b_DestroyBrush();                    
					}
				break;
							
													
				case IDC_RADIO17 :
					layer[current].onoff = 0;
					CheckRadioButton( hDlg, IDC_RADIO1, IDC_RADIO16, IDC_RADIO1 + layer[current].color );                              
					CheckRadioButton( hDlg, IDC_RADIO19, IDC_RADIO22,IDC_RADIO19 + layer[current].width );                              
					CheckRadioButton( hDlg, IDC_RADIO23, IDC_RADIO26,IDC_RADIO23 + layer[current].line_type);                              
				break;
							              
				case IDC_RADIO18 :
					layer[current].onoff = 1;
					CheckRadioButton( hDlg, IDC_RADIO1, IDC_RADIO16, IDC_RADIO1 + layer[current].color );                              
					CheckRadioButton( hDlg, IDC_RADIO19, IDC_RADIO22,IDC_RADIO19 + layer[current].width );                              
					CheckRadioButton( hDlg, IDC_RADIO23, IDC_RADIO26,IDC_RADIO23 + layer[current].line_type);                              
				break;      
							               
				case IDC_RADIO1:  case IDC_RADIO2:
				case IDC_RADIO3:  case IDC_RADIO4:
				case IDC_RADIO5:  case IDC_RADIO6:
				case IDC_RADIO7:  case IDC_RADIO8:
				case IDC_RADIO9:  case IDC_RADIO10:
				case IDC_RADIO11: case IDC_RADIO12:
				case IDC_RADIO13: case IDC_RADIO14:
				case IDC_RADIO15: case IDC_RADIO16:
					layer[current].color = wParam - IDC_RADIO1 +1;
					CheckRadioButton( hDlg, IDC_RADIO17, IDC_RADIO18, IDC_RADIO17 + layer[current].onoff);   
					CheckRadioButton( hDlg, IDC_RADIO19, IDC_RADIO22,IDC_RADIO19 + layer[current].width );                              
					CheckRadioButton( hDlg, IDC_RADIO23, IDC_RADIO26,IDC_RADIO23 + layer[current].line_type);                              
				break;
							
				case IDC_RADIO19 :  case IDC_RADIO20 :
				case IDC_RADIO21 :  case IDC_RADIO22 :
					layer[current].width = wParam - IDC_RADIO19;                 
					CheckRadioButton( hDlg, IDC_RADIO1, IDC_RADIO16, IDC_RADIO1 + layer[current].color );                              
					CheckRadioButton( hDlg, IDC_RADIO17, IDC_RADIO18, IDC_RADIO17 + layer[current].onoff);   
					CheckRadioButton( hDlg, IDC_RADIO23, IDC_RADIO26,IDC_RADIO23 + layer[current].line_type);                              
				break;
							
				case IDC_RADIO23 :  case IDC_RADIO24 :
				case IDC_RADIO25 :  case IDC_RADIO26 :
					layer[current].line_type = wParam - IDC_RADIO23;             
					CheckRadioButton( hDlg, IDC_RADIO1, IDC_RADIO16, IDC_RADIO1 + layer[current].color );                              
					CheckRadioButton( hDlg, IDC_RADIO17, IDC_RADIO18, IDC_RADIO17 + layer[current].onoff);   
					CheckRadioButton( hDlg, IDC_RADIO19, IDC_RADIO22,IDC_RADIO19 + layer[current].width );                              
				break;
					
		    }
	   
	}
	return (FALSE);
}

BOOL get_Openfilename(HWND hWnd)
{
	OPENFILENAME         ofn;
	UINT                 i;
	char                 chReplace;
	char                 szFilter[256];
	    
	p_set((PSTR)&ofn,sizeof(OPENFILENAME));
	lstrcpy(szFilter,"Dxf Files (*.dxf)|*.dxf|All Files (*.*)|*.*|");
	chReplace            = '|';

	for (i = 0; szFilter[i] != 0; i++)
	{
		if (szFilter[i] == chReplace)
		szFilter[i]  = 0;
	}
	szFile[0]            = 0;
	    
	ofn.lStructSize      = sizeof(OPENFILENAME);
	ofn.hwndOwner        = hWnd;
	ofn.hInstance        = hInst;
	ofn.lpstrFilter      = (LPSTR)szFilter;
	ofn.lpstrCustomFilter= NULL;
	ofn.nMaxCustFilter   = 0;
	ofn.nFilterIndex     = 0;
	ofn.lpstrFile        = (LPSTR)szFile;
	ofn.nMaxFile         = sizeof(szFile);
	ofn.lpstrFileTitle   = NULL;
	ofn.nMaxFileTitle    = 0;
	ofn.lpstrInitialDir  = NULL;
	ofn.lpstrTitle       = NULL;
	ofn.Flags            = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | 	OFN_HIDEREADONLY;
	ofn.nFileOffset      = 0;
	ofn.nFileExtension   = 0;
	ofn.lpstrDefExt      = NULL;
	ofn.lCustData        = 0;
	ofn.lpfnHook         = NULL;
	ofn.lpTemplateName   = NULL;
	    
	if (!GetOpenFileName(&ofn))
		return FALSE;
	    
	return TRUE;
}



 




BOOL get_Dxfvalue(HWND hWnd )
{            
	OFSTRUCT OfStruct;
	struct _stat st_Filestatus;	
	char buf[15];
	
	if( b_isopened ){
		fclose( fp );
		close ( h_Dxfhandle );
	}	
	
	h_Dxfhandle = OpenFile (szFile, (LPOFSTRUCT)&OfStruct,OF_READ);

	if (!h_Dxfhandle) return (FALSE);

	fp = fdopen( h_Dxfhandle, "rt");
	hMenu = GetSubMenu(GetMenu( hWnd ),1);                
	EnableMenuItem(hMenu,0, MF_BYPOSITION | MF_ENABLED );        
	EnableMenuItem(hMenu,1, MF_BYPOSITION | MF_ENABLED );    
	EnableMenuItem(hMenu,2, MF_BYPOSITION | MF_ENABLED );    	
		
	hMenu = GetSubMenu(GetMenu( hWnd ),2);                
	EnableMenuItem(hMenu,0, MF_BYPOSITION | MF_ENABLED );        
	
	_fstat(h_Dxfhandle, &st_Filestatus);
		    
	if( entry_search("$EXTMIN\r\n") ) 
	{
		entry_search(" 10\r\n"); 
		fgets(buf,15,fp); 
		min_x=atof(buf);
		entry_search(" 20\r\n"); 
		fgets(buf,15,fp); 
		min_y=atof(buf);
	}
	if( entry_search("$EXTMAX\r\n") ) 
	{
		entry_search(" 10\r\n"); 
		fgets(buf,15,fp); 
		max_x=atof(buf);
		entry_search(" 20\r\n"); 
		fgets(buf,15,fp); 
		max_y=atof(buf);
	}
	
	x_scale=max_x - min_x;
	y_scale=max_y - min_y;
	
	LetterSize = 15 ;
	XSCREEN=600;
	YSCREEN = (int)((XSCREEN * y_scale)/x_scale );
		
	if( YSCREEN > 400	) 
	{
		YSCREEN = 400; 
		XSCREEN = (int)(( YSCREEN * x_scale ) / y_scale );
	}
		
	ratio= XSCREEN / x_scale;
	     	     
	if ( entry_search( "LAYER\r\n") )
		if( !extract_layer() ) return (FALSE );
	
	l_Drawstart = _tell( h_Dxfhandle );
	draw_entities( hWnd );
	b_isopened = TRUE;
}         	     


void draw_entities( HWND hWnd )
{   
	static int entity;
	            
	if( entry_search("ENTITIES\r\n"))
	{
		do
		{
			entity=find_entity();
			if ( entity==END ) break;
			switch ( entity )
			{
				case LINE  : 
					draw_line(hWnd);
				break;
								
				case PLINE : 
					draw_polyline(hWnd);
				break;
								
				case CIRCLE : 
					draw_circle(hWnd);
				break ;
				case ARC  : 
					draw_arc(hWnd) ;
				break ;
				/*
				case TEXT : 
					draw_text(hWnd) ;
				break ;
				*/				          
				default    : break;
								
			} 
					
		}while(1);
	}
	
}


BOOL extract_layer( void )
{                           
  char *temp, buf[32], char_color[32];
  
	lcount=0;
	do{
		temp=fgets(buf,15,fp); 
		if( (strcmp(buf,"ENDTAB\r\n"))==0 || temp==NULL) break;
		else if( (strcmp(buf,"LAYER\r\n"))==0)
		{
			line_skip(1);                   
			fgets(layer[lcount].name,15,fp);
			entry_search(" 62\r\n");
			fgets( char_color, 15 , fp) ;
			layer[lcount].color= atoi( char_color) ;
			lcount++;
		}
	}while(1);
  return (TRUE);		
 }


void line_skip( int i)
{ int j; 
  char buf[15];
  
  for(j=0;j<i;j++) fgets(buf,15,fp);
  return;
}


int find_entity( void )
{ 
 char *temp;        
 char buf[15];
 
  do{     temp=fgets(buf,15,fp);
          if( (strcmp(buf , "LINE\r\n"    ))== 0) return ( LINE )   ;
     else if( (strcmp(buf , "POLYLINE\r\n"))== 0) return ( PLINE )  ;
     else if( (strcmp(buf , "CIRCLE\r\n"  ))== 0) return ( CIRCLE ) ;
     else if( (strcmp(buf , "TEXT\r\n"    ))== 0) return ( TEXT )   ;
     else if( (strcmp(buf , "ARC\r\n"     ))== 0) return ( ARC )    ;

    }while( temp!=NULL);
   return(END);
}


void draw_line( HWND hWnd)
{
	UINT x1,x2,y1,y2;
	int i;
	HDC hDC;       
	char buf[15];
    HPEN hPen, hPenold;
    	                    
	hDC=GetDC(hWnd);

	line_skip(1);
	fgets(buf,15,fp);
  for(i=0;i<lcount;i++){
		if( (strcmp(buf,layer[i].name))== 0 )
			if ( layer[i].onoff == 0 )
				{ 
                 hPen= set_style ( i );
                 hPenold = SelectObject( hDC, hPen );
                 break;
                }
			else {
			       ReleaseDC( hWnd, hDC );
			       return ;
			     }  
			
	}
	
	entry_search(" 10\r\n");
	fgets(buf,15,fp);
	x1= (UINT) (( ( atof(buf) - min_x ) * ratio-xx1)*zratio ); 
	entry_search(" 20\r\n");
	fgets(buf,15,fp);
	y1= (UINT)((YSCREEN - (atof(buf)-min_y) * ratio-yy1)*zratio );
	
	entry_search(" 11\r\n");
	fgets(buf,15,fp);
	x2=(UINT)(( (atof(buf)-min_x) * ratio-xx1)*zratio);   
	entry_search(" 21\r\n");
	fgets(buf,15,fp);
	y2= (UINT)((YSCREEN -  (atof(buf)-min_y) * ratio-yy1)*zratio);
	
	MoveTo(hDC,x1,y1);
	LineTo(hDC,x2,y2);
	
 
    SelectObject(hDC , hPenold) ;
    DeleteObject(hPen);
	
	ReleaseDC(hWnd,hDC);
}




void draw_polyline(HWND hWnd)
{
  unsigned int x1,x2,y1,y2 , save_x , save_y ;
  int i;
  HDC hDC;
  BOOL close_flag = FALSE ;
  char *temp;                        
  char buf[15];                  
  HPEN hPen, hPenold;
  
  hDC=GetDC(hWnd);
            
  line_skip(1);
  fgets(buf,15,fp);

  for(i=0;i<lcount;i++){
		if( (strcmp(buf,layer[i].name))== 0 )
			if ( layer[i].onoff == 0 )
				{ 
                 hPen= set_style ( i );
                 hPenold = SelectObject( hDC, hPen );
                 break;
                }
			else {
			       ReleaseDC( hWnd, hDC );
			       return ;
			     } 
			
	}

  do {
        temp = fgets ( buf , 15 , fp ) ;
        if (( strcmp( buf , " 70\r\n")) == 0 ) close_flag = TRUE ;
        if (( strcmp( buf , "VERTEX\r\n")) == 0 ) break ;
   }while( temp != NULL ) ;

  entry_search(" 10\r\n");
  fgets(buf,15,fp );
  x1= (UINT)(((atof(buf)-min_x) * ratio-xx1)*zratio); 
  entry_search(" 20\r\n");
  fgets(buf,15,fp );

  y1= (UINT)( (YSCREEN - (atof(buf)-min_y) * ratio-yy1)*zratio);
  MoveTo(hDC,x1,y1);

  if ( close_flag ) { save_x = x1 ; save_y = y1 ; }

  do{
     fgets(buf,15,fp );
     if( (strcmp(buf,"SEQEND\r\n"))==0) break;

     if( (strcmp(buf,"VERTEX\r\n"))==0){

      entry_search(" 10\r\n");
      fgets(buf,15,fp );

      x2= (UINT)( ( (atof(buf)-min_x) * ratio-xx1)*zratio);
      entry_search(" 20\r\n");
      fgets(buf,15,fp );

      y2=(UINT)( ( YSCREEN - (atof(buf)-min_y) * ratio-yy1)*zratio);


      LineTo(hDC,x2,y2);
      MoveTo(hDC,x2,y2);


    }
  }while(1);

  if ( close_flag ) LineTo( hDC , save_x , save_y) ;

  SelectObject(hDC , hPenold) ;
  DeleteObject(hPen);

  ReleaseDC(hWnd,hDC);
}


void draw_circle(HWND hWnd)
{
  unsigned int x1,y1;
  int i , Radian ;
  HDC hDC;           
  char buf[15];
  HPEN hPen, hPenold;
  
  hDC=GetDC(hWnd);

  line_skip(1);
  fgets(buf,15,fp);
  for(i=0;i<lcount;i++){
		if( (strcmp(buf,layer[i].name))== 0 )
			if ( layer[i].onoff == 0 )
				{ 
                 hPen= set_style ( i );
                 hPenold = SelectObject( hDC, hPen );
                 break;
                }
			else {
			       ReleaseDC( hWnd, hDC );
			       return ;
			     } 
			
	}


      entry_search(" 10\r\n");
      fgets(buf,15,fp);
      x1= (UINT)( ((atof(buf)-min_x)*ratio -xx1) * zratio );
      entry_search(" 20\r\n");
      fgets(buf,15,fp);
      y1= (UINT)( (YSCREEN - (atof(buf)-min_y) * ratio-yy1)*zratio);

      entry_search(" 40\r\n");
      fgets(buf,15,fp);
      Radian =  (int)((atof(buf)) * ratio  * zratio );

      Arc( hDC , x1-Radian , y1-Radian , x1+Radian , y1+Radian ,
                     x1 , y1-Radian , x1 , y1+Radian) ;
      Arc( hDC , x1-Radian , y1-Radian , x1+Radian , y1+Radian ,
                     x1 , y1+Radian , x1 , y1-Radian) ;

      SelectObject(hDC , hPenold) ;
      DeleteObject(hPen);

      ReleaseDC(hWnd,hDC);
}


void draw_text( HWND hWnd)
{
  UINT x1,y1;
  int i , LayerIntName , Pos ;
  HDC hDC;
  char buf[15];
  HPEN hPen, hPenold;
  PLOGFONT plf ;    
  HFONT   hfont;  
  BYTE szText[300];   
  
  hDC=GetDC(hWnd);

  line_skip(1);
  fgets(buf,15,fp);
  for(i=0;i<lcount;i++){
		if( (strcmp(buf,layer[i].name))== 0 )
			if ( layer[i].onoff == 0 )
				{ 
                 hPen= set_style ( i );
                 hPenold = SelectObject( hDC, hPen );
                 break;
                }
			else {
			       ReleaseDC( hWnd, hDC );
			       return ;
			     } 
			
	}

      entry_search(" 10\r\n");
      fgets(buf,15,fp);
      x1= (UINT)( ((atof(buf)-min_x)*ratio -xx1) * zratio );
      entry_search(" 20\r\n");
      fgets(buf,15,fp);
      y1= (UINT)( (YSCREEN - (atof(buf)-min_y) * ratio-yy1)*zratio);

      entry_search("  1\r\n");
      fgets(buf,15,fp);


      LayerIntName = atoi( buf ) ;
      hDC=GetDC(hWnd);
      SetBkColor ( hDC , RGB ( 128 , 128 , 128 ) ) ;
 	  plf = (PLOGFONT) LocalAlloc(LPTR , sizeof(LOGFONT)) ;
				
	  plf->lfHeight = -MulDiv( LetterSize , GetDeviceCaps( hDC , LOGPIXELSY) , 72 ) ;
	  strcpy( plf->lfFaceName , buf ) ;
	  hfont = CreateFontIndirect(plf) ;
	  SelectObject( hDC , hfont ) ;

                   Pos = plf->lfHeight ;

                    TextOut ( hDC , x1   , y1 + Pos , szText ,
                      sprintf( szText , "%d" , LayerIntName )) ;

                    DeleteObject( hfont ) ;

				      SelectObject(hDC , hPenold) ;
				      DeleteObject(hPen);

                   ReleaseDC(hWnd,hDC);

}



void draw_arc( HWND hWnd)
{ 
  unsigned int x1 , y1;
  double   st_angle , end_angle  ;
  int X1_point , Y1_point ;
  int X2_point , Y2_point ;
  int i , Radian ;
  HDC hDC;
  char buf[15];      
  HPEN hPen, hPenold;  
  
  hDC=GetDC(hWnd);

  line_skip(1);
  fgets(buf,15,fp);
  for(i=0;i<lcount;i++){
		if( (strcmp(buf,layer[i].name))== 0 )
			if ( layer[i].onoff == 0 )
				{ 
                 hPen= set_style ( i );
                 hPenold = SelectObject( hDC, hPen );
                 break;
                }
			else {
			       ReleaseDC( hWnd, hDC );
			       return ;
			     } 
			
	}

   entry_search(" 10\r\n");
      fgets(buf,15,fp);
      x1= (UINT)(((atof(buf)-min_x) * ratio-xx1)*zratio); 
      entry_search(" 20\r\n");
      fgets(buf,15,fp);
      y1= (UINT)( (YSCREEN - (atof(buf)-min_y) * ratio-yy1)*zratio);

      entry_search(" 40\r\n");
      fgets(buf,15,fp);
      Radian = (int)( atof(buf) * ratio * zratio);


      entry_search(" 50\r\n");
      fgets(buf,15,fp);
      st_angle  = atof( buf ) ;


      entry_search(" 51\r\n");
      fgets(buf,15,fp);
      end_angle = atof( buf ) ;



      X1_point  = (int)(x1 + Radian * cos ( st_angle * ( atan(1) * 4 / 180 ) )  ) ;
      Y1_point  = (int)(y1 - Radian * sin ( st_angle * ( atan(1) * 4 / 180 ) )  );

      X2_point  = (int)(x1 + Radian * cos ( end_angle * ( atan(1) * 4 / 180 ) ) ) ;
      Y2_point  = (int)(y1 - Radian * sin ( end_angle * ( atan(1) * 4 / 180 ) ) ) ;
      


      Arc( hDC , x1-Radian , y1-Radian , x1+Radian , y1+Radian ,
                X1_point , Y1_point , X2_point , Y2_point) ;

      SelectObject(hDC , hPenold) ;
      DeleteObject(hPen);

      ReleaseDC(hWnd,hDC);
}


HPEN set_style( int i )
{
  HPEN hPen;
    
    switch ( layer[i].color ){
        
     case 1  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(255,0,0));
     break;
     case 2  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(255,255,0));
     break;
     case 3  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(0,255,0));
     break;
     case 4  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(0,255,255));
     break;
     case 5  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(0,0,255));
     break;
     case 6  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(128,0,128));
     break;     
     case 7  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(255,0,255));
     break;     
     case 8  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(128,128,128));      
     break;     
     case 9  :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(128,0,0));
     break;     
     case 10 :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(128,128,0));
     break;     
     case 11 :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(0,128,0));
     break;     
     case 12 :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(0,128,128));
     break;     
     case 13 :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(0,0,128));
     break;     
     case 14 :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(128,0,128));
     break;     
     case 15 :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(192,192,192));
     break;     
     case 16 :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(0,0,0));
     break;

     default :hPen = CreatePen( layer[i].line_type, layer[i].width + 1, RGB(0,0,0));   
     break;     

    }

 return( hPen );
}

BOOL b_CreateBrush( void )
{
               h_myBrush[0]  = CreateSolidBrush(RGB(255,  0,  0));               
               h_myBrush[1]  = CreateSolidBrush(RGB(255,255,  0));               
               h_myBrush[2]  = CreateSolidBrush(RGB(  0,255,  0));             
               h_myBrush[3]  = CreateSolidBrush(RGB(  0,255,255));               
               h_myBrush[4]  = CreateSolidBrush(RGB(  0,  0,255));               
               h_myBrush[5]  = CreateSolidBrush(RGB(255,  0,255));               
               h_myBrush[6]  = CreateSolidBrush(RGB(255,255,255));               
               h_myBrush[7]  = CreateSolidBrush(RGB(128,128,128));               
               
               h_myBrush[8]  = CreateSolidBrush(RGB(128,  0,  0));               
               h_myBrush[9]  = CreateSolidBrush(RGB(128,128,  0));               
               h_myBrush[10] = CreateSolidBrush(RGB(  0,128,  0));               
               h_myBrush[11] = CreateSolidBrush(RGB(  0,128,128));               
               h_myBrush[12] = CreateSolidBrush(RGB(  0,  0,128));               
               h_myBrush[13] = CreateSolidBrush(RGB(128,  0,128));               
               h_myBrush[14] = CreateSolidBrush(RGB(192,192,192));               
               h_myBrush[15] = CreateSolidBrush(RGB(  0,  0,  0));               
               
     return (TRUE);

}

BOOL b_DestroyBrush( void )
{   int i;
     
    for ( i=0; i<16; i++) DeleteObject(h_myBrush[i]);

  return (TRUE);	

}