//// PCX.CPP

#include "stdafx.h"
#include "pics32.h"
#include "pcx.h"
#include "bufffile.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

///////////////////////////////////////////////////////////////////////////
// The constructor must get a file name so that the picture information
// can be obtained before the picture is loaded.

CPcx::CPcx (char *Filename)
{

	if (Filename) PreparePCXPicture (Filename);

}


///////////////////////////////////////////////////////////////////////////
// This routine allocates mPaletteBuffer, opens the file, finds the PCX
// palette, and reads it into mPaletteBuffer.

BOOL CPcx::GetPCXPalette (void)
{
BOOL ReturnFlag = FALSE;

	// If the picture information hasn't be retrieved,
	// return and indicate failure.
	if (!mPrepared) return(FALSE);

	CFile cf;

	// Attempt to open the picture file.
	if (!cf.Open (mFilename, CFile::modeRead)) return(FALSE);

	// Find the file length so that we can look for a
	// palette that was tacked on the end.
	long length = cf.GetLength ();

	// Delete the old palette buffer if it was allocated.
	if (mPaletteBuffer) delete [] mPaletteBuffer;
	// Allocate the new palette buffer.
	mPaletteBuffer = new unsigned char [mNumberOfColors*3];
	// Exit from the code if the allocation was unsuccessful.
	if (!mPaletteBuffer) goto ExitGetPalette;

	// Seek to the PCX palette.
	cf.Seek (16L, CFile::begin);
	// Read in the sixteen color palette that's in the
	// PCX header. This won't be the palette we use if
	// there's one tacked on at the end of the file.
	cf.Read (mPaletteBuffer, 16 * 3);
	
	// Seek to the end of the file minus the palette and
	// a single byte for the flag.
	cf.Seek (length - (long) mNumberOfColors * 3 - 1, CFile::begin);
	unsigned char flag;
	// Read the flag. If it's 0x0c, there's a palette
	// tacked on at the end of the data.
	cf.Read (&flag, sizeof(char));
	if (flag == 0x0c) cf.Read (mPaletteBuffer, mNumberOfColors * 3);

	// Set our return value to indicate success.
	ReturnFlag = TRUE;

ExitGetPalette:
	cf.Close ();
	
	return(ReturnFlag);
}


///////////////////////////////////////////////////////////////////////////
// The following code retrieves all information about the picture file
// that we'll need to create the bitmap and manipulate the data. The only
// information not retrived here is the palette.

BOOL CPcx::PreparePCXPicture (char *Filename)
{

	// Store the file name in case we wan't to save without
	// giving a new file name.
	::lstrcpy (mFilename, Filename);

	CFile cf;

	// Attempt to open the file. It's possible that it doesn't
	// exist. This will happen if we're "saving as..." to a new
	// file.
	if (cf.Open (Filename, CFile::modeRead)) cf.Close ();
	else return(TRUE);

	// By this point, we've established that the file exists.
	// We must then get the picture type.
	short PicType = PictureType( Filename );
	if (PicType <= 0) return(FALSE);

	// Call the code which does the actual reading of the PCX
	// header and assigns the values to the member variables
	// such as mWidth and mBitsPerPixel.
	if (!GetPCXHeader ()) return(FALSE);

	// Let other functions know that we've retrieved the picture
	// file information.
	mPrepared = TRUE;

	// Attempt to get the PCX palette.
	if (!GetPCXPalette ()) return(FALSE);
	
	// Return indicating success.
	return(TRUE);	

}


///////////////////////////////////////////////////////////////////////////
// This code loads the picture file into a memory buffer. It then calls
// the base class function which makes it into a bitmap, creates the
// palette, and makes a native bitmap.

