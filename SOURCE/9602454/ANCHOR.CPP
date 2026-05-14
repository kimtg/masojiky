#include "stdafx.h"

#include "anchor.h"

Anchor :: Anchor()
{
	m_Tag = FALSE;
}

Anchor::~Anchor()
{
}

void Anchor::SetHref(CString href)
{
	HREF = href;
}

void Anchor::SetName(CString name)
{
	NAME = name;
}

void Anchor::SetMethod(CString method)
{
	METHOD = method;
}

void Anchor::SetRect(CRect imsi)
{
	rect.left = imsi.left;
	rect.right = imsi.right;
	rect.top = imsi.top;
	rect.bottom = imsi.bottom;
}

CString Anchor::GetHref(void)
{
	return HREF;
}

CString Anchor::GetName(void)
{
	return NAME;
}


CString Anchor::GetMethod(void)
{
	return METHOD;
}

CRect Anchor::GetRect(void)
{
	return rect;
}

BOOL Anchor::INRect(CPoint point)
{
	return rect.PtInRect(point); 
}


CPoint Anchor::Change(CPoint Client)
{
	CPoint imsi;
	imsi.x = viewport.x + Client.x;
	imsi.y = viewport.y + Client.y;
	return imsi;
}
