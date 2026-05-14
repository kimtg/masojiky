//// ICO.CPP

#include "stdafx.h"
#include "pics32.h"
#include "ico.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

///////////////////////////////////////////////////////////////////////////
// The constructor must get a file name so that the picture information
// can be obtained before the picture is loaded.

CICO::CICO (char *Filename)
{

	if (Filename) PrepareICOPicture (Filename);

}


///////////////////////////////////////////////////////////////////////////
// This routine allocates mPaletteBuffer
// and fills it in from the system palette entries.

BOOL CICO::GetICOPalette (void)
{
	register short i;
	BOOL ReturnValue = FALSE;

	// If the picture information hasn't be retrieved,
	// return and indicate failure.
	if (!mPrepared) return (FALSE);

	// Allocate and error trap the entries array.
	PALETTEENTRY *entries;
	entries = (PALETTEENTRY *) new char [mNumberOfScreenColors*sizeof(RGBQUAD)];
	if (!entries) return (FALSE);

	// Get the system palette entries.
	HDC hdc;
	hdc = GetDC (NULL);
	if( mNumberOfScreenColors == 16 ){
		::GetSystemPaletteEntries (hdc, 0, 16, (PALETTEENTRY *) entries);
		}
	else{
		::GetSystemPaletteEntries (hdc, 0, 256, (PALETTEENTRY *) entries);
		for( i=8; i<16; i++ ){
			entries[i].peRed = entries[i+240].peRed;
			entries[i].peGreen = entries[i+240].peGreen;
			entries[i].peBlue = entries[i+240].peBlue;
			}
		}
	ReleaseDC (NULL, hdc);

	// Delete the old palette buffer if it was allocated.
	if (mPaletteBuffer) delete [] mPaletteBuffer;
	// Allocate the new palette buffer.
	mPaletteBuffer = new unsigned char [mNumberOfColors*3];
	// Exit from the code if the allocation was unsuccessful.
	if (!mPaletteBuffer) goto ExitGetPalette;

	// Store the palette entries into mPaletteBuffer.
	for (i=0; i<16; i++){
		mPaletteBuffer[i*3] = entries[i].peRed;
		mPaletteBuffer[i*3+1] = entries[i].peGreen;
		mPaletteBuffer[i*3+2] = entries[i].peBlue;
		}

	// Set our return value to indicate success.
	ReturnValue = TRUE;

ExitGetPalette:
	// Delete the allocated memory.
	delete [] entries;

	return (ReturnValue);

}


///////////////////////////////////////////////////////////////////////////
// The following code retrieves all information about the picture file
// that we'll need to create the bitmap and manipulate the data. The only
// information not retrived here is the palette.

BOOL CICO::PrepareICOPicture (char *Filename)
{

	// Store the file name in case we wan't to save without
	// giving a new file name.
	::lstrcpy (mFilename, Filename);

	CFile cf;

	// Attempt to open the file. It's possible that it doesn't
	// exist. This will happen if we're "saving as..." to a new
	// file.
	if (cf.Open (Filename, CFile::modeRead)) cf.Close ();
	else return (TRUE);

	// By this point, we've established that the file exists.
	// We must then get the picture type.
	short PicType = PictureType( Filename );
	if (PicType <= 0) return (FALSE);

	// Call the code which does the actual reading of the BMP
	// header and assigns the values to the member variables
	// such as mWidth and mBitsPerPixel.
	if (!GetICOHeader ()) return (FALSE);

	// Let other functions know that we've retrieved the picture
	// file information.
	mPrepared = TRUE;

	// Attempt to get the ICO palette.
	if (!GetICOPalette ()) return (FALSE);
	
	// Return indicating success.
	return (TRUE);	

}


///////////////////////////////////////////////////////////////////////////
// This code loads the picture file into a memory buffer. It then calls
// the base class function which makes it into a bitmap, creates the
// palette, and makes a native bitmap.

