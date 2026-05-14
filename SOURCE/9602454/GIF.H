//// GIF.H

#include "bufffile.h"

#define N 8
#define MAXTEST   100
#define MAXSTRING 16000
#define MAXENTRY  4093
#define BAD_CODE_SIZE -20
#define MAX_CODES 4096

class CGIF : public CPics
{
private:

protected:

private:
	unsigned char *dstack;
	unsigned char *suffix;
	unsigned short *prefix;
	short *rowtable;
	unsigned char *decoderline;

	short curr_size;
	short clear;
	short ending;
	short newcodes;
	short top_slot;
	short slot;
	short navail_bytes;
	short nbits_left;
	unsigned char b1;
	unsigned char byte_buff[257*2];
	unsigned char *pbytes;
	short rowcount;
	short bad_code_count;
	
	short mInterlaced;
	unsigned char *mDBuffer;
	short mGIFVersion;
	long mSeekTo;

public:
	CGIF (char *Filename);

	virtual BOOL LoadPicture (CDC *pDC, short Flags = 0);
	virtual BOOL SavePicture (char *Filename = NULL, short PictureType = -1);

private:
	BOOL GetGIFPalette (void);
	BOOL GetGIFHeader (void);
	void WriteGIFHeader (CFile *);
	BOOL PrepareGIFPicture (char *);

	short GetByte (CBufferedFile *);
	short InitExp (short);
	short GetNextCode (CBufferedFile *);
	short Decoder (short, CBufferedFile *);
	short OutLine (unsigned char *, unsigned short);
	short Raster (unsigned short, short *,short *, unsigned char *,
		short *, short *, unsigned char *, CBufferedFile *);

};


