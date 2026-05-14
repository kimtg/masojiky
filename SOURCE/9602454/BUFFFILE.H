// BUFFFILE.H

///////////////////////////////////////////////////////////////////////
// This class buffers file I/O.

#define BUFFERSIZE 15000

class CBufferedFile : public CFile
{
private:
	unsigned char *Buffer;
	short BytesInBuffer, BufferPointer;
	DWORD FileLength, CurrentPointer;
	unsigned short FileMode;
	
public:

	BOOL Open(
	const char *pszFileName,
	unsigned short nOpenFlags,
	CFileException *pError = NULL )
	{
		Buffer = NULL;
    	
		// If we open with modeRead or modeCreate | modeWrite,
		// we're going to need to buffer reads and writes.
		// Allocate BUFFERSIZE (5000) for this purpose.
    	if( nOpenFlags == modeRead
			|| nOpenFlags == ( modeCreate | modeWrite ) )
			Buffer = (unsigned char *) new unsigned char [BUFFERSIZE];

		FileMode = nOpenFlags;
	
		// Call the CFile::Open code.
		if( !CFile::Open( pszFileName, nOpenFlags, pError ) ){
			if( Buffer ) delete [] Buffer;
			Buffer = NULL;
			return( FALSE );
			}

		// If our buffer has been allocated, set the pointer to
		// zero to indicate the first byte to read or write will
		// be at zero, and the BytesInBuffer value to zero to
		// indicate there's nothing in the buffer right now.
		if( Buffer ){
			BytesInBuffer = BufferPointer = 0;
			if( nOpenFlags == modeRead ) FileLength = CFile::GetLength();
			else FileLength = 0L;
			CurrentPointer = 0L;
			}
		
		// Return with success.
		return( TRUE );

	}
	
	void Close( void )
	{

		// If a buffer has been allocated, we may have some
		// bytes we need to write to disk.
		if( Buffer ){
			if( ( FileMode & modeWrite ) && BytesInBuffer ){
				CFile::Write( Buffer, BytesInBuffer );
				}
			delete [] Buffer;
			Buffer = NULL;
			}

		CFile::Close();

	}

	LONG Seek( LONG lOff, unsigned short nFrom )
	{

		// All we need to do here before calling the CFile
		// code is set our variables.
		if( Buffer ){
			BytesInBuffer = 0;
			switch( nFrom ){
				case begin:
					CurrentPointer = 0L;
					break;
				case current:
					CurrentPointer += lOff;
					break;
				case end:
					CurrentPointer = FileLength;
					break;
				}
			}

		return( CFile::Seek( lOff, nFrom ) );

	}
	
	DWORD SeekToEnd( void )
	{

		BytesInBuffer = 0;
		CurrentPointer = FileLength;
		
		return( CFile::SeekToEnd() );

	}
	
	void SeekToBegin( void )
	{

		BytesInBuffer = 0;
		CurrentPointer = 0L;
		
		CFile::SeekToBegin();

	}
	
	unsigned short Read( void FAR *lpBuf, unsigned short nCount )
	{

		if( Buffer ){
			unsigned short BytesRead = 0;
			
			// We got a void, so we need to point an unsigned
			// char pointer to the buffer in order to get the data.
			unsigned char far *Transfer = (unsigned char far *) lpBuf;

			for( unsigned short i=0; i<nCount; i++ ){

				// If we have data in the buffer, go to buffer and get it.
				if( BytesInBuffer ){
					*Transfer++ = Buffer[BufferPointer++];
					BytesInBuffer--;
					BytesRead++;
					}

				// If there's no data in the buffer, read up to
				// 5000 bytes from disk and update BytesInBuffer
				else{
					DWORD BytesLeft = FileLength - CurrentPointer;
					if( BytesLeft >= BUFFERSIZE ){
						BytesRead += CFile::Read( Buffer, BUFFERSIZE );
						CurrentPointer += BUFFERSIZE;
						BytesInBuffer = BUFFERSIZE;
						BufferPointer = 0;
						}
					else{
						BytesRead += CFile::Read( Buffer, (short) BytesLeft );
						CurrentPointer += BytesLeft;
						BytesInBuffer = (short) BytesLeft;
						BufferPointer = 0;
						}
					// Now that we've read in the data, get the byte.
					*Transfer++ = Buffer[BufferPointer++];
					BytesInBuffer--;
					BytesRead++;
					}
				}

			return( BytesRead );

			}

		return( CFile::Read( lpBuf, nCount ) );

	}

	void Write( void FAR *lpBuf, unsigned short nCount )
	{

		if( Buffer ){
			
			unsigned char far *Transfer = (unsigned char far *) lpBuf;

			for( unsigned short i=0; i<nCount; i++ ){

				// If there are less than BUFFERSIZE (5000) bytes in
				// the buffer, just store the next byte in the buffer.
				if( BytesInBuffer < BUFFERSIZE ){
					Buffer[BufferPointer++] = *Transfer++;
					BytesInBuffer++;
					}

				// If there are BUFFERSIZE (5000) bytes in the buffer
				// it's time to write the data to disk before trying to
				// put another byte in the buffer.
				else{
					// Write the data.
					CFile::Write( Buffer, BUFFERSIZE );
					CurrentPointer += BUFFERSIZE;
					FileLength += BUFFERSIZE;
					BytesInBuffer = 0;
					BufferPointer = 0;

					// Now store the byte in the buffer.
					Buffer[BufferPointer++] = *Transfer++;
					BytesInBuffer++;
					}
				}

			return;

			}

		CFile::Write( lpBuf, nCount );

	}

};

