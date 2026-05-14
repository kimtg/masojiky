#ifndef _LSK_PARSER_H
#define _LSK_PARSER_H

#include "object.h"
#include "netmadoc.h"
#include "element.h"
#include "define.h"
#include "objlist.h"

#define DEFAULT		0
#define START		1
#define ELEMENT		2
#define UELEMENT	3
#define ATTRIBUTE	4
#define VALUE		5
#define SVALUE		6
#define STRING		7
#define END			8


class CParser : public CObject
{
private:
	CString token;
	CString Eletext;
	UINT     Endtag;
	char    token_kind[10];
	UINT     indicator;
	char    Eletoken;
	char    Attrtoken;


public:
	CParser();
	~CParser();
	void GetToken(Object &par);
	void Parsing(Object &par,CNetmagicDoc* pDoc);
	int PassSpace(Object &par);
};

#endif

