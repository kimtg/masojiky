#include "stdafx.h"
#include "display.h"

#define  ANCHOR       1   
#define  INPUT        2
#define  FORM         3
#define  SELECT       4
#define  TEXTAREA     5
#define  TEXTBOX      6
#define  PASSWORD     7
#define  CHECKBOX     8
#define  RADIOBUTTON  9
#define  BODY		  10
#define  SUBMIT		  11
#define  RESET        12 

Now::Now()
{
	index = 0 ;
	length = 0 ;
	image = 0 ;
	flag = 0 ;
	doing = 0 ;
	loca.cx = 0 ;
	loca.cy = 0 ;
	type = 0 ;
	count = 0 ;
}

Now::~Now()
{
}

Now::Now(const Now& now)
{
	index = now.index;
	flag = now.flag;
	length = now.length;
	loca = now.loca;
	image = now.image;
	doing = now.doing;
	type = now.type;
	count = now.count;
}

const Now& Now::operator = (const Now& now)
{
 	index = now.index;
	flag = now.flag ;
	length = now.length;
	loca = now.loca;
	image = now.image;
	doing = now.doing;
	type = now.type;
	count = now.count;

	return *this;
}



Display::Display()
{
	m_font = NULL;
	pOldFont = NULL ;
	Logf.lfHeight           = -15;
	Logf.lfWidth 			= 0;
	Logf.lfEscapement 		= 0;
	Logf.lfOrientation		= 0;
	Logf.lfWeight			= 400;
	Logf.lfItalic			= FALSE;
	Logf.lfUnderline		= FALSE;
	Logf.lfStrikeOut 		= FALSE;
	Logf.lfCharSet			= ANSI_CHARSET;
	Logf.lfOutPrecision 	= OUT_DEFAULT_PRECIS;
	Logf.lfClipPrecision	= CLIP_DEFAULT_PRECIS;
	Logf.lfQuality			= DEFAULT_QUALITY;
	Logf.lfPitchAndFamily 	= DEFAULT_PITCH | FF_ROMAN;

	contiline = TRUE ;
	point.cx = 0 ;
	point.cy = 0 ;
	element = 0 ;
	big = 0 ;
	count = 0 ;
	line = NULL ;
	outflag = FALSE ;
	done = 0 ;
	imagecount = 0 ;
	dis = NULL ;
	TextSize.cx = 0 ;
	TextSize.cy = 0 ;
	imsi.cx = 0 ;
	imsi.cy = 0 ;
	local.cx = 0 ;
	local.cy = 0 ;
	th =  NULL ;
	now = NULL ;

	for ( int i = 0 ; i < 15 ; i++ )
	{
		FLAG[i] = FALSE;
	}
	
}

void Display::SetFont(CElement *dis)
{// dis 는 에리먼트의 포인트 
	if(m_font != NULL)
	{
		delete m_font;
		m_font = NULL;
		m_font = new CFont;

		if ( dis->GetFontItalic() ) Logf.lfItalic = TRUE;
		else  Logf.lfItalic = FALSE ;
		if ( dis->GetFontBold() ) Logf.lfWeight = 700;
		else  Logf.lfWeight = 400;
		if ( dis->GetFontUnder() ) Logf.lfUnderline = TRUE ;
		else  Logf.lfUnderline = FALSE ;
		switch ( dis->GetFontSize()  ) {
			case  1 :
				Logf.lfHeight = -35;
				break ;
			case  2 :
				Logf.lfHeight = -30;
				break ;
			case  3 :
				Logf.lfHeight = -25;
				break ;
			case  4 :
				Logf.lfHeight = -20;
				break ;
			case  5 :
				Logf.lfHeight = -15;
				break ;
			case  6 :
				Logf.lfHeight = -10;
				break ;
			default :
				Logf.lfHeight = -15;
				break;
		}

		strcpy(Logf.lfFaceName,"Arial");
		m_font->CreateFontIndirect(&Logf);
	}
	else
	{
		m_font = new CFont;
		if ( dis->GetFontItalic() ) Logf.lfItalic = TRUE;
		if ( dis->GetFontBold() ) Logf.lfWeight = 700;
		if ( dis->GetFontUnder() ) Logf.lfUnderline = TRUE ;
		switch ( dis->GetFontSize()  ) {
			case  1 :
				Logf.lfHeight = -35;
				break ;
			case  2 :
				Logf.lfHeight = -30;
				break ;
			case  3 :
				Logf.lfHeight = -25;
				break ;
			case  4 :
				Logf.lfHeight = -20;
				break ;
			case  5 :
				Logf.lfHeight = -15;
				break ;
			case  6 :
				Logf.lfHeight = -10;
				break ;
			default :
				Logf.lfHeight = -15;
				break;
		}

		strcpy(Logf.lfFaceName,"Arial");
		m_font->CreateFontIndirect(&Logf);
	}
	
}

Display::~Display()
{
	if(m_font != NULL)
		delete m_font;
}

