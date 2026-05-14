//// PICS.CPP

#include "stdafx.h"
#include "pics32.h"
#include "pcx.h"
#include "bmp.h"
#include "gif.h"
#include "ico.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

CPics::CPics ()
{

	// Set all the memory handles and buffers to NULL
	// so we know they haven't been allocated yet.
	mGlobalDestination = NULL;
	mPaletteBuffer = NULL;
	mDestinationBuffer = NULL;
	mFlags = mLoaded = mPrepared = 0;
	mXPos = mYPos = 0;
	
	// Get the screen bits per pixel and bit plane values.
	HDC hdc = ::GetDC (NULL);
	mScreenBitsPerPixel = ::GetDeviceCaps (hdc, BITSPIXEL);
	mScreenBitPlanes = ::GetDeviceCaps (hdc, PLANES);
	mScreenWidth = ::GetDeviceCaps (hdc, HORZRES);
	mScreenHeight = ::GetDeviceCaps (hdc, VERTRES);
	::ReleaseDC (NULL, hdc);

	// Calculate the number of screen colors based on mScreenBitsPerPixel
	switch (mScreenBitsPerPixel){
		case 1:
			mNumberOfScreenColors = 1 << mScreenBitPlanes;
			break;
		case 2:
			mNumberOfScreenColors = 4;
			break;
		case 4:
			mNumberOfScreenColors = 16;
			break;
		case 8:
			mNumberOfScreenColors = 256;
			break;
		}

}

CPics::~CPics ()
{
	// Free the big memory buffer if it's still allocated.
	if (mGlobalDestination){
		::GlobalUnlock (mGlobalDestination);
		::GlobalFree (mGlobalDestination);
		}

	// Delete the palette buffer if it was allocated.
	if (mPaletteBuffer) delete [] mPaletteBuffer;

	// Delete the bitmaps and the palette.
	mLoadedBitmap.DeleteObject ();
	mNativeBitmap.DeleteObject ();
	mPalette.DeleteObject ();

}


///////////////////////////////////////////////////////////////////////////
// Base class code that all picture classes (BMP, PCX, GIF, and ICO) call
// in order to create the bitmap, palette, and make the bitmap native
// so that it correctly displays.

short CPics::GetWidth()
{
	return mWidth;
}

short CPics::GetHeight()
{
	return mHeight;
}


