//// GIF.CPP

#include "stdafx.h"
#include "pics32.h"
#include "gif.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

///////////////////////////////////////////////////////////////////////////
// The constructor must get a file name so that the picture information
// can be obtained before the picture is loaded.

CGIF::CGIF (char *Filename)
{

	if (Filename) PrepareGIFPicture (Filename);

}

///////////////////////////////////////////////////////////////////////////
// This routine allocates mPaletteBuffer, opens the file, finds the GIF
// palette, and reads it into mPaletteBuffer.

BOOL CGIF::GetGIFPalette (void)
{
	BOOL ReturnValue = FALSE;

	// If the picture information hasn't be retrieved,
	// return and indicate failure.
	if (!mPrepared) return (FALSE);

	CFile cf;

	// Attempt to open the picture file.
	if (!cf.Open (mFilename, CFile::modeRead)) return (FALSE);

	// Delete the old palette buffer if it was allocated.
	if (mPaletteBuffer) delete [] mPaletteBuffer;
	// Allocate the new palette buffer.
	mPaletteBuffer = new unsigned char [mNumberOfColors*3];
	// Exit from the code if the allocation was unsuccessful.
	if (!mPaletteBuffer) goto ExitGetPalette;

	char Header[25];
	// Read the 13-byte GIF header and make sure we have
	// a global palette where it's supposed to be. If it's
	// not there for some reason, return with a failure code.
	cf.Read (Header, 13);
	if (!( Header[10] & 0x80 )) goto ExitGetPalette;
	cf.Read (mPaletteBuffer, mNumberOfColors * 3);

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

BOOL CGIF::PrepareGIFPicture (char *Filename)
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

	// Call the code which does the actual reading of the GIF
	// header and assigns the values to the member variables
	// such as mWidth and mBitsPerPixel.
	if (!GetGIFHeader ()) return (FALSE);

	// Let other functions know that we've retrieved the picture
	// file information.
	mPrepared = TRUE;

	// Attempt to get the GIF palette.
	if (!GetGIFPalette ()) return (FALSE);
	
	// Return indicating success.
	return (TRUE);	

}


static long code_mask[] = {
0, 0x0001, 0x0003, 0x0007,
0x000F, 0x001F, 0x003F, 0x007F,
0x00FF, 0x01FF, 0x03FF, 0x07FF, 0x0FFF };

///////////////////////////////////////////////////////////////////////////
// This code loads the picture file into a memory buffer. It then calls
// the base class function which makes it into a bitmap, creates the
// palette, and makes a native bitmap.

BOOL CGIF::LoadPicture (CDC *pDC, short Flags)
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

	CBufferedFile cfr;

	// Open the picture file. If it doesn't open,
	// return indicating non-success.
	if (!cfr.Open (mFilename, CFile::modeRead)) return (FALSE);
	// Seek past the header and palette since we
	// have the information we need.
	cfr.Seek (mSeekTo, CFile::begin);

	// Allocate the memory we'll need for decoding.
	dstack = new unsigned char [MAX_CODES];
	suffix = new unsigned char [MAX_CODES];
	prefix = new unsigned short [MAX_CODES];
	rowtable = new short [1000];
	decoderline = new unsigned char [1200];

	if (!dstack || !suffix || !prefix || !rowtable || !decoderline){
		cfr.Close ();
		if (dstack) delete [] dstack;
		if (suffix) delete [] suffix;
		if (prefix) delete [] prefix;
		if (decoderline) delete [] decoderline;
		if (rowtable) delete [] rowtable;
		// Return non-success.
		return (FALSE);
		}

	// If the picture isn't interlaced, just
	// set rowtable to consecutive values.
	if (!mInterlaced){
		for (short i=0; i<600; i++) rowtable[i] = i;
		}

	// If the picture is interlaced, set rowtable
	// so that it will display properly.
	else{
		short j = 0, k = 0, l = 0;
		for (short i=0; i<mHeight; i++){
			if (j < 2){
				rowtable[i] = k;
				k += 8;
				if (k > mHeight - 1 && !j) j++, k = 4;
				else if (k > mHeight - 1 && j) j++, k = 2;
				}
			else if (j == 2){
				rowtable[i] = k;
				k += 4;
				if (k > mHeight - 1) j++, k = 1;
				}
			else{
				rowtable[i] = k;
				k += 2;
				}
			}
		}

	// Point DBuffer to the data.
	mDBuffer = mDestinationBuffer;

	// Initialize rowcount to the first row of 0.
	rowcount = 0;

	// Call the decoder code.
	Decoder (mWidth, &cfr);

	// Close the file.
	cfr.Close ();

	// Delete the allocated memory.
	delete [] dstack;
	delete [] suffix;
	delete [] prefix;
	delete [] decoderline;
	delete [] rowtable;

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