BOOL CPcx::LoadPicture (CDC *pDC, short Flags)
{

	// If we haven't retrieved the picture file information,
	// there's no way we can proceed with loading.
	if (!mPrepared) return(FALSE);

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
	if (!mGlobalDestination) return(FALSE);
	// Lock the memory and use mDestinationBuffer to point to it.
	mDestinationBuffer =
		(unsigned char *) ::GlobalLock (mGlobalDestination);

	CBufferedFile cf;
	
	// Open the picture file. If it doesn't open,
	// return indicating non-success.
	if (!cf.Open (mFilename, CFile::modeRead)) return(FALSE);
	// Seek past the header and palette since we
	// have the information we need.
	cf.Seek (128L, cf.begin);
	
	unsigned char count, data, i;
	DWORD Counter = 0L;
	short HBytes = mByteWidth * mBitPlanes;
	unsigned char *DestinationBuffer = mDestinationBuffer;

	// Decode one horizontal line at a time.
	for (short y=0; y<mHeight; y++){
	short x = 0;
	while( x < HBytes ){
			// Read the count (or data for non-repeating) byte
			cf.Read (&count, 1);

			// If the two most significant bits are set, this
			// is a repeat. The lower six bits of this byte
			// will indicate the number of times to store the
			// data. The next byte in the file will give the
			// actual data value to store.
			if (( count & 0xc0 ) == 0xc0){
				cf.Read (&data, 1);
				count &= 0x3f;
				for (i=0; i<count; i++){
					*DestinationBuffer++ = data;
					Counter++;
					if (Counter >= mBufferSize || x >= HBytes) i = count;
					x++;
					}
				}
			// We come here to store a single byte of non-repeating data.
			else{
				*DestinationBuffer++ = count;
				Counter++;
				x++;
				}
			// If we've met or gone past the buffer size,
			// set the x and y variables to the decoding will end.
			if (Counter >= mBufferSize){
				x = HBytes;
				y = mHeight;
				}
			}
		}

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
	return(TRUE);

}                                       


///////////////////////////////////////////////////////////////////////////
// This code saves the picture data that's store in mLoadedBitmap.

BOOL CPcx::SavePicture (char *Filename, short PictureType)
{
	CBufferedFile cf;

	// A file can be saved using the stored filename.
	char *SaveFilename = Filename;
	if (!SaveFilename) SaveFilename = mFilename;

	// If no picture has been loaded, don't save.
	if (!mLoaded) return(FALSE);

	// Try to create the file. Return
	// indicating failure if this call fails.
	if (!cf.Open (Filename, CFile::modeCreate | CFile::modeWrite))
		return(FALSE);

	// Create, error trap, and lock a buffer to which we'll retrieve
	// the bitmap bits.
	HGLOBAL hGlobal = ::GlobalAlloc (GMEM_FIXED, mBufferSize + 1000L);
	if (!hGlobal){
		cf.Close ();
		return(FALSE);
		}
	unsigned char *MemoryBuffer =
		(unsigned char *) ::GlobalLock (hGlobal);
	mLoadedBitmap.GetBitmapBits (mBufferSize, MemoryBuffer);

	// Call the code which writes the PCX header.
	WritePCXHeader (&cf);

	short HBytes = mByteWidth * mBitPlanes;
	unsigned char count, data;
	short x, y;
		
	// Compress one scan line at a time
	// starting at the top of the screen.
	for (y=0; y<mHeight; y++){

		// Compress this scan line. (We don't wrap around scanlines
		// as some PCX libraries do.)
		x = 0;
		while( x < HBytes ){

			// See if we have repeating data.
			if (MemoryBuffer[0] == MemoryBuffer[1]){
				data = MemoryBuffer[0];
				count = 0;
				while( x < mByteWidth
					&& MemoryBuffer[0] == MemoryBuffer[1] && count < 0x3f ){
					MemoryBuffer++;
					count++;
					x++;
					}
				count |= 0xc0;
				cf.Write (&count, sizeof(char));
				cf.Write (&data, sizeof(char));
				}
			// See if we have the unusual case of non-repeating
			// data which has it's most significant two bits set.
			else if (( MemoryBuffer[0] & 0xc0 ) == 0xc0){
				count = 0xc1;
				data = *MemoryBuffer++;
				cf.Write (&count, sizeof(char));
				cf.Write (&data, sizeof(char));
				x++;
				}
			// Store a single, non-repeating byte of data.
			else{
				count = *MemoryBuffer++;
				cf.Write (&count, sizeof(char));
				x++;
				}

			}
		}

	// If we have more than sixteen colors, we
	// need to write the 0x0c byte and then the palette.
	if (mNumberOfColors > 16){
		short i = 0x000c;
		cf.Write (&i, sizeof(char));
		cf.Write (mPaletteBuffer, mNumberOfColors * 3);
		}

	// Close the file.
	cf.Close ();
	
	// Delete the memory we used for retrieving the bitmap bits.
	::GlobalUnlock (hGlobal);
	::GlobalFree (hGlobal);

	// Return indicating success.
	return(TRUE);

}


