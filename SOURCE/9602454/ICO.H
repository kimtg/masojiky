//// ICO.H

class CICO : public CPics
{
private:

protected:

public:
	CICO (char *Filename);

	virtual BOOL LoadPicture (CDC *dc, short Flags = 0);
	virtual BOOL SavePicture (char *Filename = NULL, short PictureType = -1);

private:
	BOOL GetICOPalette (void);
	BOOL GetICOHeader (void);
	void WriteICOHeader (CFile *);
	BOOL PrepareICOPicture (char *);
		
};

