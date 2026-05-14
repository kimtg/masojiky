//// PICS.H

#define PCX 1
#define ICO 2
#define GIF 3
#define BMP 4

#define SETPALETTE 1
#define DISPLAYBITMAP 2
#define CREATEDISPLAYBITMAP 4

#ifndef __PICS__
#define __PICS__
class CPics	 : public CObject
{

protected:
	short mBitPlanes, mBitsPerPixel;
	short mNumberOfColors;
	short mByteWidth;
	short mWidth, mHeight;
	short mXPos, mYPos;
	short mScreenBitPlanes, mScreenBitsPerPixel;
	short mScreenWidth, mScreenHeight;
	short mNumberOfScreenColors;
	DWORD mBufferSize, mNativeBufferSize;

	short mFlags, mLoaded, mPrepared;

	unsigned char *mDestinationBuffer;
	HGLOBAL mGlobalDestination;
	unsigned char *mPaletteBuffer;

	CBitmap mLoadedBitmap;
	CBitmap mNativeBitmap;
	CBitmap *mDisplayBitmap;
public:
	CPalette mPalette;
protected:	
	char mFilename[130];

public:
	CPics ();
	~CPics ();
	virtual BOOL LoadPicture (CDC *, short Flags = 0);
	virtual BOOL SavePicture (char *Filename = NULL, short PictureType = -1);
	BOOL DisplayPicture (CDC *, short x = -1, short y = -1);
	BOOL DisplayPicture (CDC *, short x , short y,short wx,short wy);
	BOOL SetPal (CDC *);
	BOOL CreatePicture (CDC *, short, short, short, short);
	static CPics *MakeNewPicture (char *);
	static short PictureType (char *);
	void operator= (const CPics &);
	short GetWidth();
	short GetHeight();
	CPalette GetPalette();

private:
	CBitmap *MakeBitmapNative (void);
	short ClosestPaletteIndex (unsigned char *, short, short);

};
#endif