Type Display::Attripar(CNetmagicDoc *pDoc,CDC *pDC,CElement *dis,Now &now)
{//pDoc는 도큐먼트의 포인터 dis는 엘리먼트 포인터 now 는 지금의 위치 
	Type type;
	type.loca.cx = now.loca.cx;
	type.loca.cy = now.loca.cy;
	type.type = 0 ;

	int Attr = dis->GetAttri();

	POSITION pos;
	Anchor *anc = NULL;
	int i ;
	if ( pDoc->anchorlist != NULL )
	{
		i = pDoc->anchorlist->GetCount();
		if ( i >= 1) 
		{
			pos = pDoc->anchorlist->FindIndex(i - 1	);
			anc =(Anchor *) pDoc->anchorlist->GetAt(pos);
		}
	}

	Control *con = NULL ;
	if ( pDoc->control != NULL )
	{
		i = pDoc->control->GetCount();
		if ( i >= 1) 
		{
			pos = pDoc->control->FindIndex(i - 1);
			con =(Control *) pDoc->control->GetAt(pos);
		}
	}

		switch( Attr )
		{
			case A_ACTION:
				break;
			case A_ALIGN :
				break;
			case A_ALL :
				break;
			case A_ALT :
				break;
			case A_BACKGROUND :
				break;
			case A_BASELINE :
				break;
			case A_BOLD :
				break;
			case A_BOTTOM :
				break;
			case A_BLEEDLEFT :
				break;
			case A_BLEEDRIGHT :
				break;
			case A_CENTER :
				break;
			case A_CHECKED :
				break;
			case A_COLS :
			{
				if( FLAG[TEXTAREA] == TRUE )
				{
					if ( con != NULL )
					{
						con->are->SetCol(atoi(dis->GetPath()));
					}
				}
			}
		  		break;
			case A_COMPACT:
				break;
			case A_CONTENT :
				break;
			case A_ENCTYPE :
				break;
			case A_GET :
				break;
			case A_HORIZ :
				break;
			case A_HREF :
			{
				if ( FLAG[ANCHOR] == TRUE )
				{
					if ( anc != NULL )
						anc->SetHref(dis->GetPath());
					type.type = A_HREF;
				}
			}
				break;
			case A_ID :
				break;
			case A_ISMAP :
				break;
			case A_ITALIC :
				break;
			case A_JUSTIFY :
				break;
			case A_MAXLENGTH:
				break;
			case A_METHOD:
			{
				if ( FLAG[ANCHOR] == TRUE )
				{
					if ( anc != NULL )
						anc->SetMethod(dis->GetPath());
					type.type = A_METHOD;
				}
			}
				break;
			case A_MIDDLE :
				break;
			case A_MULTIPLE :
				break;
			case A_N :
				break;
			case A_NAME :
			{
				if ( FLAG[ANCHOR] == TRUE )
				{
					if ( anc != NULL )
						anc->SetName(dis->GetPath());
					type.type = A_NAME;
				}
			}
				break;
			case A_LEFT :
				break;
			case A_POST :
				break;
			case A_RIGHT :
				break;
			case A_ROWS :
			{
				if( FLAG[TEXTAREA] == TRUE )
				{
					if ( con != NULL )
					{
						con->are->SetRow(atoi(dis->GetPath()));
					}
				}
			}
				break;
			case A_SELECTED :
				break;
			case A_SIZE :
			{
				if ( FLAG[INPUT] == TRUE )
				{
					int  size;
					CSize mar;
					size = atoi(dis->GetPath());
					if ( FLAG[TEXTBOX] == TRUE )
					{
						if ( con != NULL )
						con->text->Setsize(size);
						mar.cx= now.loca.cx + inmargine.cx ;
						mar.cy = now.loca.cy + inmargine.cy ;
						con->text->Setxy(mar);
						con->text->CREATE(pDC);
						FLAG[INPUT] = FALSE;
						FLAG[TEXTBOX] = FALSE;
						type.type = A_SIZE;
						now.type = C_TEXT;
						int i = pDoc->control->GetCount();
						now.count = i - 1;
					}
					else if ( FLAG[CHECKBOX] == TRUE )
					{
						if ( con != NULL )
						con->check->Setsize(size);	
						type.type = A_SIZE;
					}
					else if ( FLAG[PASSWORD] == TRUE )
					{
						if (con != NULL )
						con->pass->Setsize(size);
						mar.cx= now.loca.cx + inmargine.cx ;
						mar.cy = now.loca.cy + inmargine.cy ;
						con->pass->Setxy(mar);
						con->pass->CREATE(pDC);
						FLAG[INPUT] = FALSE;
						FLAG[PASSWORD] = FALSE;
						type.type = A_SIZE;
						now.type = C_PASS;
						int i = pDoc->control->GetCount();
						now.count = i - 1;
					}
					else if ( FLAG[RADIOBUTTON] == TRUE )
					{
						if ( con != NULL )
						con->radio->Setsize(size);
						type.type = A_SIZE;
					}
				}
			}
				break;
			case A_SRC :
				imagecount ++;
				now.image = imagecount;
				now.type = A_SRC;
				type.type = A_SRC;
				break;
			case A_TEXT :
			{
				if ( FLAG[BODY] == TRUE )
				{
					CString text = dis->GetPath();
					int red,blue,green;
					red = atoi(text.Mid(1,2));
					green = atoi(text.Mid(3,2));
					blue = atoi(text.Mid(5,2));
					Rgb = RGB(red,green,blue);
					type.type = A_TEXT;
				}
			}
				break;
			case A_TOP :
				break;
			case A_TYPE:
			{
				if( FLAG[INPUT] == TRUE )
				{
					CString ctype;
					CSize   mar;
					mar.cx = now.loca.cx + inmargine.cx ;
					mar.cy = now.loca.cy + inmargine.cy ;
					ctype = dis->GetPath();
					if ( !ctype.CompareNoCase("reset") )
					{
						if ( FLAG[RESET] == FALSE )
						{
							FLAG[RESET] = TRUE;
							con = new Control;
							con->Init(C_RESET);
							if ( pDoc->control != NULL )
							{
								type.type = A_TYPE;
								con->reset->Setxy(mar);
								con->reset->CREATE(pDC);
								pDoc->control->AddTail(con);
							}
						}
						else
						{
							FLAG[RESET] = TRUE;
							con = new Control;
							con->Init(C_RESET);
							if ( pDoc->control != NULL )
							{
								type.type = A_TYPE;
								con->reset->Setxy(mar);
								con->reset->CREATE(pDC);
								pDoc->control->AddTail(con);
							}
						}
						now.type = C_RESET;
						now.count = pDoc->control->GetCount() - 1;
					}
					else if ( !ctype.CompareNoCase("submit") )
					{
						if ( FLAG[SUBMIT] == FALSE )
						{
							FLAG[SUBMIT] = TRUE;
							con = new Control;
							con->Init(C_SUBMIT);
							if ( pDoc->control != NULL )
							{
								type.type = A_TYPE;
								con->submit->Setxy(mar);
								con->submit->CREATE(pDC);
								pDoc->control->AddTail(con);
							}
						}
						else
						{
							FLAG[SUBMIT] = TRUE;
							con = new Control;
							con->Init(C_SUBMIT);
							if ( pDoc->control != NULL )
							{
								type.type = A_TYPE;
								con->submit->Setxy(mar);
								con->submit->CREATE(pDC);
								pDoc->control->AddTail(con);
							}
						}
						now.type = C_SUBMIT;
						now.count = pDoc->control->GetCount() - 1;
					}
					else if ( !ctype.CompareNoCase("text") )
					{
						FLAG[TEXTBOX] = TRUE ;
						con = new Control;
						con->Init(C_TEXT);
						if ( pDoc->control != NULL )
						{
							type.type = A_TYPE;
							pDoc->control->AddTail(con);
						}
					}
					else if ( !ctype.CompareNoCase("checkbox") )
					{
						FLAG[CHECKBOX] = TRUE;
						con = new Control;
						con->Init(C_CHECK);
						if ( pDoc->control != NULL )
						type.type = A_TYPE;
						pDoc->control->AddTail(con);
					}
					else if ( !ctype.CompareNoCase("radio") )
					{
						FLAG[RADIOBUTTON] = TRUE;
						con = new Control;
						con->Init(C_RADIO);
						if ( pDoc->control != NULL )
						type.type = A_TYPE;
						pDoc->control->AddTail(con);
					}
					else if ( !ctype.CompareNoCase("password") )
					{
						FLAG[PASSWORD] = TRUE;
						con = new Control;
						con->Init(C_PASS);
						if ( pDoc->control != NULL )
						type.type = A_TYPE;
						pDoc->control->AddTail(con);
					}
				}
			}
				break;
			case A_UNDERLINE :
				break;
			case A_VALUE :
			{
				if ( FLAG[INPUT] == TRUE )
				{
					CString str;
					CSize mar;
					str = dis->GetPath();
					if ( FLAG[TEXTBOX] == TRUE )
					{
						if (con != NULL )
						con->text->Setstr(str);
						type.type = A_VALUE;
					}
					else if ( FLAG[CHECKBOX] == TRUE )
					{
						if (con != NULL )
						mar.cx= now.loca.cx + inmargine.cx ;
						mar.cy = now.loca.cy + inmargine.cy ;
						con->check->Setxy(mar);
						con->check->CREATE(pDC);	
						FLAG[CHECKBOX] = FALSE;
						FLAG[INPUT] == FALSE;
						type.type = A_VALUE;
						now.type = C_CHECK;
						int i = pDoc->control->GetCount();
						now.count = i - 1;
					}
					else if ( FLAG[PASSWORD] == TRUE )
					{
						if ( con != NULL )
						con->pass->Setstr(str);
						type.type = A_VALUE ;
					}
					else if ( FLAG[RADIOBUTTON] == TRUE )
					{
						if ( con != NULL )
						mar.cx= now.loca.cx + inmargine.cx ;
						mar.cy = now.loca.cy + inmargine.cy ;
						con->radio->Setxy(mar);
						con->radio->CREATE(pDC);
						FLAG[INPUT] == FALSE;
						FLAG[RADIOBUTTON] = FALSE;
						type.type = A_VALUE ;
						now.type = C_RADIO;
						int i = pDoc->control->GetCount();
						now.count = i - 1;
					}
					else if ( FLAG[SUBMIT] == TRUE )
					{
						if ( con != NULL )
						con->submit->Setstr(str);
						con->submit->CREATE(pDC);
						FLAG[SUBMIT] = FALSE;
						type.type = A_VALUE;
						now.type = C_SUBMIT;
						int i = pDoc->control->GetCount();
						now.count = i - 1 ;
					}
					else if ( FLAG[RESET] == TRUE )
					{
						if ( con != NULL )
						con->reset->Setstr(str);
						con->reset->CREATE(pDC);
						FLAG[RESET] = FALSE;
						type.type = A_VALUE;
						now.type = C_RESET;
						int i = pDoc->control->GetCount();
						now.count = i - 1 ;
					}

				}
			}
				break;
			case A_VERT :
				break;
			case A_WIDTH:
				break;
			default:
				break;

		}
	return type;
}

		
	

