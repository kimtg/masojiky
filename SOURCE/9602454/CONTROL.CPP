#include "stdafx.h"
#include "control.h"
#include "define.h"
#include "global.h"

Control::Control()
{
	check = NULL ;
	pass = NULL ;
	radio = NULL ;
	submit = NULL ;
	text  = NULL ;
	reset = NULL ;
	are = NULL ;
}

Control::~Control()
{
	if ( check != NULL )
		delete check;
	if ( pass  != NULL )
		delete pass ;
	if ( radio != NULL )
		delete radio;
	if ( submit!= NULL )
		delete submit;
	if ( text  != NULL )
		delete text ;
	if ( reset != NULL )
		delete reset;
	if ( are != NULL )
		delete are;
}

CRect Control::Size(int type)
{
	CRect rect;
switch(type) {
	case  C_CHECK :
		if ( check != NULL )
			rect = check->GetRect();
		break;
	case  C_PASS:
		if  ( pass != NULL )
			rect = pass->GetRect();
		break;
	case  C_RADIO:
		if  ( radio!= NULL )
			rect = radio->GetRect();
		break;
	case  C_SUBMIT:
		if  (submit!= NULL )
			rect = submit->GetRect();
		break;
	case  C_TEXT:
		if  ( text != NULL )
			rect = text->GetRect();
		break;
	case  C_RESET:
		if( reset != NULL )
			rect = reset->GetRect();
		break;
	case  C_TEXTAREA:
		if( are != NULL )
			rect = are->GetRect();
		break;
	case  E_HR:
			rect = GetHr();
		break;
	case  E_LI:
			rect = GetLi();
		break;

	default:
		break;
	}
	return rect;
}

void Control::DrawLi(CDC *pDC,CSize temp)
{
	CSize drw;

	drw.cy = temp.cy;
 
    CPen pPen ;	 // 첫번째 펜을 선택
	CPen *pOldPen;

	pPen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));   
	pOldPen = pDC->SelectObject(&pPen);		// 펜의 색을 저장함
	pDC->Ellipse(15,drw.cy,21,drw.cy + 6 );
	pDC->SelectObject(pOldPen);
	pPen.DeleteObject();

}

CRect Control::GetLi()
{
	li.SetRect(0,0,6,0);
	return li;
}

CRect Control::GetHr()
{
	if (hr.Width() == 0 )
	{
		hr.left = 0 ;
		hr.right = 400;
	}

	if ( hr.Height() == 0 )
	{
		hr.top= 0 ;
		hr.bottom = 10 ;
	}
	return hr;
}

void Control::DrawHr(CDC *pDC,CSize temp)
{
// 튀어 나온 막대선의 구현 
//	CGdiObject* pOldPen;
    CPen pPen,pPen1 ;	 // 첫번째 펜을 선택
	CPen *pOldPen;
	CRect rect;
	
	int m_rect;
	::GetClientRect(m_wnd->m_hWnd,rect);	 // 현재 화면의 값을 얻기위해
	m_rect = rect.Width();	 // 현재 화면의 폭을 얻음

	pPen.CreatePen(PS_SOLID, 1, RGB(255, 255, 255));   // 흰색의 선을 그림
	pOldPen = pDC->SelectObject(&pPen);		// 펜의 색을 저장함
	
	pDC->MoveTo(temp.cx + 10 , temp.cy + 3 );									// 시작 표시
	hr.left = temp.cx + 10 ;
	hr.top = temp.cy + 3 ;
	pDC->LineTo(temp.cx + m_rect-20, temp.cy + 3 );						// 라인을 지정 위치까지 그림
	
	pDC->SelectObject(pOldPen);			// 저장된 펜을 돌려줌
	pPen.DeleteObject();

	pDC->SetPixel(temp.cx + 10 , temp.cy + 4 , RGB(255, 255, 255));		// 흰색 점 표기
	pDC->SetPixel(temp.cx + 10 , temp.cy + 5 , RGB(255, 255, 255));		// 흰색 점 표기
	pDC->SetPixel(temp.cx + m_rect-20 , temp.cy + 4 , RGB(0, 0, 0)); 	// 검은 점 표기
	pDC->SetPixel(temp.cx + m_rect-20 , temp.cy + 5 , RGB(0, 0, 0)); 	// 검은 점 표기
	
	// 두번째 팬을 선택함 
	pPen1.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	pOldPen = pDC->SelectObject(&pPen1);
	pDC->MoveTo(temp.cx + 10 , temp.cy + 6 );
	pDC->LineTo(temp.cx + m_rect-20, temp.cy + 6 );

	hr.right = temp.cx + m_rect -20 ;
	hr.bottom = temp.cy + 6 ;

	pDC->SelectObject(pOldPen);
	pPen1.DeleteObject();

}

void Control::Init(int type)
{
switch(type) {
	case  C_CHECK :
		if ( check == NULL )
			check = new CCheck;
		break;
	case  C_PASS:
		if  ( pass == NULL )
			pass = new CPass;
		break;
	case  C_RADIO:
		if  ( radio== NULL )
			radio = new CRadio;
		break;
	case  C_SUBMIT:
		if  (submit== NULL )
			submit = new CSubmit ;
		break;
	case  C_TEXT:
		if  ( text == NULL )
			text = new CTextbox;
		break;
	case  C_TEXTAREA:
		if  ( are == NULL )
			are = new CTextarea;
		break;
	case  C_RESET:
		if( reset == NULL )
			reset = new CRset;
		break;
	default:
		break;
	}
}

void Control::Show(CDC *pDC,int type,CSize temp)
{

switch(type){
	case  C_CHECK :
		if ( check != NULL )
			check->Show(temp);
		break;
	case  C_PASS:
		if  ( pass != NULL )
			pass->Show(temp);
		break;
	case  C_RADIO:
		if  ( radio!= NULL )
			radio->Show(temp);
		break;
	case  C_SUBMIT:
		if  (submit!= NULL )
			submit->Show(temp);
		break;
	case  C_TEXT:
		if  ( text != NULL )
			text->Show(temp);
		break;
	case  C_TEXTAREA:
		if  ( are != NULL )
			are->Show(temp);
		break;
	case  E_HR:
		DrawHr(pDC,temp);
		break;
	case  E_LI:
		DrawLi(pDC,temp);
		break;
	case  C_RESET:
		if ( reset != NULL )
			reset->Show(temp);
		break;
	default:
		break;
	}
}

