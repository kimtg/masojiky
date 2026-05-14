#ifndef _PASER_H
#define _PASER_H

class CPaser : public CObject
{
private:
	CString token;
	int     token_kind;

	CString Eletoken;
	CString Attrtoket;
	int     Endtag;

	CString pString;

public:
	
	void GetToken();
	void Parsing();
	void PassSpace();
	void IntePreter();
};

#endif