Type Display::Elepar(CDC *pDC,CNetmagicDoc *pDoc,CElement * dis,int OnOff,Now &now,int set)
{//pDC는 화면에 포시할 DC이고 pDoc는 다큐먼트의 포인터 dis 는 엘리먼트의 포인터
 //OnOff 는 지금 이엘리먼트가가 시작인지 끝인지 즉 스타트 태그 아니면 엔드 태그 
 //set 은 지금 엘리먼트를 저장하기 위해 부르는지 아니면 단지 폰트셋팅을 위해 부르는지 
int element = dis->GetElement();
Type type;

type.loca.cx = now.loca.cx;
type.loca.cy = now.loca.cy;
type.type = 0 ;

contiline = TRUE;

	POSITION pos;
	Control *con = NULL;
	int i ;

	if ( pDoc->control != NULL )
	{
		i = pDoc->control->GetCount();
		if ( i >= 1) 
		{
			pos = pDoc->control->FindIndex(i - 1);
			con =(Control *) pDoc->control->GetAt(pos);
		}
	}


if (OnOff)
{
	switch(element){
		case E_A:
		{
			if ( set == TRUE )//저장 용 디스플레이용이 아님 
			{
				if (FLAG[ANCHOR] == FALSE )
				{
					pDC->SetTextColor(RGB(0,0,255));
					Anchor *anc = new Anchor;
					pDoc->anchorlist->AddTail(anc);
					Logf.lfWeight = 500;
					FLAG[ANCHOR] = TRUE;
					type.type = E_A;
				}
				else
				{
					POSITION pos;
					Anchor *anc = NULL;
					int i ;
					if ( pDoc->anchorlist != NULL )
					{
						i = pDoc->anchorlist->GetCount();
						if ( i >= 1) 
						pos = pDoc->anchorlist->FindIndex(i - 1	);
						anc =(Anchor *) pDoc->anchorlist->GetAt(pos);
					}
					if (!dis->GetTagflag() )
					{
						if ( dis->GetPathflag() )
						{
							CSize size;
							CRect rect;
							rect.SetRect(0,0,0,0);
							Logf.lfWeight = 500;
							SetFont(dis);
							size = pDC->GetTextExtent(dis->GetPath(),(dis->GetPath()).GetLength());
								rect.SetRect(now.loca.cx,now.loca.cy,now.loca.cx + size.cx ,now.loca.cy + size.cy);
							if ( anc != NULL ) anc->SetRect(rect);
						}
					}
					type.type = E_A;
				}								
			}
			else // 디스플레이용 
			{
					pDC->SetTextColor(RGB(0,0,255));
					Logf.lfWeight = 500;
			}

		}
 			break;
		case E_ADDRESS:
			Logf.lfItalic = TRUE;
			contiline = FALSE;
			break;
		case E_B:
			Logf.lfWeight = 700;
			break;
		case E_BASE:
			break;
		case E_BR:
		{		  
			type.loca.cx = now.loca.cx;
			type.loca.cy = now.loca.cy;
			type.type = E_BR;
		}
			break;
		case E_BLOCKQUOTE:
			break;
		case E_BODY:
		{
		   if ( set == TRUE )
		   {
			   if ( FLAG[BODY] == FALSE )
		   	   {
		   			FLAG[BODY] = TRUE ;
				}
			}
			type.type = E_BODY;

			contiline = FALSE;
		}
			break;
		case E_CITE:
			break;
		case E_CODE:
			contiline = TRUE;
			break;
		case E_DEN:
			break;
		case E_DD:
			contiline = FALSE;
			break;
		case E_DIR:
			contiline = FALSE;
			break;
		case E_DL:
			contiline = FALSE;
			break;
		case E_DT:
			contiline = FALSE;
			break;
		case E_EM:
			Logf.lfWeight = 500;
			break;
		case E_FORM:
			break;
		case  E_H1 :
			Logf.lfHeight = -30;
			break ;
		case  E_H2 :
			Logf.lfHeight = -25;
			break ;
		case  E_H3 :
			Logf.lfHeight = -20;
			break ;
		case  E_H4 :
			Logf.lfHeight = -15;
			break ;
		case  E_H5 :
			Logf.lfHeight = -10;
			break ;
		case  E_H6 :
			Logf.lfHeight = -5;
			break ;
		case E_HEAD:
			contiline = FALSE;
			break;
		case E_HR:
		{		  
			if ( set == TRUE )
			{
				CSize mar;				
				Control *con = new Control;
				mar.cx = now.loca.cx + inmargine.cx;
				mar.cy = now.loca.cy + inmargine.cy ;
				con->loca = mar ;
				if ( pDoc->control != NULL )
				{
					now.count = pDoc->control->GetCount();
					pDoc->control->AddTail(con);
				}
			}
			now.type = E_HR;
			type.type = E_HR;
			contiline = FALSE ;
		}
			break;
		case E_HTML:
			contiline = FALSE;
			break;
		case E_I:
			Logf.lfItalic = TRUE;
			break;
		case E_IMG:
			contiline = TRUE; 
			break;
		case E_INPUT:
		{
			if ( set == TRUE)
			{
				if ( FLAG[INPUT] == FALSE )
					FLAG[INPUT] = TRUE;
			}
			type.type= E_INPUT;
		}
			break;
		case E_ISINDEX:
			break;
		case E_KBD:
			break;
		case E_LI:
		{
			if ( set == TRUE )
			{
				CSize mar;
				Control *con = new Control;
				mar.cx = now.loca.cx + inmargine.cx;
				mar.cy = now.loca.cy + inmargine.cy ;
				con->loca = mar;
				if ( pDoc->control != NULL )
				{
					now.count = pDoc->control->GetCount();
					pDoc->control->AddTail(con);
				}
			}
			now.type = E_LI;
			type.type = E_LI;
		}
			break;
		case E_LINK:
			break;
		case E_META:
			break;
		case E_MENU:
			break;
		case E_NEXTID:
			break;
		case E_OL:
		{
			type.type = E_OL;
		}
			break;
		case E_OPTION :
			break;
		case E_P:
		{		  
			type.type = E_P;
		}
			break;
		case E_PRE:
			break;
		case E_SAMP:
			break;
		case E_SELECT:
			break;
		case E_STRIKE:
			break;
		case E_STRONG:
			Logf.lfWeight = 800;
			break;
		case E_TEXTAREA:
		{
			if ( set == TRUE )
			{
				CSize mar;
				mar.cx = now.loca.cx + inmargine.cx;
				mar.cy = now.loca.cy + inmargine.cy;
				if ( FLAG[TEXTAREA] == FALSE )
				{
					FLAG[TEXTAREA] = TRUE ;
					Control *con = new Control;
					con->Init(C_TEXTAREA);
					if ( pDoc->control != NULL )
					{
						now.count = pDoc->control->GetCount();
						con->are->Setxy(mar);
						pDoc->control->AddTail(con);
					}
				}
			}
			now.type = C_TEXTAREA;
			type.type = E_TEXTAREA;
		}
			break;
		case  E_TITLE :
		{
			if ( set == TRUE )
			{
				char * title;
				title = new char[(dis->GetPath()).GetLength()];
				wsprintf(title,dis->GetPath());
				pDoc->SetTitle(title);
				type.type = E_TITLE;
				delete[] title ;
			}
		}
			break;
		case E_TT:
			break;
		case E_U:
			Logf.lfUnderline = TRUE ;
			break;
		case E_UL:
		{
			type.type = E_UL;
		}
			break;
		case E_VAR:
			break;
		default:
			Logf.lfUnderline = FALSE ;
			Logf.lfItalic    = FALSE ;
			Logf.lfWeight    = FALSE ;
			Logf.lfHeight    = -20 ;
			contiline = TRUE;
			break;
		}
		
		strcpy(Logf.lfFaceName,"Arial");
		if(m_font != NULL)
		{
			delete m_font;
			m_font = NULL;
			m_font = new CFont;
			m_font->CreateFontIndirect(&Logf);
		}
		else
		{
			m_font = new CFont;
			m_font->CreateFontIndirect(&Logf);
		}
}
else
{
	switch(element){
		case E_A:
		{
			pDC->SetTextColor(RGB(0,0,0));
			Logf.lfWeight = 400;
			FLAG[ANCHOR] = FALSE ;
		}
 			break;
		case E_ADDRESS:
			Logf.lfItalic = FALSE ;
			contiline = FALSE;
			break;
		case E_B:
			Logf.lfWeight = 400;
			break;
		case E_BASE:
			break;
		case E_BR:
		{		  
			type.type = E_BR;
		}
			break;
		case E_BLOCKQUOTE:
			break;
		case E_BODY:
		{
	   		if ( set == TRUE ) FLAG[BODY] = TRUE ;
			type.type = E_BODY;
		}
			contiline = FALSE ;
			break;
		case E_CITE:
			break;
		case E_CODE:
			contiline = TRUE;
			break;
		case E_DEN:
			break;
		case E_DD:
			contiline = FALSE;
			break;
		case E_DIR:
			contiline = FALSE;
			break;
		case E_DL:
			contiline = FALSE;
			break;
		case E_DT:
			contiline = FALSE;
			break;
		case E_EM:
			Logf.lfWeight = 400;
			break;
		case E_FORM:
		{
			contiline = TRUE ;
		}
			break;
		case  E_H1 :
			Logf.lfHeight = -20;
			contiline = FALSE;
			break ;
		case  E_H2 :
			Logf.lfHeight = -20;
			contiline = FALSE;
			break ;
		case  E_H3 :
			Logf.lfHeight = -20;
			contiline = FALSE;
			break ;
		case  E_H4 :
			Logf.lfHeight = -20;
			contiline = FALSE;
			break ;
		case  E_H5 :
			Logf.lfHeight = -20;
			contiline = FALSE;
			break ;
		case  E_H6 :
			Logf.lfHeight = -20;
			contiline = FALSE;
			break ;
		case E_HEAD:
			contiline = FALSE;
			break;
		case E_HR:
		{		  
			type.type = E_HR;
			contiline = FALSE ;
		}
			break;
		case E_HTML:
			contiline = FALSE ;
			break;
		case E_I:
			Logf.lfItalic = FALSE;
			break;
		case E_IMG:
			contiline = TRUE ;
			break;
		case E_INPUT:
			break;
		case E_ISINDEX:
			break;
		case E_KBD:
			break;
		case E_LI:
		{
			type.type = E_LI;
		}
			break;
		case E_LINK:
			break;
		case E_META:
			break;
		case E_MENU:
			break;
		case E_NEXTID:
			break;
		case E_OL:
		{
			type.type = E_OL;
		}
			break;
		case E_OPTION :
			break;
		case E_P:
		{		  
			type.type = E_P;
		}
			break;
		case E_PRE:
			break;
		case E_SAMP:
			break;
		case E_SELECT:
			break;
		case E_STRIKE:
			break;
		case E_STRONG:
			Logf.lfWeight = 400;
			break;
		case E_TEXTAREA:
		{
			if( FLAG[TEXTAREA] == TRUE )
			{
				if ( con != NULL )
				{
					con->are->CREATE(pDC);
					FLAG[TEXTAREA] = FALSE;
				}
			}
			now.type = C_TEXTAREA;
			type.type = E_TEXTAREA;
		}
			break;
		case  E_TITLE :
			contiline = FALSE;
			break;
		case E_TT:
			break;
		case E_U:
			Logf.lfUnderline = FALSE ;
			break;
		case E_UL:
		{
			type.type = E_UL;
		}
			break;
		case E_VAR:
			break;
		default:
			Logf.lfUnderline = FALSE ;
			Logf.lfItalic    = FALSE ;
			Logf.lfWeight    = FALSE ;
			Logf.lfHeight    = -20 ;
			contiline = TRUE;
			break;
		}
		
		strcpy(Logf.lfFaceName,"Arial");
		if(m_font != NULL)
		{
			delete m_font;
			m_font = NULL;
			m_font = new CFont;
			m_font->CreateFontIndirect(&Logf);
		}
		else
		{
			m_font = new CFont;
			m_font->CreateFontIndirect(&Logf);
		}
}

	return type;
}


