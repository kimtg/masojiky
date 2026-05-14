#ifndef _LSK_CONTROL_H
#define _LSK_CONTROL_H

#include "chckbox.h"
#include "passw.h"
#include "radiobut.h"
#include "rset.h"
#include "submit.h"
#include "textbox.h"
#include "scroll.h"
#include "textarea.h"

#define  C_CHECK     1
#define  C_PASS      2
#define  C_RADIO     3
#define  C_SUBMIT    4
#define  C_TEXT      5
#define  C_RESET     7
#define  C_TEXTAREA  8


class Control : public CObject
{
public:
	CCheck   *check;
	CPass    *pass;
	CRadio   *radio;
	CSubmit  *submit;
	CRset    *reset;
	CTextbox *text;
	CTextarea *are;
	CSize    loca;
	CRect    hr;
	CRect    li;

public:
	Control();
	~Control();
	void DrawHr(CDC *pDC,CSize temp);
	CRect GetHr();
	void DrawLi(CDC *pDC,CSize temp);
	CRect GetLi();
	CRect Size(int type);
	void Show(CDC *pDC,int type,CSize temp);
	void Init(int type);
};

#endif