BOOL CICO::LoadPicture (CDC *pDC, short Flags)
{

	// If we haven't retrieved the picture file information,
	// there's no way we can proceed with loading.
	if (!mPrepared) return (FALSE);

	// If for some reason we've already allocated
	// mGlobalDestionation, free it.
	if (mGlobalDestination){
		::GlobalUnlock (mGlobalDestination);
		::GlobalFree (mGlobalDestination);
		}

	// Allocate the memory buffer to which we'll store the
	// picture file data.
	mGlobalDestination = ::GlobalAlloc (GMEM_FIXED, mBufferSize + 1000L);
	// If the allocation failed, return indicating non-success.
	if (!mGlobalDestination) return (FALSE);
	// Lock the memory and use mDestinationBuffer to point to it.
	mDestinationBuffer =
		(unsigned char *) ::GlobalLock (mGlobalDestination);

	CFile cf;

	// Open the picture file. If it doesn't open,
	// return indicating non-success.
	if (!cf.Open (mFilename, CFile::modeRead)) return (FALSE);
	// Seek past the header since we have the information we need.
	cf.Seek (126L, cf.begin);
	
	// Retrieve the data and convert it to 8 bit-per-pixel format.
	unsigned char *temp = new unsigned char [1000];
	cf.Read (temp, 16 * 32);
	for (register short y=0; y<32; y++){
		for (register short x=0; x<16; x++){
			mDestinationBuffer[(31-y)*32+x*2] = ( temp[y*16+x] >> 4 );
			mDestinationBuffer[(31-y)*32+x*2+1] = ( temp[y*16+x] & 0x0f );
			}
		}
	delete [] temp;
		
	// Close the file.
	cf.Close ();

	// Call the base class code which makes the data into a bitmap,
	// creates the CPalette class,
	CPics::LoadPicture (pDC, Flags);

	// Delete the mGlobalDestination memory since we won't need
	// it any more.
	::GlobalUnlock (mGlobalDestination);
	::GlobalFree (mGlobalDestination);
	mGlobalDestination = NULL;

	// Return success.
	return (TRUE);

}                                       


///////////////////////////////////////////////////////////////////////////
// This code saves the picture data that's store in mLoadedBitmap.