BOOL CPics::LoadPicture (CDC *pDC, short Flags)
{

	// If the destination buffer wasn't allocated, we can't
	// very well use the data stored in it to create a bitmap.
	if (!mDestinationBuffer) return (FALSE);

	// Set our member flags to the flags that were passed in.
	mFlags = Flags;

	// Delete both bitmaps.
	mLoadedBitmap.DeleteObject ();
	mNativeBitmap.DeleteObject ();

	// Create and error trap the new bitmap.
	if (!mLoadedBitmap.CreateBitmap (mWidth, mHeight, mBitPlanes,
			mBitsPerPixel, mDestinationBuffer)) return (FALSE);

	NPLOGPALETTE npPal;
	WORD i;
	PALETTEENTRY *entries;
        
	// Allocate and error trap the palette entries array.
	entries = (PALETTEENTRY *) new PALETTEENTRY [mNumberOfScreenColors];
	if (!entries) return (FALSE);

	// Get the system palette entries.
	GetSystemPaletteEntries (pDC->m_hDC, 0, mNumberOfScreenColors,
		(LPPALETTEENTRY) entries);

	// Allocate from local heap a logical palette array.
	npPal = (NPLOGPALETTE) ::LocalAlloc (LMEM_FIXED,
		sizeof(LOGPALETTE) +
		mNumberOfScreenColors * sizeof(PALETTEENTRY));

	if (npPal){

		npPal->palVersion = 0x300;
		short NumberOfColors = mNumberOfColors;
		if (NumberOfColors > mNumberOfScreenColors)
			NumberOfColors = mNumberOfScreenColors;

		// If flags indicates we're to set the palette, perform
		// the following code which sets the palette to black.
		if (mFlags & SETPALETTE){
			CPalette blackPalette, *OldPalette;
			for (i=0; i<(WORD)mNumberOfScreenColors; i++){
				npPal->palPalEntry[i].peRed = 0;
				npPal->palPalEntry[i].peGreen = 0;
				npPal->palPalEntry[i].peBlue = 0;
				npPal->palPalEntry[i].peFlags = PC_NOCOLLAPSE;
				}
			npPal->palNumEntries = mNumberOfScreenColors;
			blackPalette.CreatePalette ((LPLOGPALETTE) npPal);
			OldPalette = pDC->SelectPalette (&blackPalette, FALSE);
			pDC->RealizePalette ();
			pDC->SelectPalette (OldPalette, FALSE);
			blackPalette.DeleteObject ();
			}

		npPal->palNumEntries = NumberOfColors;

		// Store the palette data into the logical palette array.
		for (i=0; i<(WORD)NumberOfColors; i++){
			if (i < 10 || ( i > 245 && i < 256 )){
				npPal->palPalEntry[i].peRed = entries[i].peRed;
				npPal->palPalEntry[i].peGreen = entries[i].peGreen;
				npPal->palPalEntry[i].peBlue = entries[i].peBlue;
				npPal->palPalEntry[i].peFlags = 0;
				}
			else{
				npPal->palPalEntry[i].peRed = mPaletteBuffer[i*3];
				npPal->palPalEntry[i].peGreen = mPaletteBuffer[i*3+1];
				npPal->palPalEntry[i].peBlue = mPaletteBuffer[i*3+2];
				npPal->palPalEntry[i].peFlags = PC_RESERVED;
				}
			}
		
		// Delete the palette in case it was
		// previously created.
		mPalette.DeleteObject ();
		// Create the new palette.
		mPalette.CreatePalette ((LPLOGPALETTE) npPal);
		// Free the logical palette array.
		::LocalFree ((HANDLE) npPal);

		// Select the palette, realize the palette, then re-select
		// the old palette if flags indicates we're to set the palette.
		if (mFlags & SETPALETTE){
			CPalette *OldPalette =
				pDC->SelectPalette (&mPalette, FALSE);
			pDC->RealizePalette ();
			pDC->SelectPalette (OldPalette, FALSE);
			}

		delete [] entries;

		}

	// Call the code which will make the loaded bitmap
	// into native screen format.
	mDisplayBitmap = MakeBitmapNative ();

	// If the flags indicate it, display the picture.
	if (mFlags & DISPLAYBITMAP){

		CDC BitmapDC;
		CBitmap *OldBitmap;
		BitmapDC.CreateCompatibleDC (pDC);

		OldBitmap = BitmapDC.SelectObject (mDisplayBitmap);
		pDC->BitBlt (mXPos, mYPos, mWidth, mHeight,
			&BitmapDC, 0, 0, SRCCOPY);
		BitmapDC.SelectObject (OldBitmap);

		}

	// Let other functions know that a picture has been loaded.
	mLoaded = 1;

	// Return with success.
	return (TRUE);
	
}


///////////////////////////////////////////////////////////////////////////
// Base class routine that doesn't do any thing. This is a virtual function.