Now Display::Linedis(CDC* pDC,CNetmagicDoc *pDoc,Now NOW,int contiline,int OnOff,int start) 
{ //Now 에는 지금 표시할 라인의 첫번째 엘리먼트의 번호와 시작위치가 있다.
//pDC는 화면에 표시할 DC이고 pDoc는 다큐먼트 포인터 now는 위치 contiline 는 지금 엘리먼트의 특성이 
//연속해서 표시 해야 되는 지 아닌지 OnOff 는 지금이 화면에 다표시하고 위치를 기억하고 있는지 아닌지 
//	start 는 지금의 엘리먼트가 시작인지 끝인지
	int  	 len = 0 ;
	int      y;
	int      doing = 0 ;


	y = 0 ;
	imsi.cx = 0 ;
	imsi.cy = 0 ;
	TextSize.cx = 0 ;
	TextSize.cy = 0 ;

	now = new Now(NOW);
	if ( pDoc->display != NULL )
		count = pDoc->display->GetCount();
	temp.Empty();

if ( OnOff == TRUE )// 아직 다 화면에 표시 하지 않았다. 
{
	dis = GetEle(pDoc,now); // 엘리먼트의 포인터 
	temp = dis->GetPath(); // 엘리먼트의 텍스트 
	big = temp.GetLength();// 텍스트의 원래 크기 즉 가장 큰 크기를 얻는다.
	temp = Gettemp(temp,now,big);//텍스트 표시해야 될부분을 얻는다.
	TextSize = Settextsize(pDC,pDoc,dis,now,temp);//텍스트의 사이즈를 얻는다. 

	if ( count == now->index + 1 ) contiline = FALSE;// 맨 끝이면 무조건 찍는다.
	if ( line == NULL ) line = new CObList; // 지금이 라인의 처음 이라면 
	
	if ( contiline == TRUE )		// 엘리먼트의 특성이 계속 이어 써야 되는 것이면 
	{
		if (( pageSize.cx - inmargine.cx - outmargine.cx > now->loca.cx + TextSize.cx ))
		{// 현재의 텍스트가 한 페이지보다 작으면 
			if ( now->flag == 0 || big ==  now->length)// 하나짜리 엘리먼트 연결된 것이 아님 
			{
				line->AddTail(now);	   // 아직은 표시를 하지 않고 리스트에 매단다.
				point.cx += TextSize.cx ; // 한줄에서 가로 위치로 증가 
				NOW.index = now->index ; // 인덱스를 전달 
				NOW.flag = 0 ; // 텍스트가 한 화면에 다 들어가니까 다시 시작 
				NOW.loca.cy  = now->loca.cy ;// 지금의 위치 전달 
				NOW.index++;	 // 엘리먼트가 바뀌어야 된다는 것을 알림 
				NOW.length = 0 ; // 엘리먼트에 있는 텍스트 전체가 달렸으므로 다음 시작점은 0 
				NOW.loca.cx = point.cx ;// 다음 엘리먼트의 시작점은 지금 이포인트 부터 
				NOW.image = 0 ;	//초기값으로 셋팅 
				NOW.doing = 0;
				NOW.count = 0 ;
				NOW.type = 0 ;
				return NOW ;	   // 값을 리턴 
			}
			else // 지금은 중간이다 
			{
				line->AddTail(now);
				point.cx += TextSize.cx;
				
				CString text,veri;
				Now   nn;
				CSize  Text,po;
				Text.cx = 0; Text.cy = 0 ; po.cx = 0 ; po.cy = 0 ;
				text = dis->GetPath();
				if ( now->length <= text.GetLength())
					text = text.Right(text.GetLength() - now->length);
				
				Text = Settextsize(pDC,pDoc,dis,&nn,text);
				veri = Dividetemp(pDC,pDoc,dis,&nn,text,Text,po,TRUE);
				len = veri.GetLength();
				if ( len == 0 ) len = text.GetLength();	// 만일 잘른 길이가 영이면 그대로 표시 
				NOW = Setflag(now,len,big);

				NOW.index = now->index;
				NOW.loca.cx = point.cx;
				NOW.image = 0 ;
				NOW.count = 0 ;
				NOW.type = 0 ;
				if ( NOW.flag  == -1) // 텍스트의 끝이다 
				{
					NOW.index++ ;
					NOW.length = 0 ;
					NOW.flag = 0 ;
					NOW.doing = 0 ;
				}
				return NOW;
			}
		}
		else 
		{		 // 현재의 텍스트 더하기 이전의 크기가 한 화면을 넘으면 내용을 전부 찍어야 됨 
			if ( now->type  == 0 ) // 엘리먼트가 텍스트인 경우 
			{
				if (now->flag != -1 )
				{
					CString veri;
					veri = Dividetemp(pDC,pDoc,dis,now,temp,TextSize,point,TRUE);// 텍스트가 한 화면에 들어갈수 있도록 함 
					len = veri.GetLength();// 한 화면에 들어갈 텍스트 
					if ( len == 0 ) len = temp.GetLength();// 자른 길이가 영이면 다시 원위치 
					NOW = Setflag(now,len,big);
					line->AddTail(now); // 리스트에 다 매담 
				}
			}
			else
			{
				line->AddTail(now); // 이미지인 경우에는 위치만 단다. 
				NOW.index ++ ;
			}

			y = Getlistbig(); // 지금 리스트에 달려 있는 것중 가장 큰것의 높이를 구함 
			imsi = LineBig(pDC,pDoc,now);// 지금 표시하려는 라인중에서 가장 큰것을 구함 
			doing = Line(pDC,pDoc,now,imsi,big,y);// 라인을 표시함 

			Deleteline();// 라인에 달린것을 지움 
			NOW.loca.cx = 0 ; //리턴값을 설정 다찍었으니까 0  
			if ( imsi.cy != 0 )
			{	
				 NOW.loca.cy += imsi.cy ;
				 FontHeight.cy += imsi.cy ;//스크롤용및 전체사이즈 저장 
			}
			NOW.length = len;
			if ( doing != 0 ) NOW.doing = doing ;
			else 	
			{
				NOW.index ++ ;
				NOW.length = 0 ;
				NOW.flag = 0 ;
				NOW.doing = 0 ;
			}
			NOW.image = 0 ;
			NOW.count = 0 ;
			NOW.type = 0 ;
			point.cx = 0 ;
			point.cy = 0 ;
			return NOW;
		}
	}
	else// 무조건 여기서는 한줄이라도 찍어야 됨. 엘리먼트가 끊어 지는 것이다. 
	{
		if ( pageSize.cx - inmargine.cx - outmargine.cx > now->loca.cx + TextSize.cx )
		{// 지금온 텍스트의 크기가 한화면 보다 작으면 
			if ( now->flag == 0)// 텍스트의 처음 이면 
			{
				line->AddTail(now);// 지금의 텍스트를 담 
				y = Getlistbig();// 리스트에 있는 것중 가장 큰것 
				imsi = LineBig(pDC,pDoc,now);// 라인에 있는 것중 가장 큰것 
				Line(pDC,pDoc,now,imsi,big,y);// 라인 표시 
				Deleteline();// 라인에 달린 것을 지움 
	   	
				NOW.index++; // 내용을 다찍었다는 것을 알림 
				NOW.length = 0 ; // 처음 부터 다시 찍으라는 것을 알림 
				NOW.flag = 0;
				NOW.doing = 0;
				NOW.loca.cx = 0 ;
				NOW.image = 0 ;
				NOW.count = 0 ;
				NOW.type = 0 ;
				if ( imsi.cy != 0 ) 
				{
					NOW.loca.cy += imsi.cy; // 다음 부터 찍힐 것의 위치 
					FontHeight.cy += imsi.cy ;
				}
				point.cx = 0 ;
				point.cy = 0 ;
			  
				return NOW ;
			}
			else	   // 지금은 한자라도 찍어야 된고 한화면을 안넘고 중간이다. 
			{
				line->AddTail(now);	// 지금의 위치가 저장된다. 
				if ( now->flag != -1 )
				{
					len = temp.GetLength();// 한 화면에 들어갈 텍스트 한 화면보다 작은니까 
					NOW = Setflag(now,len,big);	// 이것의 의미는 지금의 바탕으로 다음것을 셋팅 
				}
				NOW.index = now->index;
				y = Getlistbig();// 리스트에 있는 것중 가장 큰것 
				imsi = LineBig(pDC,pDoc,now);// 라인에 있는 것중 가장 큰것 
				Line(pDC,pDoc,now,imsi,big,y);// 라인 표시 
				if ( now->flag == -1 )
				{
					NOW.index ++ ;
					NOW.doing = 0 ;
					NOW.flag = 0 ;
					NOW.length = 0 ;
				}
				Deleteline();// 라인에 달린 것을 지움 
				NOW.loca.cx = 0;
				NOW.image = 0 ;
				NOW.count = 0 ;
				NOW.type = 0 ;
				if ( imsi.cy != 0 ) 
				{
					NOW.loca.cy += imsi.cy; // 다음 부터 찍힐 것의 위치 
					FontHeight.cy += imsi.cy ;
				}
				point.cx = 0 ;
				point.cy = 0 ;
				return NOW;
			}
				
		}
		else			// 여기는 무조건 찍는데 한줄이 넘는경우 
		{
			if ( now->type == 0 ) // 엘리먼트가 텍스트인 경우 
			{
				CString veri;
				veri = Dividetemp(pDC,pDoc,dis,now,temp,TextSize,point,TRUE);// 한화면에 표시 될수 있는부분을 돌려줌 
				len = veri.GetLength();// 길이를 구함 
				if ( len == 0 ) len = temp.GetLength();
				NOW = Setflag(now,len,big);
				line->AddTail(now);// 라인에 담 
			}
			else
			{
				line->AddTail(now); // 이미지인 경우에는 위치만 단다. 
				NOW.index ++ ;
			}
			y = Getlistbig();// 리스트에 있는 것중 가장 큰높이 구함 
			imsi = LineBig(pDC,pDoc,now);// 라인에 있는 것중 가장 큰것을 구함 
			doing = Line(pDC,pDoc,now,imsi,big,y);//라인을 표시 
	
			CString text,veri;
			Now   nn;
			CSize  Text,po;
			Text.cx = 0; Text.cy = 0 ; po.cx = 0 ; po.cy = 0 ;
			text = dis->GetPath();
			if ( now->length <= text.GetLength())
				text = text.Right(text.GetLength () - now->length);
			Text = Settextsize(pDC,pDoc,dis,&nn,text);
			veri = Dividetemp(pDC,pDoc,dis,&nn,text,Text,po,FALSE);
			len = veri.GetLength();
			if ( len == 0 ) len = text.GetLength();
			if ( now->flag == -1 )
			{
				NOW.index ++ ;
				NOW.doing = 0 ;
				NOW.flag = 0 ;
				NOW.length = 0 ;
			}
 			NOW = Setflag(now,len,big);// 저장함 
			Deleteline();// 라인에 있는 것을 지움 
			NOW.loca.cx = 0 ;
			if ( imsi.cy != 0 ) 
			{
				NOW.loca.cy += imsi.cy;
				FontHeight.cy += imsi.cy;
			}
			NOW.length = len;
			NOW.image = 0 ;
			NOW.count = 0 ;
			NOW.type = 0 ;
			if ( doing != 0 ) NOW.doing = doing ;
			else 	
			{
				NOW.index ++ ;
				NOW.length = 0 ;
				NOW.flag = 0 ;
				NOW.doing = 0 ;
			}
			point.cx = 0 ;
			point.cy = 0 ;
			return NOW;
		}
	}
}
else // 이제는 모든것 이 다 끝나고 그냥 있는 것 같고 찍으면 됨 
{
	dis = GetEle(pDoc,now); // 엘리먼트의 포인터 
	temp = dis->GetPath(); // 엘리먼트의 텍스트 
	big = temp.GetLength();// 텍스트의 원래 크기를 얻음 
	temp = Gettemp(temp,now,big);//지금 찍어야 하는 부분의 텍스트를 얻음 
	TextSize = Settextsize(pDC,pDoc,dis,now,temp);// 텍스트의 크기를 구함 

	Type type ;
	type.type = 0 ;
	type.loca.cx = 0 ;
	type.loca.cy = 0 ;

	if ( pageSize.cx - inmargine.cx - outmargine.cx > now->loca.cx + TextSize.cx )
	{// 지금온 텍스트의 크기가 한화면 보다 작으면 
		if ( now->type == 0 )// 텍스트 인 경우 
		{
			type = Elepar(pDC,pDoc,dis,start,*now,FALSE);// 만일 특별한 타입일 경우 
			SetFont(dis);
			pOldFont = pDC->SelectObject(m_font);
			pDC->ExtTextOut(now->loca.cx + inmargine.cx ,now->loca.cy + inmargine.cy ,NULL,NULL,temp,temp.GetLength(),NULL); // 이미 다알고 있으니까 그냥 찍는다.	
			pDC->SelectObject(pOldFont);	// 
			delete m_font;
			m_font= NULL ;
			if ( now->flag == 0 ) // 내용을 화면에 찍고 처음으로 직힌곳이다. 
			{
				CString text,veri;
				int end,pre;
				Now   nn;
				CSize  Text,po;
				end = 0 ;
				pre = 0 ;
				Text.cx = 0; Text.cy = 0 ; po.cx = 0 ; po.cy = 0 ;
				text = dis->GetPath(); // 전체의 텍스트를 알아보고 
				end = text.GetLength(); // 전체의 길이를 저장하고 
				if ( now->length <= text.GetLength()) // 만일 지금의 크기가 전체크기보다 작으면 
					text = text.Right(text.GetLength() - now->length);//남은 부분을 구함 
				Text = Settextsize(pDC,pDoc,dis,&nn,text);// 남은 부분의 크기를 구하고 
				veri = Dividetemp(pDC,pDoc,dis,&nn,text,Text,po,FALSE);// 화면에 들어갈수 있게 나누고 
				len = veri.GetLength();// 그것의 크기를 구하고 
				if ( len == 0 ) text.GetLength();// 크기가 영이면  원위치 
				pre += len ; // 길이를  더하고 
				pre += now->length;// 가지고 있는 것도 더하고 
				NOW = Setflag(now,len,big); // 다음에 찍힐 것의 길이를 미리 정한다. 
				NOW.length = len ;
				NOW.loca.cx = 0 ;//다시 시작하니까 
				NOW.loca.cy += TextSize.cy;
				if ( end == pre ) // 텍스트의 끝이다 
				{
					NOW.index++ ;
					NOW.length = 0 ;
					NOW.flag = 0 ;
					NOW.doing = 0 ;
				}

				return NOW;
			}
			else if (now->flag  != 0 || now->length != 0 ) // 텍스트의 중간이 여기에 왔다 
			{  // 여기서 부터나오는 내용은 위치가 기억 되어 있지 않다.
				CString text,veri;
				int end,pre;
				Now   nn;
				CSize  Text,po;
				end = 0 ;
				pre = 0 ;
				Text.cx = 0; Text.cy = 0 ; po.cx = 0 ; po.cy = 0 ;
				text = dis->GetPath();
				end = text.GetLength();
				if ( now->length <= text.GetLength())
					text = text.Right(text.GetLength() - now->length);
				Text = Settextsize(pDC,pDoc,dis,&nn,text);
				veri = Dividetemp(pDC,pDoc,dis,&nn,text,Text,po,FALSE);
				len = veri.GetLength();
				if ( len == 0 ) text.GetLength();
				pre += len ;
				pre += now->length;
				NOW = Setflag(now,len,big); // 다음에 찍힐 것의 길이를 미리 정한다. 
				NOW.length = len ;
				NOW.loca.cx = 0 ;
				NOW.loca.cy += TextSize.cy;
				if ( end == pre ) // 텍스트의 끝이다 
				{
					NOW.index++ ;
					NOW.length = 0 ;
					NOW.flag = 0 ;
					NOW.doing = 0 ;
				}

				return NOW;
			}
		}
		else if ( now->type == A_SRC )
		{
			CPics *pic = NULL ;
		  if ( pDoc->graphicslist != NULL )
		  {
			if ((pos = pDoc->graphicslist->FindIndex(now->image-1)))// 그림일 경우 
				pic=(CPics *)pDoc->graphicslist->GetAt(pos);// 그림 포인터 
			if ( pic != NULL )
			{
				local.cx = pic->GetWidth();//표시하고자 하는 그림의 길이 
				local.cy = pic->GetHeight();// 그림의 높이 
				 pic->DisplayPicture(pDC,(short)(now->loca.cx + inmargine.cx),(short)(now->loca.cy+ inmargine.cy));
			}
			NOW.image = 0 ;
			NOW.count = 0 ;
			NOW.type = 0 ;
			NOW.loca.cx += local.cx;
		  }
		}
		else
		{
			Control *con = NULL ;
		  if ( pDoc->control != NULL )
		  {
			if ((pos = pDoc->control->FindIndex(now->count)))// 그림일 경우 
				con=(Control *)pDoc->control->GetAt(pos);// 그림 포인터 
			if ( con != NULL )
			{
				CSize po;
				local.cx = (con->Size(now->type)).Width();//위치 
				local.cy = (con->Size(now->type)).Height();// 위치 
				po.cx = now->loca.cx + inmargine.cx ;
				po.cy = now->loca.cy + inmargine.cy ;
				con->Show(pDC,now->type,po);
			}
			NOW.image = 0 ;
			NOW.count = 0 ;
			NOW.type = 0 ;
			NOW.loca.cx += local.cx;
		  }
		}

		NOW.index++ ;
		NOW.flag = 0;
		NOW.doing = 0 ;
		return NOW;
	}
	else
	{
		if ( now->type == 0 )//한 화면을 넘으면서 텍스트 인경우 
		{
			if ( now->flag == 0 )
			{
				CString veri; // 임시용으로 만듬 
				veri = Dividetemp(pDC,pDoc,dis,now,temp,TextSize,point,TRUE);// 한 화면에 들어갈 텍스트를 구함 
				len = veri.GetLength(); // 텍스트의 길이 
				if (len == 0 ) len = temp.GetLength();// 만일 길이가 영이면 원위치 
				NOW = Setflag(now,len,big);// 값을 저장 지금의 값 
				type = Elepar(pDC,pDoc,dis,start,*now,FALSE);
				SetFont(dis);// 폰트를 구함 
				pOldFont = pDC->SelectObject(m_font);// 폰트를 설정 
				pDC->ExtTextOut(now->loca.cx + inmargine.cx ,now->loca.cy + inmargine.cy ,NULL,NULL,veri,veri.GetLength(),NULL);// 찍는다.
				pDC->SelectObject(pOldFont);// 폰트를 돌려줌 
				delete m_font;// 지움 
				m_font = NULL ;
				NOW.loca.cy += TextSize.cy;
			}
			else
			{
				CString text,veri;
				int end,pre;
				Now   nn;
				CSize  Text,po;
				end = 0 ;
				pre = 0 ;
				Text.cx = 0; Text.cy = 0 ; po.cx = 0 ; po.cy = 0 ;
				text = dis->GetPath();
				end = text.GetLength();
				if ( now->length <= text.GetLength())
					text = text.Right(text.GetLength() - now->length);
				Text = Settextsize(pDC,pDoc,dis,&nn,text);
				veri = Dividetemp(pDC,pDoc,dis,&nn,text,Text,po,FALSE);
				len = veri.GetLength();
				if ( len == 0 ) text.GetLength();
				pre += len ;
				pre += now->length;
				NOW = Setflag(now,len,big); // 다음에 찍힐 것의 길이를 미리 정한다. 
				NOW.length = len ;
				NOW.loca.cx = 0 ;
				NOW.loca.cy += TextSize.cy;
				if ( end == pre ) // 텍스트의 끝이다 
				{
					NOW.index++ ;
					NOW.length = 0 ;
					NOW.flag = 0 ;
					NOW.doing = 0 ;
				}
				return NOW;
			}
				
		}
		else if ( now->type == A_SRC )// 그림이다.
		{
			CPics *pic = NULL ;
		  if ( pDoc->graphicslist != NULL )
		  {
			if ((pos = pDoc->graphicslist->FindIndex(now->image-1)))// 그림일 경우 
				pic=(CPics *)pDoc->graphicslist->GetAt(pos);// 그림 포인터 
			if (pic != NULL )
			{
				local.cx = pic->GetWidth();//표시하고자 하는 그림의 길이 
				local.cy = pic->GetHeight();// 그림의 높이 
				pic->DisplayPicture(pDC,(short)(now->loca.cx + inmargine.cx),(short)(now->loca.cy + inmargine.cy));// 그림을 찍는다.
			}
			NOW.image = 0 ;
			NOW.loca.cy += local.cy ;
		  }
		}
		else
		{
			Control *con = NULL ;
		  if ( pDoc->control != NULL )
		  {
			if ((pos = pDoc->control->FindIndex(now->count)))// 그림일 경우 
				con=(Control *)pDoc->control->GetAt(pos);// 그림 포인터 
			if (con != NULL )
			{
				CSize po;
				local.cx = (con->Size(now->type)).Width();//위치 
				local.cy = (con->Size(now->type)).Height();// 위치 
				po.cx = now->loca.cx + inmargine.cx;
				po.cy = now->loca.cy + inmargine.cy;
				con->Show(pDC,now->type,now->loca);
			}
			NOW.type = 0 ;
			NOW.count = 0 ;
			NOW.loca.cy += local.cy ;
		  }
		}
		NOW.length = len;
		NOW.loca.cx = 0 ;
		NOW.doing = 1;
		NOW.image = 0 ;
		NOW.count = 0 ;
		NOW.type = 0 ;
		if ( now->flag  == -1 ) 
		{
			NOW.index++ ;
			NOW.length = 0 ;
			NOW.flag = 0 ;
			NOW.doing = 0 ;
		}
		return NOW;
	}
	
}

}

