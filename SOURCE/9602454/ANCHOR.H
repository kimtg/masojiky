#ifndef _LSK_ANCHOR_H
#define _LSK_ANCHOR_H

#include "url.h"
#include "global.h"

class Anchor : public URL
{
private:
	int m_Tag;
	CString HREF;
	CString NAME;
	CString METHOD;
	CRect   rect;
public:
	Anchor();
	~Anchor();
	void SetHref(CString href);
	void SetName(CString name);
	void SetMethod(CString method);
	void SetRect(CRect imsi);

	CString GetHref(void);
	CString GetName(void);
	CString GetMethod(void);
	CRect   GetRect(void);

	BOOL     INRect(CPoint point);

	CPoint Change(CPoint Client);
};

#endif