BOOL CPics::SavePicture (char *Filename, short PictureType)
{

	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// Takes a bitmap and matches it to the screen's attributes, including
// the palette.

CBitmap *CPics::MakeBitmapNative (void)
{

	// Start by setting ReturnBitmap to NULL in case we get an error.
	CBitmap *ReturnBitmap = NULL;

	// Delete any bitmap that might have already been created
	// as part of the Destination class.
	mNativeBitmap.DeleteObject ();

	DWORD ByteWidth, BufferSize;
	short NumberOfColors;

	// Calculate the destination buffer width and size.
	switch (mScreenBitsPerPixel){
		case 1:
			ByteWidth = (DWORD) ( ( mWidth + 7 ) >> 3 );
			if (ByteWidth & 1) ByteWidth++;
			BufferSize =
				ByteWidth * (DWORD) mScreenBitPlanes * (DWORD) mHeight;
			NumberOfColors = 1 << mBitPlanes;
			break;
		case 2:
			ByteWidth = (DWORD) ( ( mWidth + 3 ) >> 2 );
			if (ByteWidth & 1) ByteWidth++;
			BufferSize = ByteWidth * (DWORD) mHeight;
			NumberOfColors = 4;
			break;
		case 4:
			ByteWidth = (DWORD) ( ( mWidth + 1 ) >> 1 );
			if (ByteWidth & 1) ByteWidth++;
			BufferSize = ByteWidth * (DWORD) mHeight;
			NumberOfColors = 16;
			break;
		case 8:
			ByteWidth = (DWORD) mWidth;
			if (ByteWidth & 1) ByteWidth++;
			BufferSize = ByteWidth * (DWORD) mHeight;
			NumberOfColors = 256;
			break;
		default:
			return (NULL);
		}

	// Allocate the color lookup table.
	unsigned char *lookup = new unsigned char [300];

	// Create the lookup table based on the palette buffer.
	if (mPaletteBuffer){

		unsigned char *SystemPalette = new unsigned char [2000];
		PALETTEENTRY *entries;
		entries = (PALETTEENTRY *) new PALETTEENTRY [NumberOfColors];
		HDC hdc = ::GetDC (NULL);
		GetSystemPaletteEntries (hdc, 0, NumberOfColors,
			(LPPALETTEENTRY) entries);
		::ReleaseDC (NULL, hdc);
		short Index;
		for (Index=0; Index<NumberOfColors; Index++){
			SystemPalette[Index*3] = entries[Index].peRed;
			SystemPalette[Index*3+1] = entries[Index].peGreen;
			SystemPalette[Index*3+2] = entries[Index].peBlue;
			}

		delete [] entries;

		// Loop through and find the closest match for the color.
		for (Index=0; Index<mNumberOfColors; Index++){
			lookup[Index] = (unsigned char) ClosestPaletteIndex (SystemPalette,
				Index, NumberOfColors);
			}

		delete [] SystemPalette;

		}

	// If mPaletteBuffer == NULL then create a lookup table
	// in sequential order.
	else{
		for (short i=0; i<256; i++) lookup[i] = (unsigned char) i;
		}


	HGLOBAL hGlobal;
	register unsigned char *DestinationBuffer;
	// Allocate the source buffer and get the bitmap bits.
	hGlobal = ::GlobalAlloc (GMEM_FIXED, BufferSize + 1000L);
	mNativeBufferSize = BufferSize;
	if (!hGlobal) return (NULL);
	DestinationBuffer = (unsigned char *) ::GlobalLock (hGlobal);

	register unsigned char bit;
	unsigned char data, planedata;
	register long index;
	short BitPlane;
	long src = 0L, dst = 0L;
	
	for (short y=0; y<mHeight; y++){
		for (short x=0; x<mWidth; x++){
			// The following code does a GetPixel()
			switch (mBitsPerPixel){
				case 1:
					index = (DWORD) y * mByteWidth
						* (DWORD) mBitPlanes + (DWORD) ( x >> 3 );
					data = 0;
					bit = 0x80 >> ( x & 7 );
					planedata = 0x01;
					for (BitPlane=0; BitPlane<mBitPlanes; BitPlane++){
						if (mDestinationBuffer[index] & bit) data |= planedata;
						index += mByteWidth;
						planedata <<= 1;
						}
					break;
				case 2:
					index = (DWORD) y * mByteWidth + (DWORD) ( x >> 2 );
					if (!( x & 3 ))
						data = ( mDestinationBuffer[index] & 0x03 );
					else if (( x & 3 ) == 1)
						data = ( ( mDestinationBuffer[index] & 0x0c ) >> 2 );
					else if (( x & 3 ) == 2)
						data = ( ( mDestinationBuffer[index] & 0x30 ) >> 4 );
					else data = ( mDestinationBuffer[index] >> 6 );
					break;
				case 4:
					index = (DWORD) y * mByteWidth + (DWORD) ( x >> 1 );
					if (x & 1) data = ( mDestinationBuffer[index] & 0x0f );
					else data = ( mDestinationBuffer[index] >> 4 );
					break;
				case 8:
					data = mDestinationBuffer[src++];
					break;
				}

			// Take the raw data and convert it with the lookup table.
			data = lookup[data];

			// The following code does a SetPixel().
			switch (mScreenBitsPerPixel){
				case 1:
					index = (DWORD) y * ByteWidth
						* (DWORD) mScreenBitPlanes + (DWORD) ( x >> 3 );
					bit = 0x80 >> ( x & 7 );
					planedata = 0x01;
					for (BitPlane=0; BitPlane<mScreenBitPlanes; BitPlane++){
						if (data & planedata) DestinationBuffer[index] |= bit;
						index += ByteWidth;
						planedata <<= 1;
						}
					break;
				case 2:
					index = (DWORD) y * ByteWidth + (DWORD) ( x >> 2 );
					data &= 0x03;
					if (!( x & 3 )) DestinationBuffer[index] |= data;
					else if (( x & 3 ) == 1)
						DestinationBuffer[index] |= ( data << 2 );
					else if (( x & 3 ) == 2)
						DestinationBuffer[index] |= ( data << 4 );
					else data = DestinationBuffer[index] |= ( data << 6 );
					break;
				case 4:
					data &= 0x0f;
					index = (DWORD) y * ByteWidth + (DWORD) ( x >> 1 );
					if (x & 1) DestinationBuffer[index] |= data;
					else DestinationBuffer[index] |= ( data << 4 );
					break;
				case 8:
					DestinationBuffer[dst++] = data;
					break;
				}
			}
		if (mWidth & 1){
			if( mBitsPerPixel == 8 ) src++;
			if( mScreenBitsPerPixel == 8 ) dst++;
			}
		}

	// Delete the lookup table.
	delete [] lookup;

	// Create a bitmap in the Destination class or re-create one in
	// the Source class.
	if (mFlags & CREATEDISPLAYBITMAP){
		if (!mNativeBitmap.CreateBitmap (mWidth, mHeight,
			mScreenBitPlanes, mScreenBitsPerPixel,
			DestinationBuffer)) ReturnBitmap = &mNativeBitmap;
			}
	else{
		mLoadedBitmap.DeleteObject ();
		if (mLoadedBitmap.CreateBitmap (mWidth, mHeight,
			mScreenBitPlanes, mScreenBitsPerPixel,
			DestinationBuffer)) ReturnBitmap = &mLoadedBitmap;
		}

	// Free the source and destination buffer memory blocks.
	::GlobalUnlock (hGlobal);
	::GlobalFree (hGlobal);

	return (ReturnBitmap);

}

///////////////////////////////////////////////////////////////////////
// Find the closest match for the palette index which matches an
// entry in the system palette.

short CPics::ClosestPaletteIndex (
unsigned char *SystemPalette,
short PictureIndex, short NumberOfColors)
{
DWORD Red, Green, Blue;
DWORD CompareRed, CompareGreen, CompareBlue;
DWORD DiffRed, DiffGreen, DiffBlue;
DWORD Distance = 30000000L, temp;
short SelectedIndex = 0, Index;

	unsigned char r, g, b;
	r = mPaletteBuffer[PictureIndex*3];
	g = mPaletteBuffer[PictureIndex*3+1];
	b = mPaletteBuffer[PictureIndex*3+2];
	for (Index=0; Index<NumberOfColors; Index++){
		if( SystemPalette[Index*3] == r &&
			SystemPalette[Index*3+1] == g &&
			SystemPalette[Index*3+2] == b ) return( Index );
		}



	Red = (DWORD) mPaletteBuffer[PictureIndex*3];
	Green = (DWORD) mPaletteBuffer[PictureIndex*3+1];
	Blue = (DWORD) mPaletteBuffer[PictureIndex*3+2];

	for (Index=0; Index<NumberOfColors; Index++){
		CompareRed = (DWORD) SystemPalette[Index*3];
		CompareGreen = (DWORD) SystemPalette[Index*3+1];
		CompareBlue = (DWORD) SystemPalette[Index*3+2];
		if (CompareRed > Red) DiffRed = CompareRed - Red;
		else DiffRed = Red - CompareRed;
		if (CompareGreen > Green) DiffGreen = CompareGreen - Green;
		else DiffGreen = Green - CompareGreen;
		if (CompareBlue > Blue) DiffBlue = CompareBlue - Blue;
		else DiffBlue = Blue - CompareBlue;
		temp =
			DiffRed * DiffRed
			+ DiffGreen * DiffGreen
			+ DiffBlue * DiffBlue;
		if (temp < Distance){
			SelectedIndex = Index;
			Distance = temp;
			if (!temp) return (SelectedIndex);
			}
		}

	return (SelectedIndex);

}


///////////////////////////////////////////////////////////////////////////
// Display a loaded picture at mXPos, mYPos, or override to new values.
/*
BOOL CPics::DisplayPicture (CDC *pDC, short x, short y)
{

	// If no picture has been loaded, return indicating non-success.
	if (!mLoaded) return (FALSE);
	
	// If either value is not -1, set mXPos or mYPos to the new value.
	if (x != -1) mXPos = x;
	if (y != -1) mYPos = y;

	// Create a dc and a CBitmap pointer.
	CDC BitmapDC;
	BitmapDC.CreateCompatibleDC (pDC);
	CBitmap *OldBitmap;

	// Select the bitmap and blit it to the dc.
	OldBitmap = BitmapDC.SelectObject (mDisplayBitmap);
	pDC->BitBlt (mXPos, mYPos, mWidth, mHeight, &BitmapDC, 0, 0, SRCCOPY);
	BitmapDC.SelectObject (OldBitmap);

	// Return indicating success.
	return (TRUE);

}
*/
BOOL CPics::DisplayPicture (CDC *pDC, short x, short y)
{

	// If no picture has been loaded, return indicating non-success.
	if (!mLoaded) return (FALSE);
	
	// If either value is not -1, set mXPos or mYPos to the new value.
	if (x != -1) mXPos = x;
	if (y != -1) mYPos = y;

	// Create a dc and a CBitmap pointer.
	CDC BitmapDC;
	BitmapDC.CreateCompatibleDC (pDC);
	CBitmap *OldBitmap;

	// Select the bitmap and blit it to the dc.
	OldBitmap = BitmapDC.SelectObject (mDisplayBitmap);
	pDC->StretchBlt (mXPos, mYPos, mWidth, mHeight, &BitmapDC, 0, 0,mWidth,mHeight, SRCCOPY);
	BitmapDC.SelectObject (OldBitmap);

	// Return indicating success.
	return (TRUE);

}

///////////////////////////////////////////////////////////////////////////
// Set the palette with the palette of the loaded picture.

BOOL CPics::SetPal (CDC *pDC)
{

	// If no picture has been loaded, return indicating non-success.
	if (!mLoaded) return (FALSE);

	// Select then realize the palette.
	CPalette *OldPalette;
	OldPalette = pDC->SelectPalette (&mPalette, FALSE);
	pDC->RealizePalette ();
	pDC->SelectPalette (OldPalette, FALSE);

	// Return indicating success.
	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// Open a file and determine the picture type.

short CPics::PictureType (char *Filename)
{
	unsigned char Signature[20];
	long length;
	static unsigned char ICOSig[] = { 0x00, 0x00, 0x01, 0x00,
	0x01, 0x00, 0x20, 0x20 };

	CFile cf;

	// Attempt to open the file for reading. Return indicating
	// non-success if the file doesn't open.
	if (!cf.Open (Filename, CFile::modeRead)) return (FALSE);
	// Get the file length so that we'll know if it's an ICO file.
	length = cf.GetLength ();
	// We'll just read in 20 bytes. That's more than enough to
	// determine the picture file type.
	cf.Read (Signature, 20);
	cf.Close ();

	// ICO files are 766 bytes.
	if (length >= 766L && !strnicmp( (const char *) Signature, (const char *)ICOSig, 8)) return (ICO);
	// GIF file start with GIF87a or GIF89a
	if (Signature[0] == 'G' && Signature[1] == 'I'
		&& Signature[2] == 'F' && Signature[3] == '8') return (GIF);
	// BMP file start with BM
	if (Signature[0] == 'B' && Signature[1] == 'M') return (BMP);
	// PCX file start with 0x0a, 0x05, 0x01
	if (Signature[0] == 0x0a && Signature[1] == 0x05
		&& Signature[2] == 0x01) return (PCX);

	// If we haven't found a match, return indicating non-success.
	return (FALSE);

}


///////////////////////////////////////////////////////////////////////////
// Create a picture from the dc.

BOOL CPics::CreatePicture (CDC *pDC, short x1, short y1, short x2, short y2)
{

	// Calculate mWidth, mHeight from the coordinates.
	mWidth = x2 - x1 + 1;
	mHeight = y2 - y1 + 1;

	// Get BitsPerPixel and BitPlanes from the dc.
	mScreenBitsPerPixel = mBitsPerPixel = pDC->GetDeviceCaps (BITSPIXEL);
	mScreenBitPlanes = mBitPlanes = pDC->GetDeviceCaps (PLANES);

	// Calculate the ByteWidth and the number of colors from the
	// information we've obtained.
	switch (mBitsPerPixel){
		case 1:
			mByteWidth = ( mWidth + 7 ) >> 3;
			if (mByteWidth & 1) mByteWidth++;
			mNumberOfColors = 1 << mBitPlanes;
			break;
		case 2:
			mByteWidth = ( mWidth + 3 ) >> 2;
			mNumberOfColors = 4;
			break;
		case 4:
			mByteWidth = ( mWidth + 1 ) >> 1;
			mNumberOfColors = 16;
			break;
		case 8:
			mByteWidth = mWidth;
			mNumberOfColors = 256;
			break;
		}
	// Calculate the buffer size.
	mBufferSize =
		(DWORD) mByteWidth * (DWORD) mBitPlanes * (DWORD) mHeight;

	// Set the x and y position to x1 and y1.
	mXPos = x1;
	mYPos = y1;

	// Let other functions know we have a picture
	// loaded and all necessary information.
	mPrepared = mLoaded = 1;	

	// Delete any bitmaps we might have.
	mNativeBitmap.DeleteObject ();
	mLoadedBitmap.DeleteObject ();
	mDisplayBitmap = &mLoadedBitmap;

	// Delete the old palette buffer if it was allocated.
	if (mPaletteBuffer) delete [] mPaletteBuffer;
	// Allocate the new palette buffer.
	mPaletteBuffer = new unsigned char [mNumberOfColors*3];
	// Return indication non-success if the allocation was unsuccessful.
	if (!mPaletteBuffer) return (FALSE);
	
	NPLOGPALETTE npPal;

	// Allocate from local heap a logical palette array.
	npPal = (NPLOGPALETTE) ::LocalAlloc (LMEM_FIXED,
		sizeof(LOGPALETTE) +
		mNumberOfColors * sizeof(PALETTEENTRY));

	if (!npPal) return (FALSE);

	npPal->palVersion = 0x300;
	npPal->palNumEntries = mNumberOfColors;

	PALETTEENTRY *entries;
	entries = (PALETTEENTRY *) new char [mNumberOfColors*4];
	if (!entries) return (FALSE);
	::GetSystemPaletteEntries (pDC->m_hDC, 0, mNumberOfColors,
		(PALETTEENTRY *) entries);
	for (short i=0; i<mNumberOfColors; i++){
		mPaletteBuffer[i*3] = entries[i].peRed;
		mPaletteBuffer[i*3+1] = entries[i].peGreen;
		mPaletteBuffer[i*3+2] = entries[i].peBlue;
		npPal->palPalEntry[i].peRed = entries[i].peRed;
		npPal->palPalEntry[i].peGreen = entries[i].peGreen;
		npPal->palPalEntry[i].peBlue = entries[i].peBlue;
		npPal->palPalEntry[i].peFlags = 0;
		}
	delete [] entries;

	// Delete the passed in palette in case it was
	// previously created.
	mPalette.DeleteObject ();
	// Create the new palette.
	mPalette.CreatePalette ((LPLOGPALETTE) npPal);
	// Free the logical palette array.
	::LocalFree ((HANDLE) npPal);

	// Create and error trap the new bitmap.
	if( !mLoadedBitmap.CreateCompatibleBitmap( pDC, mWidth, mHeight ) )
		return (FALSE);

	CDC BitmapDC;
	BitmapDC.CreateCompatibleDC (pDC);
	CBitmap *OldBitmap;
	OldBitmap = BitmapDC.SelectObject (&mLoadedBitmap);
	BitmapDC.BitBlt (0, 0, mWidth, mHeight, pDC, x1, y1, SRCCOPY);
	BitmapDC.SelectObject (OldBitmap);

	// Return indicating success.
	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// Make a new picture class based on the file name that's passed in.

CPics *CPics::MakeNewPicture (char *Filename)
{

	short Type;

	// See if it exists. It's possible to create a class with no
	// existing file if the picture is being saved for the first
	// time. If this is the case, we need to get the picture type
	// from the file extension.
	short exist = FALSE;
	CFile cf;
	if (cf.Open (Filename, CFile::modeRead)){
		exist = TRUE;
		cf.Close ();
		Type = PictureType (Filename);
		if (Type < PCX || Type > BMP) return (NULL);
		}
	else{
		char *ext = &Filename[lstrlen(Filename)-3];
		ext[0] = toupper( ext[0] );
		ext[1] = toupper( ext[1] );
		ext[2] = toupper( ext[2] );
		if (ext[0] == 'P' && ext[1] == 'C'
			&& ext[2] == 'X') Type = PCX;
		else if (ext[0] == 'B' && ext[1] == 'M'
			&& ext[2] == 'P') Type = BMP;
		else if (ext[0] == 'G' && ext[1] == 'I'
			&& ext[2] == 'F') Type = GIF;
		else if (ext[0] == 'I' && ext[1] == 'C'
			&& ext[2] == 'O') Type = ICO;
		}

	switch (Type){
		case PCX:
			return (new CPcx (Filename));
			break;
		case GIF:
			return (new CGIF (Filename));
			break;
		case BMP:
			return (new CBMP (Filename));
			break;
		case ICO:
			return (new CICO (Filename));
			break;
		}

	return (NULL);

}


///////////////////////////////////////////////////////////////////////////
// Provide a pics1 = pics2 operation.

void CPics::operator= (const CPics &pic)
{

	mBitPlanes = pic.mBitPlanes;
	mBitsPerPixel = pic.mBitsPerPixel;
	mNumberOfColors = pic.mNumberOfColors;
	mByteWidth = pic.mByteWidth;
	mWidth = pic.mWidth;
	mHeight = pic.mHeight;
	mBufferSize = pic.mBufferSize;

	mLoaded = pic.mLoaded;
	mPrepared = pic.mPrepared;

	if (mPaletteBuffer) delete [] mPaletteBuffer;
	mPaletteBuffer = new unsigned char [mNumberOfColors*3];
	for (short i=0; i<mNumberOfColors*3; i++)
		mPaletteBuffer[i] = pic.mPaletteBuffer[i];

	mLoadedBitmap.DeleteObject ();
	HGLOBAL hGlobal;
	hGlobal = ::GlobalAlloc (GMEM_FIXED, mBufferSize + 1000L);
	if (hGlobal){
		unsigned char *Buffer =
			(unsigned char *) ::GlobalLock (hGlobal);
		pic.mLoadedBitmap.GetBitmapBits (mBufferSize, Buffer);
		mLoadedBitmap.CreateBitmap (mWidth, mHeight, mBitPlanes,
			mBitsPerPixel, Buffer);
		::GlobalUnlock (hGlobal);
		::GlobalFree (hGlobal);
		}
	mDisplayBitmap = &mLoadedBitmap;


	if (&pic.mLoadedBitmap != pic.mDisplayBitmap){
		mNativeBitmap.DeleteObject ();
		hGlobal = ::GlobalAlloc (GMEM_FIXED, mNativeBufferSize + 1000L);
		if (hGlobal){
			unsigned char *Buffer =
				(unsigned char *) ::GlobalLock (hGlobal);
			pic.mNativeBitmap.GetBitmapBits (mNativeBufferSize, Buffer);
			mNativeBitmap.CreateBitmap (mWidth, mHeight, mBitPlanes,
				mBitsPerPixel, Buffer);
			::GlobalUnlock (hGlobal);
			::GlobalFree (hGlobal);
			}
		mDisplayBitmap = &mNativeBitmap;
		}


	short NumberOfColors = mNumberOfColors;
	if( NumberOfColors > mNumberOfScreenColors )
		NumberOfColors = mNumberOfScreenColors;

	PALETTEENTRY *entries;
	entries = (PALETTEENTRY *) new PALETTEENTRY [NumberOfColors];

	if (entries){

		pic.mPalette.GetPaletteEntries (0, NumberOfColors,
			(LPPALETTEENTRY) entries);

		NPLOGPALETTE npPal;
		WORD i;

		// Allocate from local heap a logical palette array.
		npPal = (NPLOGPALETTE) ::LocalAlloc (LMEM_FIXED,
			sizeof(LOGPALETTE) +
			NumberOfColors * sizeof(PALETTEENTRY));

		if (npPal){

			npPal->palVersion = 0x300;
			npPal->palNumEntries = NumberOfColors;

			// Store the palette data into the logical palette array.
			for (i=0; i<(WORD)NumberOfColors; i++){
				npPal->palPalEntry[i].peRed = entries[i].peRed;
				npPal->palPalEntry[i].peGreen = entries[i].peGreen;
				npPal->palPalEntry[i].peBlue = entries[i].peBlue;
				if (i < 10 || ( i > 245 && i < 256 )){
					npPal->palPalEntry[i].peFlags = 0;
					}
				else{
					npPal->palPalEntry[i].peFlags = PC_RESERVED;
					}
				}
		
			// Delete the palette in case it was
			// previously created.
			mPalette.DeleteObject ();
			// Create the new palette.
			mPalette.CreatePalette ((LPLOGPALETTE) npPal);
			// Free the logical palette array.
			::LocalFree ((HANDLE) npPal);

			}
		}
	
}