void Display::Deleteline()// 라인에 달린것을 지움 
{
	int i;		
	if ( line != NULL )
		i = line->GetCount();// 라인에 달린것의 갯수를 구함 

	for (int j = 0 ; j < i ; j ++ )//지금 달려있는 것을 지움 
	{
		pos = line->FindIndex(j);// 인덱스로 위치를 구함 
		if ( pos != NULL )
		{
			th = (Now *)line->GetAt(pos);// 위치로 포인터를 구함 
			delete th;// 지움 
			th = NULL ;
		}
	}
	line->RemoveAll();// 라인의 달린것을 다지움 
	delete line;// 라인을 지움 
	line = NULL ;
}

int Display::Getlistbig() // 리스트에 달린것중 가장 큰것을 돌려줌 
{
	int i ,y;
	y = 0 ;
	if ( line != NULL )
		i = line->GetCount();  // 달려있는 것을 파악 
	for ( int j = 0 ; j < i ; j ++ )// 우선 리스트에 있는 엘리먼트중 가장 큰 y값을 가진것으로 y값을 셋팅 
	{
		pos = line->FindIndex(j);
		th = (Now *)line->GetAt(pos);
		if ( y < th->loca.cy ) y = th->loca.cy ;// 가장 큰것만 기억 
	}
	return  y;
}	

