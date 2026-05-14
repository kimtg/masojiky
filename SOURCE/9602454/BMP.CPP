//// BMP.CPP

#include "stdafx.h"
#include "pics32.h"
#include "bmp.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

///////////////////////////////////////////////////////////////////////////
// The constructor must get a file name so that the picture information
// can be obtained before the picture is loaded.

CBMP::CBMP (char *Filename)
{

	if (Filename) PrepareBMPPicture (Filename);

}


///////////////////////////////////////////////////////////////////////////
// This routine allocates mPaletteBuffer, opens the file, finds the BMP
// palette, and reads it into mPaletteBuffer.

BOOL CBMP::GetBMPPalette (void)
{
	register short i;
	BOOL ReturnValue = FALSE;
	
	// If the picture information hasn't be retrieved,
	// return and indicate failure.
	if (!mPrepared) return( FALSE );
		
	CFile cf;

	// Attempt to open the picture file.
	if (!cf.Open (mFilename, CFile::modeRead)) return (FALSE);

	// Delete the old palette buffer if it was allocated.
	if (mPaletteBuffer) delete [] mPaletteBuffer;
	// Allocate the new palette buffer.
	mPaletteBuffer = new unsigned char [mNumberOfColors*3];
	// Exit from the code if the allocation was unsuccessful.
	if (!mPaletteBuffer) goto ExitGetPalette;

	// Seek to the BMP palette.
	cf.Seek( 54L, CFile::begin );
		
	// Read in the palette and close the file. Note that for
	// our purposes, the fourth byte of each color which contains
	// the flags is discarded.
	unsigned char junk[20];
	for (i=0; i<mNumberOfColors; i++){
		cf.Read (junk, 4);
		mPaletteBuffer[i*3] = junk[2];
		mPaletteBuffer[i*3+1] = junk[1];
		mPaletteBuffer[i*3+2] = junk[0];
		}

	// Set our return value to indicate success.
	ReturnValue = TRUE;

ExitGetPalette:
	cf.Close ();

	return (ReturnValue);

}


///////////////////////////////////////////////////////////////////////////
// The following code retrieves all information about the picture file
// that we'll need to create the bitmap and manipulate the data. The only
// information not retrived here is the palette.

BOOL CBMP::PrepareBMPPicture (char *Filename)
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
	short PicType = PictureType (Filename);
	if (PicType <= 0) return (FALSE);

	// Call the code which does the actual reading of the BMP
	// header and assigns the values to the member variables
	// such as mWidth and mBitsPerPixel.
	if (!GetBMPHeader ()) return (FALSE);

	// Let other functions know that we've retrieved the picture
	// file information.
	mPrepared = TRUE;

	// Attempt to get the BMP palette.
	if (!GetBMPPalette ()) return (FALSE);
	
	// Return indicating success.
	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// This code loads the picture file into a memory buffer. It then calls
// the base class function which makes it into a bitmap, creates the
// palette, and makes a native bitmap.

BOOL CBMP::LoadPicture (CDC *pDC, short Flags)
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
	// Seek past the header and palette since we
	// have the information we need.
	cf.Seek (54L + (LONG) mNumberOfColors * 4L, cf.begin);
	
	// We need to place the bitmap data upside down as we read
	// it in since it's store upside-down. We'll use ind1 to
	// point to the correct destination in memory.
	long ind1 = (DWORD) ( mHeight - 1 ) * (DWORD) mByteWidth;

	// We may have to deal with some byte padding if the
	// image width is not an even multiple of four.
	short extra = 0;
	while (( mByteWidth + extra ) & 3) extra++;
	
	// Allocate a small temporary buffer which we'll use for
	// reading in the data. The reason we do this instead of
	// reading it directly into the buffer is that it makes
	// it easier to deal with padding bytes.
	unsigned char *reader = (unsigned char *) new unsigned char [3000];

	for (short h=0; h<mHeight; h++){
		// Read the bytes.
		cf.Read (reader, mByteWidth + extra);
		// Place the bytes into mDestinationBuffer.
		for (short w=0; w<mByteWidth; w++)
			mDestinationBuffer[ind1++] = reader[w];
		// Move our destination index back two scan lines. We advanced it
		// when we just stored the data, and we must back up to the previous
		// scan line since we're storing in reverse order.
		ind1 -= (DWORD) ( mByteWidth * 2 );
		}
	delete [] reader;
	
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