BOOL CGIF::SavePicture (char *Filename, short PictureType)
{
	CBufferedFile cfw;
	HGLOBAL hGlobal = NULL;

	// A file can be saved using the stored filename.
	char *SaveFilename = Filename;
	if (!SaveFilename) SaveFilename = mFilename;

	// If no picture has been loaded, don't save.
	if (!mLoaded) return (FALSE);

	short i, ydot, xdot, color;
	unsigned short hashentry;
	short *strlocn;
	unsigned char *blockg;
	short *entrynum;
	unsigned char *codedstrings;
	unsigned char *teststring;
	short ReturnValue = FALSE;
	short startbits, clearcode, endcode, codebits;

	short lentest = 0;
	short lastentry = 0;
	short numentries = 0;
	short numrealentries = 0;
	short nextentry = 1;
	unsigned short hashcode = 0;
	unsigned char blockcount = 0;
	short bytecount = 0;
	short bitcount = 0;

	unsigned char *MemoryBuffer;

	// Allocate the memory we'll need for encoding.
	codedstrings = new unsigned char [MAXSTRING];
	teststring = new unsigned char [MAXTEST];
	strlocn = new short [MAXENTRY];
	entrynum = new short [MAXENTRY];
	blockg = new unsigned char [266];

	if (!codedstrings || !teststring ||
		!strlocn || !entrynum || !blockg) goto ExitGIFSave;

	for (i=0; i<266; i++) blockg[i] = 0;
	for (i=0; i<MAXTEST; i++) teststring[i] = 0;
	for (i=0; i<MAXSTRING; i++) codedstrings[i] = 0;
	for (i=0; i<MAXENTRY; i++) strlocn[i] = 0;
	for (i=0; i<MAXENTRY; i++) entrynum[i] = 0;

	// Try to create the file. Return
	// indicating failure if this call fails.
	if (!cfw.Open (SaveFilename, CFile::modeCreate | CFile::modeWrite))
		goto ExitGIFSave;

	// Create, error trap, and lock a buffer to which we'll retrieve
	// the bitmap bits.
	hGlobal = ::GlobalAlloc (GMEM_FIXED, mBufferSize + 1000L);
	if (!hGlobal) goto ExitGIFSave;
	MemoryBuffer = (unsigned char *) ::GlobalLock (hGlobal);
	mDisplayBitmap->GetBitmapBits (mBufferSize, MemoryBuffer);

	// Call the code which writes the GIF header.
	WriteGIFHeader (&cfw);

	startbits = mBitsPerPixel + 1;

	if (mNumberOfColors == 2) startbits++;

	clearcode=1 << (startbits-1);
	endcode = clearcode + 1;

	codebits = startbits;

	Raster (9999, &bytecount, &bitcount, blockg,
		&codebits, &endcode, &blockcount, &cfw);
	Raster (clearcode, &bytecount, &bitcount, blockg,
		&codebits, &endcode, &blockcount, &cfw);

	codebits = startbits;
	codedstrings[0] = 255;

	for (ydot=0; ydot<mHeight; ydot++){
		for (xdot=0; xdot<mWidth; xdot++){
			color = (short) *MemoryBuffer++;
			color &= 0x00ff;
			teststring[0] = (unsigned char) ++lentest;
			teststring[lentest] = (unsigned char) color;
			if (lentest==1){
				lastentry = color;
				continue;
				}
			if (lentest==2) hashcode = 301 * ( teststring[1] + 1 );
			hashcode *= ( color + lentest );
			hashentry = ++hashcode % MAXENTRY;
			for (i=0; i<MAXENTRY; i++){
				if (++hashentry >= MAXENTRY) hashentry = 0;
				if (!memcmp( &codedstrings[strlocn[hashentry]],
					teststring, lentest+1)) break;
				if (!strlocn[hashentry]) i = MAXENTRY;
				}
			if (strlocn[hashentry] && lentest < MAXTEST - 3){
				lastentry = entrynum[hashentry];
				continue;
				}

			Raster (lastentry, &bytecount, &bitcount, blockg,
				&codebits, &endcode, &blockcount, &cfw);
			numentries++;

			if (!strlocn[hashentry]){
				entrynum[hashentry] = numentries+endcode;
				strlocn[hashentry] = nextentry;
				memcpy (&codedstrings[nextentry], teststring, lentest + 1);
				nextentry += lentest + 1;
				numrealentries++;
				}
			teststring[0] = 1;
			teststring[1] = (unsigned char) color;
			lentest = 1;
			lastentry = color;

			if (( numentries + endcode ) == ( 1 << codebits )) codebits++;
			if (numentries + endcode > 4093
				|| numrealentries > ( MAXENTRY * 2 ) / 3
				|| nextentry > MAXSTRING-MAXTEST - 3){
				Raster (lastentry, &bytecount, &bitcount, blockg,
					&codebits, &endcode, &blockcount, &cfw);
				Raster (clearcode, &bytecount, &bitcount, blockg,
					&codebits, &endcode, &blockcount, &cfw);
				numentries = 0;
				numrealentries = 0;
				nextentry = 1;
				lentest = 0;
				codebits = startbits;
				codedstrings[0] = 255;
				for (i=0; i<MAXENTRY; i++) strlocn[i] = 0;
				}
			}
		}

	// Write what's left before leaving.
	Raster (lastentry, &bytecount, &bitcount, blockg,
		&codebits, &endcode, &blockcount, &cfw);
	Raster (endcode, &bytecount, &bitcount, blockg,
		&codebits, &endcode, &blockcount, &cfw);

	// Write the image terminatory and close the file.
	i = 0;
	cfw.Write (&i, sizeof(char));
	cfw.Write (";", sizeof(char));
	cfw.Close ();

	ReturnValue = TRUE;

ExitGIFSave:
	// Delete the memory we allocated.
	if (codedstrings) delete [] codedstrings;
	if (teststring) delete [] teststring;
	if (strlocn) delete [] strlocn;
	if (entrynum) delete [] entrynum;
	if (blockg) delete [] blockg;

	// Delete the memory we used for retrieving the bitmap bits.
	if (hGlobal){
		::GlobalUnlock (hGlobal);
		::GlobalFree (hGlobal);
		}

	// Return indicating success.
	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// Get the next byte from the file.

short CGIF::GetByte (CBufferedFile *cfr)
{
	short c = 0;

	if (!cfr->Read (&c, sizeof(char))) return (-1);
	return (c);

}


///////////////////////////////////////////////////////////////////////////
// Initialize the expansion.

short CGIF::InitExp (short size)
{

	curr_size = size + 1;
	top_slot = 1 << curr_size;
	clear = 1 << size;
	ending = clear + 1;
	slot = newcodes = ending + 1;
	navail_bytes = nbits_left = 0;

	return (0);

}


///////////////////////////////////////////////////////////////////////////
// Get the next code.

short CGIF::GetNextCode (CBufferedFile *cfr)
{
	short i, x;
	unsigned long ret;

	if (!nbits_left){
		if (navail_bytes <= 0){

         /* Out of bytes in current block, so read next block */
			pbytes = byte_buff;
			if (( navail_bytes = GetByte( cfr ) ) < 0)
				return (navail_bytes);
			else if (navail_bytes){
				for (i=0; i< navail_bytes; ++i){
					if (( x = GetByte( cfr ) ) < 0) return(x);
					byte_buff[i] = (char) x;
					}
				}
			}
		b1 = *pbytes++;
		nbits_left = 8;
		--navail_bytes;
		}

	ret = b1 >> ( 8 - nbits_left );
	while( curr_size > nbits_left ){
		if (navail_bytes <= 0){

			/* Out of bytes in current block, so read next block */
			pbytes = byte_buff;
			if (( navail_bytes = GetByte( cfr ) ) < 0)
				return (navail_bytes);
			else if (navail_bytes){
				for (i=0; i<navail_bytes; ++i){
					if (( x = GetByte( cfr ) ) < 0) return (x);
					byte_buff[i] = (char) x;
					}
				}
			}
		b1 = *pbytes++;
		ret |= b1 << nbits_left;
		nbits_left += 8;
		--navail_bytes;
		}

	nbits_left -= curr_size;
	ret &= code_mask[curr_size];

	return((short)( ret ));

}


///////////////////////////////////////////////////////////////////////////
// Decode a GIF image.

short CGIF::Decoder (short linewidth, CBufferedFile *cfr)
{
	register unsigned char *sp, *bufptr;
	unsigned char *buf;
	register short code, fc, oc, bufcnt;
	short c, size, ret;

	// Initialize for decoding a new image.
	if (( size = GetByte( cfr ) ) < 0) return(size);
	if (size < 2 || 9 < size) return (-20);
	InitExp( size );

	// Initialize in case they forgot to put in a clear code.
	// (This shouldn't happen, but we'll try and decode it anyway.

	oc = fc = 0;
	buf = decoderline;

	// Set up the stack pointer and decode buffer pointer

	sp = dstack;
	bufptr = buf;
	bufcnt = linewidth;

	// This is the main loop.  For each code we get we pass through the
   // linked list of prefix codes, pushing the corresponding "character" for
   // each code onto the stack.  When the list reaches a single "character"
   // we push that on the stack too, and then start unstacking each
   // character for output in the correct order.  Special handling is
   // included for the clear code, and the whole thing ends when we get
   // an ending code.

	while (( c = GetNextCode (cfr) ) != ending){
		// If we had a file error, return without completing the decode.
		if (c < 0) return (0);

		// If the code is a clear code, reinitialize all necessary items.
		if (c == clear){
			curr_size = size + 1;
			slot = newcodes;
			top_slot = 1 << curr_size;

			while (( c = GetNextCode( cfr ) ) == clear);

			if (c == ending) break;

			// Finally, if the code is beyond the range of already set codes,
			// (This one had better NOT happen...  I have no idea what will
			// result from this, but I doubt it will look good...) then set it
			// to color zero.
			if (c >= slot) c = 0;

			oc = fc = c;

			// And let us not forget to put the char into the buffer... And
			// if, on the off chance, we were exactly one pixel from the end
			// of the line, we have to send the buffer to the OutLine()
			// routine.
			*bufptr++ = (char) c;
			if (--bufcnt == 0){
				if (( ret = OutLine (buf, linewidth) ) < 0) return (ret);
				bufptr = buf;
				bufcnt = linewidth;
				}
			}
		else{

			// In this case, it's not a clear code or an ending code, so
			// it must be a code code...  So we can now decode the code into
			// a stack of character codes. (Clear as mud, right?)
			code = c;

			// Here we go again with one of those off chances...  If, on the
			// off chance, the code we got is beyond the range of those already
			// set up (Another thing which had better NOT happen...) we trick
			// the decoder into thinking it actually got the last code read.
			// (Hmmn... I'm not sure why this works...  But it does...)
			if (code >= slot){
				if (code > slot) ++bad_code_count;
				code = oc;
				*sp++ = (char) fc;
				}

			// Here we scan back along the linked list of prefixes, pushing
			// helpless characters (ie. suffixes) onto the stack as we do so.
			while( code >= newcodes ){
				*sp++ = suffix[code];
				code = prefix[code];
				}

			// Push the last character on the stack, and set up the new
			// prefix and suffix, and if the required slot number is greater
			// than that allowed by the current bit size, increase the bit
			// size.  (NOTE - If we are all full, we *don't* save the new
			// suffix and prefix...  I'm not certain if this is correct...
			// it might be more proper to overwrite the last code.
			*sp++ = (char) code;
			if (slot < top_slot){
				suffix[slot] = (char) code;
				fc = code;
				prefix[slot++] = oc;
				oc = c;
				}
			if (slot >= top_slot)
				if (curr_size < 12){
					top_slot <<= 1;
					++curr_size;
					}

			// Now that we've pushed the decoded string (in reverse order)
			// onto the stack, lets pop it off and put it into our decode
			// buffer...  And when the decode buffer is full, write another
			// line.
			while( sp > dstack ){
				*bufptr++ = *( --sp );
				if (--bufcnt == 0){
					if (( ret = OutLine( buf, linewidth ) ) < 0) return (ret);
					bufptr = buf;
					bufcnt = linewidth;
					}
				}
			}
		}

	ret = 0;

	if (bufcnt != linewidth) ret = OutLine (buf, (linewidth - bufcnt));

	return (ret);

}


///////////////////////////////////////////////////////////////////////////
// Store a line of decoded bytes in the destination buffer.

short CGIF::OutLine (unsigned char *pixels, unsigned short linelength)
{
	unsigned short i;
	short row;

	row = rowtable[rowcount];
	for (i=0; i<linelength; i++) *mDBuffer++ = pixels[i];
	rowcount++;

	return (0);

}


short CGIF::Raster (
unsigned short code, short *bytecount,
short *bitcount, unsigned char *blockg,
short *codebits, short *endcode, unsigned char *blockcount,
CBufferedFile *cfw)
{
	unsigned short icode, i, j;

	if (code == 9999)
		{
		*bytecount=0;
		*bitcount=0;
		for (i=0; i<266; i++)
			blockg[i]=0;
		return (0);
		}
	icode=code<<*bitcount;
	blockg[*bytecount  ] |= (icode&255);
	blockg[*bytecount+1] |= ((icode>>8) & 255);
	icode=(code>>8)<<*bitcount;
	blockg[*bytecount+2] |= ((icode>>8) & 255);
	*bitcount+=*codebits;
	while (*bitcount >= 8)
		{
		*bitcount-= 8;
		*bytecount= *bytecount+1;
		}
	if (*bytecount > 250 || code == (unsigned short) *endcode)
		{
		if (code == (unsigned short) *endcode)
			while (*bitcount >0)
				{
				*bitcount -= 8;
				*bytecount= *bytecount+1;
				}
		i=*bytecount;
		*blockcount=(unsigned char) i;
		cfw->Write (blockcount, 1);
		cfw->Write (blockg, i);
		*bytecount=0;
		for (j=0; j<5; j++)
			blockg[j]=blockg[j+i];
		for (j=5; j<266; j++)
			blockg[j]=0;
		}

	return (0);

}


///////////////////////////////////////////////////////////////////////////
// This code reads the GIF header shorto the base class data.

BOOL CGIF::GetGIFHeader (void)
{

	CFile cf;

	if (!cf.Open (mFilename, CFile::modeRead)) return (FALSE);

	char Signature[10];

	// Read in six bytes and make sure we have a GIF header.
	cf.Read (Signature, 6);
	if (Signature[0] != 'G' || Signature[1] != 'I'
		|| Signature[2] != 'F'){
		cf.Close ();
		return (FALSE);
		}

	// See which version of GIF we have (87a or 89a)
	if (Signature[3] == '8' && Signature[4] == '7'
		&& Signature[5] == 'a') mGIFVersion = 0;
	else if (Signature[3] == '8' && Signature[4] == '9'
		&& Signature[5] == 'a') mGIFVersion = 1;
	else{
		cf.Close ();
		return (FALSE);
		}

	// Read in the screen width and height. This information
	// is never used by these routines.
	unsigned short i;
	cf.Read (&i, sizeof(short));
	cf.Read (&i, sizeof(short));

	// Read the information which describes attributes of the file.
	i = 0;
	cf.Read (&i, sizeof(char));
	short GlobalColorMapFollowsDescriptor;
	GlobalColorMapFollowsDescriptor = 0;
	if (i & 0x0080) GlobalColorMapFollowsDescriptor = 1;
	mBitPlanes = 1;
	mBitsPerPixel = (char) ( ( i & 0x0007 ) + 1 );
	cf.Read (&i, sizeof(short));

	// Seek past the palette.
	mNumberOfColors = (short) ( 1 << mBitsPerPixel );
	if (GlobalColorMapFollowsDescriptor){
		cf.Seek ((DWORD) mNumberOfColors * 3L + 13L, CFile::begin);
		}
	mBitsPerPixel = 8;
	
	// Read and skip extenstions, read the image, or find the
	// end marker.
	short done = 0;
	char next;
	while( !done ){
		cf.Read (&next, sizeof(char));
		switch( next ){
			// The end marker.
			case ';':
				done = 2;
				break;
			// An extension comes next.
			case '!':
				cf.Read (&next, sizeof(char));
				i = 0;
				unsigned short j;
				while( cf.Read (&i, sizeof(char)) && i ){
					for (j=0; j<i; j++) cf.Read (&next, sizeof(char));
					}
				break;
			// An image descriptor and image come next.
			case ',':
				cf.Read (&i, sizeof(short));
				cf.Read (&i, sizeof(short));
				cf.Read (&mWidth, sizeof(short));
				cf.Read (&mHeight, sizeof(short));
				i = 0;
				cf.Read (&i, sizeof(char));
				mInterlaced = 0;
				if (i & 0x0040) mInterlaced = 1;
				done = 1;
				mSeekTo = cf.GetPosition ();
				break;
			}
		}

	cf.Close ();

	mPrepared = 1;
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
	mBufferSize =
		(DWORD) mByteWidth * (DWORD) mBitPlanes * (DWORD) mHeight;

	return (TRUE);

}


///////////////////////////////////////////////////////////////////////////
// This code writes the GIF header data to the file.

void CGIF::WriteGIFHeader( CFile *cf )
{

	// Write the GIF signature.
	cf->Write ("GIF87a", 6);

	// Write the screen width and height.
	cf->Write (&mScreenWidth, sizeof(short));
	cf->Write (&mScreenHeight, sizeof(short));

	// Write the number of bits per pixel and the color table.
	unsigned short i;
	i = 128 | ( ( mBitsPerPixel - 1 ) << 4 ) | ( mBitsPerPixel - 1 );
	cf->Write (&i, sizeof(char));

	i = 0;
	cf->Write (&i, sizeof(short));

	cf->Write (mPaletteBuffer, mNumberOfColors * 3);

	// Indicate the start of an image descriptor.
	i = ',';
	cf->Write (&i, sizeof(char));

	// Write the image descriptor information.
	i = 0;
	cf->Write (&i, sizeof(short));
	cf->Write (&i, sizeof(short));

	cf->Write (&mWidth, sizeof(short));

	cf->Write (&mHeight, sizeof(short));

	i = 0;
	cf->Write (&i, sizeof(char));
	i = (unsigned short) mBitsPerPixel;
	cf->Write (&i, sizeof(char));

};


