#include "stdafx.h"
#include "element.h"

CElement::CElement()
{
	ele.parser = 0 ;
}

CElement::~CElement()
{
}

int CElement::GetFontItalic()
{
	return ele.Element.italic ;
}
int CElement::GetFontSize()
{
	return ele.Element.size;
}

int CElement::GetFontBold()
{
	return ele.Element.bold;
}
int CElement::GetFontUnder()
{
	return ele.Element.underline;
}

void CElement::SetFontSize(int size)
{
	ele.Element.size = size;
}

void CElement::SetFontItalic(int OnOff)
{
	ele.Element.italic = OnOff;
}

void CElement::SetFontBold(int OnOff)
{
	ele.Element.bold = OnOff;
}

void CElement::SetFontUnderline(int OnOff)
{
	ele.Element.underline = OnOff;
}

int CElement::GetAttriflag()
{
	return ele.Element.attriflag;
}

int CElement::GetElement()
{
	return ele.Element.element;
}

int CElement::GetAttri()
{
	return ele.Element.attri;
}

int CElement::GetPathflag()
{
	return ele.Element.path;
}

int CElement::GetTagflag()
{
	return ele.Element.tagflag;
}

CString CElement::GetPath()
{
	return m_stringData;
}

void CElement::SetAttriflag(int OnOff)
{
	ele.Element.attriflag = OnOff;
}

void CElement::SetElement(int set)
{
	ele.Element.element = set;
}

void CElement::SetAttri(int set)
{
	ele.Element.attri = set ;
}

void CElement::SetPathflag(int OnOff)
{
	ele.Element.path = OnOff;
}

void CElement::SetTagflag(int OnOff)
{
	ele.Element.tagflag = OnOff;
}

void CElement::SetPath(CString set)
{
	m_stringData = set ;
}