///////////////////////////////////////////////////////////////////////////
// This code reads the PCX header into the base class data.

BOOL CPcx::GetPCXHeader (void)
{
	CFile cf;
	
	// Attempt to open the file. Return non-success if it fails.
	if (!cf.Open (mFilename, CFile::modeRead)) return(FALSE);

	// The following local variables are what makes up the PCX header.
	char manuf;
	char hard;
	char encode;
	char bitpixel;
	unsigned short x1, y1, x2, y2;
	unsigned short hres, vres;
	char pal[48];
	char vmode;
	char nplanes;
	unsigned short bplin;
	unsigned short palinfo;
	unsigned short shres, svres;

	// Read all of the header data, even those items
	// we're not going to actually use.
	cf.Read (&manuf, sizeof(char));
	cf.Read (&hard, sizeof(char));
	cf.Read (&encode, sizeof(char));
	cf.Read (&bitpixel, sizeof(char));
	cf.Read (&x1, sizeof(short));
	cf.Read (&y1, sizeof(short));
	cf.Read (&x2, sizeof(short));
	cf.Read (&y2, sizeof(short));
	cf.Read (&hres, sizeof(short));
	cf.Read (&vres, sizeof(short));
	cf.Read (pal, sizeof(char) * 48);
	cf.Read (&vmode, sizeof(char));
	cf.Read (&nplanes, sizeof(char));
	cf.Read (&bplin, sizeof(short));
	cf.Read (&palinfo, sizeof(short));
	cf.Read (&shres, sizeof(short));
	cf.Read (&svres, sizeof(short));
	cf.Close ();

	// Set the mPrepared flag to TRUE, set mWidth, mHeight,
	// mBitsPerPixel, and mBitPlanes from the header data
	// that we read in.
	mPrepared = 1;
	mWidth = x2 - x1 + 1;
	mHeight = y2 - y1 + 1;
	mBitsPerPixel = bitpixel;
	mBitPlanes = nplanes;

	// Calculate mByteWidth, mNumberOfColors from our data.
	switch( mBitsPerPixel ){
		case 1:
			mByteWidth = ( mWidth + 7 ) >> 3;
			if (mByteWidth & 1) mByteWidth++;
			mNumberOfColors = 1 << mBitPlanes;
			break;
		case 2:
			mByteWidth = ( mWidth + 3 ) >> 2;
			mNumberOfColors = 4;
			if (mByteWidth & 1) mByteWidth++;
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
	mBufferSize =
		(DWORD) mByteWidth * (DWORD) mBitPlanes * (DWORD) mHeight;

	// Return indicating success.
	return(TRUE);

}


///////////////////////////////////////////////////////////////////////////
// This code writes the PCX header data to the file.

void CPcx::WritePCXHeader (CFile *cf)
{
	
	// Write the signature bytes.
	static char signature[] = { 0x0a, 0x05, 0x01 };
	cf->Write (signature, 3);
		
	// Write mBitsPerPixel
	cf->Write (&mBitsPerPixel, sizeof(char));

	// Write x1, y1, x2, y2.
	short i = 0;
	cf->Write (&i, sizeof(short));
	cf->Write (&i, sizeof(short));
	i = mWidth - 1;
	cf->Write (&i, sizeof(short));
	i = mHeight - 1;
	cf->Write (&i, sizeof(short));

	// Write the image width and height.
	cf->Write (&mWidth, sizeof(short));
	cf->Write (&mHeight, sizeof(short));
		
	// Write the first 16 colors of the palette and one
	// extra byte for vmode which is ignored.
	cf->Write (mPaletteBuffer, 49);
		
	// Write mBitPlanes
	cf->Write (&mBitPlanes, sizeof(char));
	i = mWidth;
	if (mBitPlanes != 1) i = ( mByteWidth * mBitPlanes );
	cf->Write (&i, sizeof(short));
	i = 1;
	cf->Write (&i, sizeof(short));
	cf->Write (&i, sizeof(short));
	cf->Write (&i, sizeof(short));
		
	// Write special padding that will identify the class
	// library which was used to save the picture.
	static char padding[] =
		"Created w/class lib, C++ Power Toolkit-Ventana Press          ";
	cf->Write (padding, 54);

}

