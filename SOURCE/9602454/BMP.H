//// BMP.H

class CBMP : public CPics
{
private:
	DWORD mImageSize;
	
protected:

public:
	CBMP( char *Filename );

	virtual BOOL LoadPicture( CDC *dc, short Flags = 0 );
	virtual BOOL SavePicture( char *Filename = NULL, short PictureType = -1 );

private:
	BOOL GetBMPPalette( void );
	BOOL GetBMPHeader( void );
	void WriteBMPHeader( CFile * );
	BOOL PrepareBMPPicture( char * );
		
};