BOOL CICO::SavePicture (char *Filename, short PictureType)
{
	CFile cf;

	// A file can be saved using the stored filename.
	char *SaveFilename = Filename;
	if (!SaveFilename) SaveFilename = mFilename;

	// If no picture has been loaded, don't save.
	if (!mLoaded) return (FALSE);

	// Try to create the file. Return
	// indicating failure if this call fails.
	if (!cf.Open (SaveFilename, CFile::modeCreate | CFile::modeWrite))
		return (FALSE);

	// Create, error trap, and lock a buffer to which we'll retrieve
	// the bitmap bits.
	HGLOBAL hGlobal = ::GlobalAlloc (GMEM_FIXED, mBufferSize + 1000L);
	if (!hGlobal){
		cf.Close ();
		return (FALSE);
		}
	unsigned char *MemoryBuffer =
		(unsigned char *) ::GlobalLock (hGlobal);
	mDisplayBitmap->GetBitmapBits (mBufferSize, MemoryBuffer);

	// Call the code which writes the ICO header.
	WriteICOHeader (&cf);

	// Store the ICO data.
	unsigned char *WorkBuffer = MemoryBuffer;
	short DeleteWork = 0;
	long index;
	if (mBitsPerPixel != 8){
		WorkBuffer = new unsigned char [2000];
		DeleteWork = 1;
		unsigned char data, bit;
		for (short y=0; y<32; y++){
			for (short x=0; x<32; x++){
				bit = 0x80 >> ( x & 7 );
				data = 0;
				index = (DWORD) y * mByteWidth * 4 + (DWORD) ( x >> 3 );
				if (MemoryBuffer[index] & bit) data |= 0x08;
				if (MemoryBuffer[index+mByteWidth] & bit) data |= 0x04;
				if (MemoryBuffer[index+mByteWidth*2] & bit) data |= 0x02;
				if (MemoryBuffer[index+mByteWidth*3] & bit) data |= 0x01;
				WorkBuffer[y*32+x] = data;
				}
			}
		}

	unsigned char *temp = new unsigned char [1000];
	cf.Write (temp, 104);

	for (short y=0; y<32; y++){
		for (short x=0; x<32; x++){
			temp[(31-y)*16+x] =
				( WorkBuffer[(DWORD)y*(DWORD)mWidth+(DWORD)x*2] << 4 );
			temp[(31-y)*16+x] |=
				( WorkBuffer[(DWORD)y*(DWORD)mWidth+(DWORD)x*2+1] & 0x0f );
			}
		}
	cf.Write (temp, 16 * 32);
	for (short i=0; i<128; i++) temp[i] = 0;
	cf.Write (temp, 128);

	// Close the file.
	cf.Close ();

	// Delete the memory we used for retrieving the bitmap bits.
	::GlobalUnlock (hGlobal);
	::GlobalFree (hGlobal);

	// Return indicating success.
	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// This code reads the ICO header into the base class data.

BOOL CICO::GetICOHeader (void)
{
	CFile cf;
	
	// Attempt to open the file. Return non-success if it fails.
	if (!cf.Open (mFilename, CFile::modeRead)) return (FALSE);

	// Read all of the header data, even those items
	// we're not going to actually use.
	short Reserved, ResourceType, ResourceCount;
	cf.Read (&Reserved, sizeof(short));
	cf.Read (&ResourceType, sizeof(short));
	cf.Read (&ResourceCount, sizeof(short));
	mWidth = mHeight = mNumberOfColors = 0;
	cf.Read (&mWidth, sizeof(char));
	cf.Read (&mHeight, sizeof(char));
	cf.Read (&mNumberOfColors, sizeof(char));
	cf.Read (&Reserved, sizeof(char));
	cf.Read (&Reserved, sizeof(short));
	cf.Read (&Reserved, sizeof(short));

	cf.Close ();

	// Check the validity of the icon header data.
	if (Reserved || ResourceType != 1 || ResourceCount != 1
		|| mWidth != 32 || mHeight != 32) return (FALSE);

	// Set the mPrepared flag to TRUE, set mWidth, mHeight,
	// mBitsPerPixel, and mBitPlanes.
	mPrepared = 1;
	mBitsPerPixel = 8;
	mBitPlanes = 1;

	// Calculate mByteWidth, mNumberOfColors from our data.
	switch( mBitsPerPixel ){
		case 1:
			mByteWidth = ( mWidth + 7 ) >> 3;
			if (mByteWidth & 1) mByteWidth++;
			break;
		case 2:
			mByteWidth = ( mWidth + 3 ) >> 2;
			if (mByteWidth & 1) mByteWidth++;
			break;
		case 4:
			mByteWidth = ( mWidth + 1 ) >> 1;
			if (mByteWidth & 1) mByteWidth++;
			break;
		case 8:
			mByteWidth = mWidth;
			if (mByteWidth & 1) mByteWidth++;
			break;
		}
	// Calculate the buffer size.
	mBufferSize =
		(DWORD) mByteWidth * (DWORD) mBitPlanes * (DWORD) mHeight;

	// Return indicating success.
	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// This code writes the ICO header data to the file.

void CICO::WriteICOHeader (CFile *cf)
{
	
	// Write all header data.
	short Reserved = 0, ResourceType = 1, ResourceCount = 1;
	cf->Write (&Reserved, sizeof(short));
	cf->Write (&ResourceType, sizeof(short));
	cf->Write (&ResourceCount, sizeof(short));
	short i = 32;
	cf->Write (&i, sizeof(char));
	cf->Write (&i, sizeof(char));
	i = 16;
	cf->Write (&i, sizeof(char));
	cf->Write (&Reserved, sizeof(char));
	cf->Write (&Reserved, sizeof(short));
	cf->Write (&Reserved, sizeof(short));
	long j;
	j = cf->GetLength() - 22L;
	cf->Write (&j, sizeof(long));
	j = 22L;
	cf->Write (&j, sizeof(long));

};