BOOL CBMP::SavePicture (char *Filename, short PictureType)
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

	// Call the code which writes the BMP header.
	WriteBMPHeader (&cf);

	// Write the BMP Palette. (Note that we need a
	// fourth byte for the flags.)
	for (short i=0; i<(short)mNumberOfColors; i++){
		unsigned char junk[20];
		junk[0] = mPaletteBuffer[i*3+2];
		junk[1] = mPaletteBuffer[i*3+1];
		junk[2] = mPaletteBuffer[i*3];
		junk[3] = 0;
		cf.Write (junk, 4);
		}

	// We need to place the bitmap data upside down as we write
	// it out since it must be stored upside-down. We'll use ind1 to
	// point to the correct source in memory.
	long ind1 = (DWORD) ( mHeight - 1 ) * (DWORD) mByteWidth;

	// We may have to deal with some byte padding if the
	// image width is not an even multiple of four.
	short extra = 0;
	while (( mByteWidth + extra ) & 3) extra++;

	// Allocate a small temporary buffer which we'll use for
	// writing out the data. The reason we do this instead of
	// writing it directly from the buffer is that it makes
	// it easier to deal with padding bytes.
	unsigned char *reader = (unsigned char *) new unsigned char [3000];

	for (short h=0; h<mHeight; h++){
		// Put the bytes in the temporary buffer.
		for (short w=0; w<mByteWidth; w++) reader[w] = MemoryBuffer[ind1++];
		// Move our source index back two scan lines. We advanced it
		// when we just stored the data, and we must back up to the previous
		// scan line since we're retreiving in reverse order.
		ind1 -= (DWORD) ( mByteWidth * 2 );
		// Write the bytes.
		cf.Write (reader, mByteWidth);
		// Write the extra bytes if there are any.
		if (extra) cf.Write (reader, extra);
		}
	delete [] reader;

	// Close the file.
	cf.Close ();

	// Delete the memory we used for retrieving the bitmap bits.
	::GlobalUnlock (hGlobal);
	::GlobalFree (hGlobal);

	// Return indicating success.
	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// This code reads the BMP header into the base class data.