int Display::Line(CDC *pDC,CNetmagicDoc *pDoc,Now *now,CSize imsi,int big,int y)// 라이을 표시 
{//pDC 화면에 사용할 DC 이고 pDoc는 다큐먼트 포인터  now 는 위치  imsi는 지금 찍으려는 것중 가장 큰것 
// y 는 지금 리스트에 있는 것중 가장 큰것 big 는 지금의 텍스트 원래 였을 경우의 문자 갯수 
	CString temp;
	Type type;
	type.type = 0 ;
	type.loca.cx = 0 ;
	type.loca.cy = 0 ;
	int i;
	if  ( line != NULL )
    	i = line->GetCount();// 갯수를 구함 
	int doing = 0 ;
	local.cx = 0 ;
	local.cy = 0 ;
	int star = TRUE;

	for ( int j = 0 ; j < i ; j ++ )
	{
		pos = line->FindIndex(j);
		th = (Now *)line->GetAt(pos);
		if ( th->type == 0 )// 텍스트 일경우 
		{
			dis = GetEle(pDoc,th->index);// 엘리먼트를 얻음 
			if(!dis->GetTagflag() )
				if( !dis->GetPathflag() )
					star = FALSE;
			temp = dis->GetPath(); // 텍스트를 구함 
			temp = Gettemp(temp,th,big);// 표시할 부분만 구함 
			if ( temp.GetLength() != 0 )
			{
				doing = 1;
				if ( th->flag == -1 ) 
					doing = 0 ;
			}
			type = Elepar(pDC,pDoc,dis,star,*now,FALSE);// 엘리먼트번호로 폰트셋팅 
			SetFont(dis);// 폰트 생성 
			pOldFont = (CFont *) pDC->SelectObject(m_font);//폰트 선택 
			local = pDC->GetTextExtent(temp,temp.GetLength());// 텍스트 크기 구함 
			if ( local.cy >= imsi.cy ) imsi.cy = local.cy;
			pDC->ExtTextOut(th->loca.cx+ inmargine.cx ,th->loca.cy + imsi.cy - local.cy + inmargine.cy ,NULL,NULL,temp,temp.GetLength(),NULL);// 찍음 
			pDC->SelectObject(pOldFont);//원위치 
			delete m_font;
			m_font = NULL;
		}
		else if ( th->type == A_SRC )
		{
		  if ( pDoc->graphicslist != NULL )
		  {
			if ((pos = pDoc->graphicslist->FindIndex(th->image-1)))// 그림일 경우 
			{
				CPics *pic = NULL ;
				pic=(CPics *)pDoc->graphicslist->GetAt(pos);// 그림 포인터 
				if ( pic != NULL )
				{
					local.cx = pic->GetWidth();//위치 
					local.cy = pic->GetHeight();// 위치 
					pic->DisplayPicture(pDC,(short)(th->loca.cx + inmargine.cx) ,(short)(th->loca.cy + imsi.cy - local.cy + inmargine.cy));
				}
				if ( local.cy >= imsi.cy ) imsi.cy = local.cy;
			}
		  }
		}
		else
		{
		  if ( pDoc->control != NULL )
		  {
			if ((pos = pDoc->control->FindIndex(th->count)))// 컨트롤    
			{
				Control *con = NULL ;
				con=(Control *)pDoc->control->GetAt(pos);// 컨트롤 포인터 
				if ( con != NULL )
				{
					CSize po;
					local.cx = (con->Size(th->type)).Width();//위치 
					local.cy = (con->Size(th->type)).Height();// 위치 
					po.cx = th->loca.cx + inmargine.cx ;
					po.cy = th->loca.cy + imsi.cy - local.cy + inmargine.cy;
					con->Show(pDC,th->type,po);
				}
				if ( local.cy >= imsi.cy ) imsi.cy = local.cy;
			}
		  }
		}

		if ( th->doing == 0 )
			 SaveLoca(th,imsi,local,y);// 위치를 저장 
	}
	return doing;
}

CSize Display::LineBig(CDC *pDC,CNetmagicDoc *pDoc,Now *now)// 라인에 달린것중 가장 큰것 구함 
{ // pDC는 화면에 표시할 DC pDC는 다큐먼트 포인터 now 는 위치   
	CString temp;
	Type type ;
	type.type = 0 ;
	type.loca.cx = 0 ;
	type.loca.cy = 0 ;
	int star = TRUE ;

	imsi.cx = 0 ;
	imsi.cy = 0 ;
	local.cx = 0 ;
	local.cy = 0 ;
	int i ;

	if ( line != NULL )
    	i = line->GetCount();// 라인에 있는 것의 갯수 
	for (int j = 0 ; j < i ; j ++ ) // 지금 찍으려는 라인에서 가장 큰것을 구함 
	{
		pos = line->FindIndex(j);
		th = (Now *)line->GetAt(pos);
		if ( th->type == 0)		  //텍스트 인경우 
		{
			dis = GetEle(pDoc,th->index);
			if(!dis->GetTagflag() )
				if( !dis->GetPathflag() )
					star = FALSE;
			temp = dis->GetPath();
			type = Elepar(pDC,pDoc,dis,star,*now,FALSE);
			SetFont(dis);
			pOldFont = (CFont *) pDC->SelectObject(m_font);
			local = pDC->GetTextExtent(temp,temp.GetLength());
			if ( local.cy >= imsi.cy ) imsi.cy = local.cy ;
			pDC->SelectObject(pOldFont);
			delete m_font;
			m_font = NULL ;
		}
		else if ( th->type == A_SRC )// 그림인 경우 
		{
		  if( pDoc->graphicslist != NULL )
		  {
			if (( pos = pDoc->graphicslist->FindIndex(th->image-1)))
			{
				CPics *pic = NULL ;
				pic=(CPics *)pDoc->graphicslist->GetAt(pos);
				if ( pic != NULL )
				{
					local.cx = pic->GetWidth();
					local.cy = pic->GetHeight();
				}
				if ( local.cy >= imsi.cy ) imsi.cy = local.cy;
			}
		  }
		}
		else
		{
		  if ( pDoc->control != NULL )
		  {
			if (( pos = pDoc->control->FindIndex(th->count)))
			{
				Control *con = NULL ;
				con=(Control *)pDoc->control->GetAt(pos);
				if ( con != NULL )
				{
					local.cx = (con->Size(th->type)).Width();//위치 
					local.cy = (con->Size(th->type)).Height();// 위치 
				}
				if ( local.cy >= imsi.cy ) imsi.cy = local.cy;
			}						 
		   }
		}
	}

	return imsi;
}

