//// PCX.H

class CPcx : public CPics
{
private:

protected:

public:
	CPcx (char *Filename);

	virtual BOOL LoadPicture (CDC *pDC, short Flags = 0);
	virtual BOOL SavePicture (char *Filename = NULL, short PictureType = -1);
	
private:
	BOOL GetPCXPalette (void);
	void WritePCXHeader (CFile *);
	BOOL GetPCXHeader (void);
	BOOL PreparePCXPicture (char *);
		
};

