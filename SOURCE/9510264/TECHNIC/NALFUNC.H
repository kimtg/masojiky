/**************************************************************************

	nalfunc.h

	Naltang's scalable font header include for internal use only.
	You do not need to include this file to use NalFont

						written by Park ChangWook

***************************************************************************/

#ifndef	__NALFUNC_H_
#define	__NALFUNC_H_

#include <X11/Xlib.h>

#define	STROKE_ARC		100
#define	STROKE_END		STROKE_ARC + 1
#define	STROKE_LINE		STROKE_END + 1

#define	FONT_HEIGHT		128	/* this is standard.	*/
#define	FONT_WIDTH		128	/* but can be changed	*/

#define	MAX_STROKE_PER_CHAR	20

/*	Warning

	Some characters are taller than height, others are not.
	Some characters are narrower than width, others are not.

*/

typedef struct tagStrokeStruct *	PStrokeStruct;
typedef struct tagStrokeStruct
{
	int	nCommand;
	int	nParam1;
	int	nParam2;
	int	nParam3;
	int	nParam4;
	int	nParam5;
	int	nParam6;
	int	nParam7;
	int	nParam8;
}  StrokeStruct;

typedef struct tagFontStruct *		PFontStruct;
typedef struct tagFontStruct
{
	char		cChar;
	int		nWidth;
	int		nHeight;
	int		nAdvance;
	StrokeStruct	pStroke [MAX_STROKE_PER_CHAR];
}  FontStruct;

/*
	if nCommand is STROKE_ARC,

		nParam1 = left x
		nParam2 = upper y
		nParam3 = width
		nParam4 = height
		nParam5 = start angle
		nParam6 = end angle
		nParam7 = reserved
		nParam8 = reserved

	if nCommand is STROKE_LINE,

		nParam1 = start x
		nParam2 = start y
		nParam3 = end x
		nParam4 = end y
		nParam5 = reserved
		nParam6 = reserved
		nParam7 = reserved
		nParam8 = reserved

	if nCommand is STROKE_END, terminates strokes.
	
*/


extern	int		YDrawChar	();

extern	Display*	YGetDisplay	();
extern	Drawable*	YGetDrawable	();
extern	PFontStruct	YGetFont	();
extern	GC		YGetGC		();

extern	int		YGetOriginX	();
extern	int		YGetOriginY	();

extern	int		YGetScaledX	();
extern	int		YGetScaledY	();

extern			YSetDisplay	();
extern			YSetDrawable	();
extern			YSetFont	();
extern			YSetGC		();

extern			YSetOriginX	();
extern			YSetOriginY	();

extern			YStroke		();
extern			YStrokeArc	();
extern			YStrokeLine	();


#endif
/*
Last modified
93.7.
*/