CElement* Display::GetEle(CNetmagicDoc *pDoc,Now *now)// 엘리먼트를 돌려줌 
{// pDoc는 다큐먼트 포인터 now는 위치 
	pos = pDoc->display->FindIndex(now->index); // 줄의 처음에 해당하는 엘리먼트의 포지션
	dis = (CElement *)pDoc->display->GetAt(pos); // 엘리먼트의 포인터 
	return dis;
}	

CElement* Display::GetEle(CNetmagicDoc *pDoc,int i)// 엘리먼트를 돌려줌 
{//다큐멑느 포인터 i는 인덱스 
	pos = pDoc->display->FindIndex(i); // 줄의 처음에 해당하는 엘리먼트의 포지션
	dis = (CElement *)pDoc->display->GetAt(pos); // 엘리먼트의 포인터 
	return dis;
}	

CSize Display::Settextsize(CDC *pDC,CNetmagicDoc *pDoc,CElement *dis,Now *now,CString temp)
{// 텍스트의 크기를 돌려줌 
// pDC 는 화면표시에 사용할 DC  pDoc는 다큐먼트 포인터 dis는 엘리먼트 포인터 now는 위치
//temp는 구하고자하는 텍스트 
	if ( now->type == 0 )// 텍스트인경우 
	{
		SetFont(dis);
		pOldFont = (CFont *)pDC->SelectObject(m_font);	  // 폰트를 선택해서 실제의 크기를 계산할수 있게 함 
		TextSize = pDC->GetTextExtent(temp,temp.GetLength());// 텍스트의 크기를 구함 
		pDC->SelectObject(pOldFont);	//다시원위치 
		delete m_font;
		m_font= NULL ;
	}
	else if ( now->type == A_SRC )// 그림인 경우 
	{
	  if ( pDoc->graphicslist != NULL )
	  {
		if (( pos = pDoc->graphicslist->FindIndex(now->image - 1)))
		{
			CPics *pic = NULL ;
			pic = (CPics *)pDoc->graphicslist->GetAt(pos);
			if ( pic != NULL )
			{
				TextSize.cx = pic->GetWidth();
				TextSize.cy = pic->GetHeight();
				if (TextSize.cx < 0 ) TextSize.cx = 0 ;
				if (TextSize.cy < 0 ) TextSize.cy = 0 ;
			}
		}
	  }
	}
	else
	{
	   if( pDoc->graphicslist != NULL )
	   {
		if ((pos = pDoc->control->FindIndex(now->count)))
		{
			Control *con = NULL ;
			con = (Control *)pDoc->control->GetAt(pos);
			if ( con != NULL )
			{
				TextSize.cx = (con->Size(now->type)).Width();
				TextSize.cy = (con->Size(now->type)).Height();
			}
		}
	   }
	}

	return TextSize;
}

CString Display::Gettemp(CString temp,Now *now,int big)// 원래의 텍스트에서 표시할부분만 얻음 
{//temp 자르고자 하는 텍스트  now 위치  big 는 원래 텍스트의 진짜 크기 
	if ( now->doing == 0 )// 화면에 한번도 안찍었다.
	{
		if ( now->length <= temp.GetLength() )
		{
			if ( now->length != 0 )
				temp = temp.Left(now->length);
		}
	}
	else if ( now->flag == 0 ) // 디폴트 일경우는 그냥 돌려주고 길이가 있으면 오른쪽 
	{
		if ( now->length <= temp.GetLength() )
		{
			if ( now->length != 0 )
				temp = temp.Right(temp.GetLength() - now->length);
		}
	}	
	else if ( now->flag < 0 ) // 텍스트의 오른쪽 
	{
		if ( temp.GetLength() >= now->length )
				temp = temp.Right(temp.GetLength () - now->length);
	}
	else // 텍스트의 중간일 경우 
	{
		if ( now->length < big )
		{
			temp= temp.Mid(now->flag,now->length - now->flag);
		}
	}

	return temp;

}

Now Display::Setflag(Now *now,int &len,int big)//다음에 표시될 부분을 설정 
{//now 위치 len 는 앞으로 찍을수 있는 길이 big 는 텍스트의 길이 
	if ( now->length == 0 ) // 지금은 연속해서 찍고 더있다.처음이다.
	{
		now->flag = 0 ;
		now->length += len;// 처음이고 계속 있음을 나타냄 
		len = now->length; // 길이
	}
	else if ( now->length + len < big )// 계속 찍어야 되고 중간이다.
	{
		now->flag = now->length; // 시작점이다.
		now->length += len;	 // 끝점이다.
		len = now->length;		 // 끝점을 넘긴다.
	}
	else if ( now->length + len >= big )// 마지막이다.
	{
		now->length = len ;
		now->flag = -1;
		len = now->length;
	}
	return *now;
}

void Display::SaveLoca(Now *th,CSize imsi,CSize local,int y)// 현재의 위치 저장 
{//th는 위치 imsi 는 그줄에서 가장 큰것 local은 지금의 크기 y는 지금 리스트의 높이 
	scroll[th->index].index = th->index;// 인덱스 저장 
	scroll[th->index].loca.cx = th->loca.cx;// 위치저장 
	scroll[th->index].loca.cy = y + imsi.cy - local.cy ;
	scroll[th->index].image = th->image; // 그림인지 아닌지 저장 
	scroll[th->index].type = th->type;
	scroll[th->index].count = th->count;
}

CString Display::Dividetemp(CDC *pDC,CNetmagicDoc * pDoc,CElement *dis,Now *now,CString temp,CSize TextSize,CSize point,int OnOff)
{// 한화면보다 클경우 알맞게 잘라줌 
// pDC는 화면의 DC pDoc 는 다큐먼트 포인터 dis 는 엘리먼트 포인터 now 위치 temp는 자르려는 텍스트 
// TextSize 는 지금 온 텍스트의 화면상의 길이 point 지금 찍으려는 화면상의 위치
// OnOff 지금이 텍스트를 자를때 스페이스를 고려해야 되는가 아닌가 
	CString left;
	float f=(float)0;
	int i ,in;

	local.cx = 0 ;
	local.cy = 0 ;
	in = FALSE;

	local.cx = pageSize.cx - inmargine.cx - outmargine.cx - point.cx;// 현재 새로운 텍스트를 표시할공간을 계산 
	f = (float)TextSize.cx / (float)local.cx ;// 남은 공간으로 새로온 텍스트를 계산 
	i = (int)((float)temp.GetLength() / f );// 새로온 텍스트의 표시될수 있는 부분을 계산 
	if ( i >= 0 )left = temp.Left(i); // 그분만을 저장 
	
	SetFont(dis);
	pOldFont = (CFont *) pDC->SelectObject(m_font);
	local = pDC->GetTextExtent(left,left.GetLength());// 실제 길이를 얻음 
	
	if ( left.GetLength() >= 1 ) if ( left[left.GetLength() - 1] == ' ' ) in = TRUE ;
	// 잘린곳이 딱 공백이면 통과 아니면 더 짤름 한글일경우 글자가 깨질 경우 대비  
	if ( OnOff == FALSE ) in = TRUE;
	while ( (pageSize.cx - inmargine.cx - outmargine.cx < now->loca.cx + local.cx) || ( in != TRUE ) ) 
	{// 계산할 값이 한 화면을 넘으면 
		int q;
		in = TRUE;
		if (( i = left.GetLength() )>= 1 )// 길이가 최소 1보다는 커야됨 
		{
			for ( q = 1 ; q < i; q ++ )
			{
				if ( left[i - q	- 1] == ' ' )// 공백이 있을때 까지 
				{
					left = left.Left(i - q -1);	// 단어단위로 짤름 
					break;
				}
				else
				{
					if ( q  >= i - 1 ) break; // 공백이 없고 끝까지 다왔으면 브레이크 
				}
			}
		}
		else
 			break;
		local = pDC->GetTextExtent(left,left.GetLength());// 길이를 구함 
		if ( q >= i -1 ) break;// 끝까지 다했으면 브레이크
	}

	pDC->SelectObject(pOldFont);
	delete m_font;
	m_font = NULL ;
	return left;
}	
		 