BOOL CBMP::GetBMPHeader (void)
{
	CFile cf;
	
	// Attempt to open the file. Return non-success if it fails.
	if (!cf.Open (mFilename, CFile::modeRead)) return (FALSE);

	// The following local variables are what makes up the BMP header.
	unsigned short bfType;
	DWORD bfSize;
	unsigned short bfReserved1;
	unsigned short bfReserved2;
	DWORD bfOffBits;
	DWORD biSize;
	LONG biWidth;
	LONG biHeight;
	WORD biPlanes;
	WORD biBitCount;
	DWORD biCompression;
	DWORD biSizeImage;
	LONG biXPelsPerMeter;
	LONG biYPelsPerMeter;
	DWORD biClrUsed;
	DWORD biClrImportant;

	// Read all of the header data, even those items
	// we're not going to actually use.
	cf.Read (&bfType, sizeof(unsigned short));
	cf.Read (&bfSize, sizeof(DWORD));
	cf.Read (&bfReserved1, sizeof(unsigned short));
	cf.Read (&bfReserved2, sizeof(unsigned short));
	cf.Read (&bfOffBits, sizeof(DWORD));
	cf.Read (&biSize, sizeof(DWORD));
	cf.Read (&biWidth, sizeof(LONG));
	cf.Read (&biHeight, sizeof(LONG));
	cf.Read (&biPlanes, sizeof(WORD));
	cf.Read (&biBitCount, sizeof(WORD));
	cf.Read (&biCompression, sizeof(DWORD));
	cf.Read (&biSizeImage, sizeof(DWORD));
	mImageSize = biSizeImage;
	cf.Read (&biXPelsPerMeter, sizeof(LONG));
	cf.Read (&biYPelsPerMeter, sizeof(LONG));
	cf.Read (&biClrUsed, sizeof(DWORD));
	cf.Read (&biClrImportant, sizeof(DWORD));

	cf.Close ();

	// Set the mPrepared flag to TRUE, set mWidth, mHeight,
	// mBitsPerPixel, and mBitPlanes from the header data
	// that we read in.
	mPrepared = TRUE;
	mWidth = (short) biWidth;
	mHeight = (short) biHeight;
	mBitsPerPixel = biBitCount;
	mBitPlanes = biPlanes;

	// Calculate mByteWidth, mNumberOfColors from our data.
	switch( mBitsPerPixel ){
		case 1:
			mByteWidth = ( mWidth + 7 ) >> 3;
			if (mByteWidth & 1) mByteWidth++;
			mNumberOfColors = 1 << mBitPlanes;
			break;
		case 2:
			mByteWidth = ( mWidth + 3 ) >> 2;
			if (mByteWidth & 1) mByteWidth++;
			mNumberOfColors = 4;
			break;
		case 4:
			mByteWidth = ( mWidth + 1 ) >> 1;
			mNumberOfColors = 16;
			if (mByteWidth & 1) mByteWidth++;
			break;
		case 8:
			mByteWidth = mWidth;
			mNumberOfColors = 256;
			if (mByteWidth & 1) mByteWidth++;
			break;
		}
	// Calculate the buffer size.
	mBufferSize = (DWORD) mByteWidth * (DWORD) mBitPlanes * (DWORD) mHeight;

	// Return indicating success.
	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// This code writes the BMP header data to the file.

void CBMP::WriteBMPHeader (CFile *cf)
{
	
	// Write the signature bytes.
	static char signature[] = { 'B', 'M' };
	cf->Write (signature, 2);

	// The following local variables (plus the first two bytes 'BM)
	// are what make up the BMP header.
	DWORD bfSize;
	DWORD bfOffBits;
	DWORD biSize;
	LONG biWidth;
	LONG biHeight;
	WORD biPlanes;
	WORD biBitCount;
	DWORD biCompression;
	DWORD biSizeImage;
	LONG biXPelsPerMeter;
	LONG biYPelsPerMeter;
	DWORD biClrUsed;
	DWORD biClrImportant;

	// Calculate the size of the file.
	bfSize = 54L + mNumberOfColors * 4L + mByteWidth * (DWORD) mHeight;
	cf->Write (&bfSize, sizeof(DWORD));
		
	short i = 0;
	cf->Write (&i, sizeof(short));
	cf->Write (&i, sizeof(short));

	// Calculate the offset to the bitmap data.
	bfOffBits = 54L + mNumberOfColors * 4L;
	cf->Write (&bfOffBits, sizeof(DWORD));

	// Header size is always 40.
	biSize = 40L;
	cf->Write (&biSize, sizeof(DWORD));

	// Write the width.
	biWidth = (LONG) mWidth;
	cf->Write (&biWidth, sizeof(LONG));

	// Write the height.
	biHeight = (LONG) mHeight;
	cf->Write (&biHeight, sizeof(LONG));

	// Write the number of bitm planes.
	biPlanes = (WORD) mBitPlanes;
	cf->Write (&biPlanes, sizeof(WORD));

	// Write the number of bits per pixel.
	biBitCount = (WORD) mBitsPerPixel;
	cf->Write (&biBitCount, sizeof(WORD));

	// We'll always save with no compression.
	biCompression = 0L;
	cf->Write (&biCompression, sizeof(DWORD));

	// Calculate the image size.
	biSizeImage = mByteWidth * (DWORD) mHeight;
	cf->Write (&biSizeImage, sizeof(DWORD));

	// Write these values. I'm not really sure what they mean.
	biXPelsPerMeter = biYPelsPerMeter = 0x7b1L;
	cf->Write (&biXPelsPerMeter, sizeof(LONG));
	cf->Write (&biYPelsPerMeter, sizeof(LONG));

	// Write the number of colors.
	biClrUsed = mNumberOfColors;
	cf->Write (&biClrUsed, sizeof(DWORD));

	// Set to zero, all colors are important.
	biClrImportant = 0L;
	cf->Write (&biClrImportant, sizeof(DWORD));

};