Now Display::Scroll(CDC* pDC,CNetmagicDoc *pDoc,Now now,int &index ,int OnOff)
{// pDC 는 화면에 표시할 DC pDoc는 다큐멑느 포인터 now 는위치 index 는 지금은 인\덱스 
//OnOff 지금이 계속 화면에 위치를 계산 하면서 증가 해야 하나 안아야 하나 
	element = 0 ;
	Type  type;

    type.loca.cx = 0 ;
	type.loca.cy = 0 ;
	type.type = 0 ;

	int start;

	Now imsi;

	dis = GetEle(pDoc,index);
	element = dis->GetElement();

	if ( !dis->GetTagflag() )
		if (!dis->GetPathflag() )
			start = FALSE;
		else
			start = TRUE;
	else
		start = TRUE ;


	if( OnOff == TRUE )// 새로운 내용을 디스픞래이 할때 
	{				   // FontHeight를 바꿔야 됨 
		if ( element < E_TOTAL )
		{
			if ( dis->GetTagflag() ) // 태그가 있는 경우 엘리먼트가 있다.
			{	// 이곳은 속성에 대하여 각종 폰트의 셋팅만을 한다. 찍지는 않는다. 
				type = Elepar(pDC,pDoc,dis,TRUE,now,TRUE); // 엘리먼트에 대한 파싱 
				if ( dis->GetAttriflag()) // 엘리먼트가 특성을 가지고 있는 경우 
				{
					if( dis->GetPathflag())	// 특성이 값을 가지고 있을 경우 
					{
						type = Attripar(pDoc,pDC,dis,now);
						if ( now.type == A_SRC ) // 특성중 그림인경우 
						{
							now.index = index;
							now = Linedis(pDC,pDoc,now,contiline,TRUE,start);
							if ( now.index != index )
								index ++ ;
						}
						else if ( now.type != 0 )  // 엘리먼트의 특성 만 처리  
						{
							now.index = index;
							now = Linedis(pDC,pDoc,now,contiline,TRUE,start);
							if ( now.index != index )
								index ++ ;
						}
						else
						{
							index ++ ;
						}
					}
					else // 특성만 있는 경우 
					{
						index ++;
					}
				}
				else  // 엘리먼트가 특성이 없는 경우 
				{
					if(dis->GetPathflag()) // 특성은 없지만 값이 있는 경우 
					{
						index ++ ;
					}
					else // 엘리먼트만 있는 경우 
					{
						if (type.type == E_P || type.type == E_BR || type.type == E_UL ||
								type.type == E_OL )
						{				// 지금은 페러그래프다 
							Now nn;
							now.index = index;
							nn = Linedis(pDC,pDoc,now,FALSE /*contiline*/,TRUE,start);
							//만일 리스트에 달린 것이 남아 있다면 우선 찍는다.
							now = nn ;
							now.loca.cx = 0 ;
							now.loca.cy += 10;
							FontHeight.cy += 10 ;
							if ( now.index != index )
								index ++ ;
						} 
						else if ( type.type == E_LI )
						{
							now.index = index;
							now = Linedis(pDC,pDoc,now,FALSE,TRUE,start);
							now.loca.cx = 30;	   	
							point.cx = 30 ;
							index ++ ;
						}
				/*		else if ( type.type == E_HR )
						{
							now.index = index;
							now = Linedis(pDC,pDoc,now,FALSE,TRUE,start);
							index ++ ;
						}  	*/
						else 
						{
							index ++ ;
						}
					}
				}
			}	
			else 
			{
				if (element)  
				{
					if ( dis->GetPathflag() )
					{	// 엘리먼트의 폰트의 특성을 가지고 찍는다. 
						type = Elepar(pDC,pDoc,dis,TRUE,now,TRUE); // 엘리먼트에 대한 파싱 
						if (type.type != E_TITLE )
						{
							now.index = index;
							now = Linedis(pDC,pDoc,now,contiline,TRUE,start);
							if ( now.index != index )
								index ++ ;
						}
						else
						{
							index ++ ;
						}
					}
					else // 태그도 없고 텍스트도 없고 즉 엔드 태그  
					{// 지금 까지 가지고 있던것 특성을 원위치로 
						type = Elepar(pDC,pDoc,dis,FALSE,now,TRUE); // 엘리먼트에 대한 파싱 
						
						if ( type.type == E_UL ||	type.type == E_OL )
						{				// 지금은 페러그래프다 
							Now nn;
							now.index = index;
							nn = Linedis(pDC,pDoc,now,FALSE /*contiline*/,TRUE,start);
							//만일 리스트에 달린 것이 남아 있다면 우선 찍는다.
							now = nn ;
							now.loca.cx = 0 ;
							now.loca.cy += 10;
							FontHeight.cy += 10 ;
							if ( now.index != index )
								index ++ ;
						} 
						else
						{
							now.index = index;
							now = Linedis(pDC,pDoc,now,contiline,TRUE,start);
							if ( now.index != index )
								index ++ ;
						}
					}
				}
				else
				{
					if ( dis->GetPathflag() ) // 디폴트 텍스트 거의 모든 엘리먼트다 
					{// 엘리먼트의 폰트의 특성을 가지고 찍는다. 
						now.index = index;
						now = Linedis(pDC,pDoc,now,contiline,TRUE,start);
						if ( now.index != index )
							index ++ ;
					}
					else 
					{
						index ++ ;
					}
				}
			}
		}
	}
	else
	{
		now = Linedis(pDC,pDoc,now,contiline,FALSE,start);	
		if ( now.index != index ) 
			index ++ ;
	}

	return now;

}
CSize Display::Start()
{
	CSize start;

	start.cy = 0 ;
	start.cx = 0 ;

	switch (Scrollcode) {
		case 2047 : //SB_BOTTOM 
			start = current;
			 break;
		case 511 : //SB_LINEDOWN :
			start.cy = current.cy - lineSize.cy;
			 break;
		case 255 : //SB_LINEUP 
			start.cy = current.cy - lineSize.cy;
			 break;
		case 1023  :// PAGE_DOWN 
			start.cy = current.cy - pageSize.cy; 
			 break;
		case 767 : //SB_PAGEUP 
			start.cy = current.cy - pageSize.cy;
			 break;
		case 1791 : //SB_TOP 
			start = current;
			 break;
		case 1535 :	//THUMBTRACK
			start.cy = current.cy - pageSize.cy ;
			 break;
		default:
			 break;
		}
	if ( start.cy < 0 )
	{
		 start.cy = 0 ;
		 start.cx = 0 ;
	}
	return start;
}
													   
		

void Display::display(CDC* pDC,CNetmagicDoc *pDoc)
{//pDC 화면에 표시할때 사용할 DC pDoc 는 다큐먼트 포인터 
	int index=0;
	int trueflag= FALSE;
	int endflag = FALSE;

	if ( pDoc->display != NULL )
		count = pDoc->display->GetCount();

	Now now;

	point.cx =0 ;
	point.cy =0 ;

	int breakdoflag = FALSE ;
	int breakinflag = FALSE ;
	int breakdiflag = FALSE ;

	if ( line != NULL )
		Deleteline();

	start = Start();
	

	if( outflag != TRUE ) // 만일 처음 부터 끝까지 다 찍지 않았으면 
	{
		while( index < count )// 처음 부터 어브젝트에 달린 갯수 까지 
		{
			if( (scroll[index].index != 0) &&( done > index ) && ( done != now.index)) 
			{ // 한번 찍힌것 중 인덱스가 지금까지 찍은것보다 작고 인덱스가 지금이 아니다. 
				if ( trueflag != TRUE )
				{
					now.index = scroll[index].index;
					now.loca = scroll[index].loca ;
					now.image = scroll[index].image;
					now.type = scroll[index].type;
					now.count = scroll[index].count;
				}
				if (( start.cy <= now.loca.cy ) && (current.cy + pageSize.cy >= now.loca.cy ))
				{ // 시작점보다 크고 지금의 위치가 퓨포트 더하기 페이지 사이즈 보다 작은때 
				 	breakdoflag = TRUE ;
					now = Scroll(pDC,pDoc,now,index,FALSE);
					if ( now.doing != 0 ) 
						trueflag = TRUE ;
					else 
					{
						trueflag = FALSE;
						now.length = 0 ;
						now.doing = 0 ;
					}

				}
				else
					index ++;
				
			}
		//	else if ((done <= index ) && ( FontHeight.cy <= current.cy + pageSize.cy ))
			else if ( (done <= index ) && ( index < count ) )
			{	// 지금이 처음으로 디스플래이 하는 곳이다. 현재의 높이가 퓨포트 더하기 페이즈 사이즈보다 작은경우 
				if ( done == 0 ) imagecount = 0 ;
				breakinflag = TRUE ;
				now = Scroll(pDC,pDoc,now,index,TRUE);
				Totalsize = FontHeight ;
				done = index;
				if ( index == count ) outflag = TRUE; 
				if (index == count - 1 )
				{
					if ( now.doing != 0 )
					{
						if ( now.flag == -1  || now.flag == 0 )
							outflag = TRUE ;
					}
					else if ( endflag == FALSE )
					{
						endflag = TRUE ;
					}
					else
						outflag = TRUE; 

				}
			}
			else
			{	// 디스플래이 영역을 벗어나면 
				if ( breakinflag == TRUE ) return;
				else index ++ ;
			}

		}		
	}
	else
	{
		while(index < count )
		{
			if(scroll[index].index != 0 ) // 이미 디스플래이가 다 되어서 그림과 폰트가 있는 것만 찍는다 
			{
				if ( trueflag != TRUE )
				{
					now.index = scroll[index].index;
					now.loca = scroll[index].loca ;
					now.image = scroll[index].image;
					now.type = scroll[index].type;
					now.count = scroll[index].count;
				}
				if (( start.cy <= now.loca.cy ) && (current.cy + pageSize.cy >= now.loca.cy ))
				{
				 	breakdiflag = TRUE ;
					now = Scroll(pDC,pDoc,now,index,FALSE);
					if ( now.doing != 0 ) 
						trueflag = TRUE ;
					else 
					{
						trueflag = FALSE;
						now.length = 0 ;
						now.doing = 0 ;
					}

				}
				else
				{
					if( breakdiflag == TRUE ) return ;
					index ++ ;
				}
			}
			else
				index ++ ;
		}
	}

}
