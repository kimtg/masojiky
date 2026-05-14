/**************************************************************

	nalfont.c

	NalFont main

	This V2, accesses global variables directly for speedup

				written by Park, ChangWook

**************************************************************/

#include	<Xm/Xm.h>
#include	<X11/Xlib.h>
#include	<stdio.h>
#include	"nalfunc.h"
#include	"nalfont.h"
#include	"font/naltang.font"
/************************************/

int		gnNalFontAlignment = XmALIGNMENT_BEGINNING;
Display*	gpNalFontDisplay;
Drawable*	gpNalFontDrawable;
PFontStruct	gpNalFontFont	= NaltangFont;
GC		gNalFontGC;
int		gnNalFontOriginX;
int		gnNalFontOriginY;
int		gnNalFontScale = 10;
char		sBufNalFont [1000];

/***************************************************************

	YDrawChar

	draws one character.
	returns font spacing in scaled coordinate

****************************************************************/
YDrawChar	(nChar, nX, nY)
int	nChar;
int	nX;
int	nY;
{
	YStroke (&gpNalFontFont [nChar]);

	return ( YGetCharWidth (nChar));
}

/***************************************************************

	YDrawString

	toplevel user's function.
	Parameters are the same as those of XDrawString

	The output form



		nX
		|
		|
	  ------+---------------------------------------+
	   ^	|  *******                                       
	   |	| *                                         
	   |	|*             *            *             
	   |	| *            *                          
	 scale	|  ******    *****   *  **  *  *  **    ***
	   |	|        *     *     * *    *  * *  *  *   *     
	   |	|         *    *     **     *  **    * *   *       
	   |	|        *     *     *      *  *     * *   *  
	   v	| *******       ***  *      *  *     *  ****  
	nY------+------------------------------------------*---+        
                                                           *  
                                                       *   *  
                                                        ***   
                                                              
                                                              
                                                              
                                                              
                                                              

****************************************************************/
YDrawString	(pDisplay, pDrawable, gc, nX, nY, sStr, nLength)
Display*	pDisplay;
Drawable*	pDrawable;
GC		gc;
int		nX;
int		nY;
char *		sStr;
int		nLength;
{

	int	nIndex, nAdvance;

	gpNalFontDisplay = pDisplay;
	gpNalFontDrawable = pDrawable;
	gNalFontGC = gc;
	gnNalFontOriginY = nY - gnNalFontScale;

	switch (gnNalFontAlignment)
	{
		case XmALIGNMENT_BEGINNING:
			YSetOriginX (nX);
			break;
		case XmALIGNMENT_CENTER:
			YSetOriginX (nX - YGetStringLength (sStr) / 2);
			break;
		case XmALIGNMENT_END:
			YSetOriginX (nX - YGetStringLength (sStr));
			break;
		default:
			fprintf (stderr, "Undefined alignment\n");
			YSetOriginX (nX);
	}
	for (nIndex = 0; nIndex < nLength; nIndex ++)
	{
		nAdvance = YDrawChar (sStr [nIndex],
					gnNalFontOriginX,
					gnNalFontOriginY);
#ifdef DEBUG_NALFONT
		sprintf (sBufNalFont, "NALFONT:'%c' at (%d,%d) scale %d adv %d\n",
				sStr[nIndex],
				gnNalFontOriginX,
				gnNalFontOriginY,
				gnNalFontScale,
				nAdvance);
		DebugOutput (sBufNalFont);
#endif
		gnNalFontOriginX += nAdvance;
	}
}

/***************************************************************

	YGetAlignment

	returns alignment status

****************************************************************/
int	YGetAlignment	()
{
	return (gnNalFontAlignment);
}

/***************************************************************

	YGetCharWidth

	returns character width, with respect to font and scale.

****************************************************************/
int	YGetCharWidth	(nChar)
int	nChar;
{
	PFontStruct	pFont;
	return (YGetScaledX (gpNalFontFont [nChar].nAdvance));
}

/***************************************************************

	YGetDisplay

	returns display pointer

****************************************************************/
Display*	YGetDisplay	()
{
	return (gpNalFontDisplay);
}

/***************************************************************

	YGetDrawable

	returns drawable pointer

****************************************************************/
Drawable*	YGetDrawable	()
{
	return (gpNalFontDrawable);
}

/***************************************************************

	YGetFont

	returns Font pointer

****************************************************************/
PFontStruct	YGetFont	()
{
	return (gpNalFontFont);
}

/***************************************************************

	YGetGC

	returns GC

****************************************************************/
GC	YGetGC	()
{
	return (gNalFontGC);
}

/***************************************************************

	YGetOriginX

	returns screen's X coordinate (upper left corner)
	for every character 

****************************************************************/
int	YGetOriginX	()
{
	return (gnNalFontOriginX);
}

/***************************************************************

	YGetOriginY

	returns screen's Y coordinate (upper left corner)
	for every character 

****************************************************************/
int	YGetOriginY	()
{
	return (gnNalFontOriginY);
}

/***************************************************************

	YGetScale

	returns scale

****************************************************************/
int	YGetScale	()
{
	return (gnNalFontScale);
}

/***************************************************************

	YGetScaledX

	convert x in font coordinate to scaled coordinate.

****************************************************************/
int	YGetScaledX	(nX)
int	nX;
{
	return ((nX * gnNalFontScale) / FONT_WIDTH);
}

/***************************************************************

	YGetScaledY

	convert Y in font coordinate to scaled coordinate.

****************************************************************/
int	YGetScaledY	(nY)
int	nY;
{
	return ((nY * gnNalFontScale) / FONT_HEIGHT);
}

/***************************************************************

	YGetStringLength

	returns string length, in pixel, with respect to scale.

****************************************************************/
int	YGetStringLength	(sStr)
char*	sStr;
{
	int	nLoop;
	int	nLength = 0;

	nLoop = 0;
	while (sStr[nLoop] != 0)
	{
		nLength += YGetCharWidth (sStr [nLoop]);
		nLoop ++;
	}
	return (nLength);
}

/***************************************************************

	YSetAlignment

	sets Alignment

	available alignment:

		XmALIGNMENT_BEGINNING
		XmALIGNMENT_CENTER
		XmALIGNMENT_END

	these alignments are the same as those of resources of
	MOTIF widget set.

	NalFont assumes that direction of all string is left to
	right.

****************************************************************/
YSetAlignment	(nAlignment)
int	nAlignment;
{
	if (	(nAlignment == XmALIGNMENT_BEGINNING) ||
		(nAlignment == XmALIGNMENT_CENTER) ||
		(nAlignment == XmALIGNMENT_END))
	{
		gnNalFontAlignment = nAlignment;
	}
	else
	{
		fprintf (stderr, "Warning: undefined alignment\n");
		gnNalFontAlignment = XmALIGNMENT_BEGINNING;
	}
}

/***************************************************************

	YSetDisplay

	sets display pointer

****************************************************************/
YSetDisplay	(pDisplay)
Display*	pDisplay;
{
	gpNalFontDisplay = pDisplay;
}

/***************************************************************

	YSetDrawable

	sets drawable pointer

****************************************************************/
YSetDrawable	(pDrawable)
Drawable*	pDrawable;
{
	gpNalFontDrawable = pDrawable;
}

/***************************************************************

	YSetFont

	selects Font

****************************************************************/
YSetFont	(pFont)
PFontStruct	pFont;
{
	gpNalFontFont = pFont;
}

/***************************************************************

	YSetGC

	sets GC

****************************************************************/
YSetGC	(gc)
GC	gc;
{
	gNalFontGC = gc;
}

/***************************************************************

	YSetOriginX

	sets Origin X point (upper-left corner of a character)
	in window coordinate.

****************************************************************/
YSetOriginX	(nX)
int	nX;
{
	gnNalFontOriginX = nX;
}

/***************************************************************

	YSetOriginY

	sets Origin Y point (upper-left corner of a character)
	in window coordinate.

****************************************************************/
YSetOriginY	(nY)
int	nY;
{
	gnNalFontOriginY = nY;
}

/***************************************************************

	YSetScale

	set font scale.

****************************************************************/
YSetScale	(nScale)
int	nScale;
{
	gnNalFontScale = nScale;
}

/***************************************************************

	YStroke

	stroke command processor.

****************************************************************/
YStroke	(pFont)
PFontStruct	pFont;
{
	int	nCount;
	int	nCommand;

	nCount = 0;
	nCommand = pFont -> pStroke [nCount].nCommand;

	/* Set boldness */

	XSetLineAttributes (YGetDisplay (), YGetGC (),
			YGetScale () / 8,
			LineSolid,
			CapRound,
			JoinRound);

/*
		line width
		line style
		cap style
		join style
*/

	while (nCommand != STROKE_END)
	{
		switch (nCommand)
		{
			case STROKE_ARC:
				YStrokeArc (&pFont -> pStroke[nCount]);
				break;
			case STROKE_LINE:
				YStrokeLine (&pFont -> pStroke[nCount]);
				break;
			default:
				fprintf (stderr, "NalFont unknown command\n");
				return (-1);
		}
		nCount ++;
		nCommand = pFont -> pStroke [nCount].nCommand;
	}
}

/***************************************************************

	YStrokeArc

	arc draw

	if nCommand is STROKE_ARC,

		nParam1 = left x
		nParam2 = upper y
		nParam3 = width
		nParam4 = height
		nParam5 = start angle
		nParam6 = end angle
		nParam7 = reserved
		nParam8 = reserved

****************************************************************/
YStrokeArc	(pStroke)
PStrokeStruct	pStroke;
{
	int	nLeft,
		nTop,
		nWidth,
		nHeight,
		nStartAngle,
		nEndAngle;

	/* all locals in this func are in window coordinate	*/
	/* let's convert	*/

	nLeft		= YGetScaledX (pStroke -> nParam1) + YGetOriginX ();
	nTop		= YGetScaledY (pStroke -> nParam2) + YGetOriginY ();
	nWidth		= YGetScaledX (pStroke -> nParam3);
	nHeight		= YGetScaledY (pStroke -> nParam4);
	nStartAngle	= pStroke -> nParam5;
	nEndAngle	= pStroke -> nParam6;

	XDrawArc (	gpNalFontDisplay,
			gpNalFontDrawable,
			gNalFontGC,
			nLeft,
			nTop,
			nWidth,
			nHeight,
			nStartAngle,
			nEndAngle);
}

/***************************************************************

	YStrokeLine

	Line draw

	if nCommand is STROKE_LINE,

		nParam1 = start x
		nParam2 = start y
		nParam3 = end x
		nParam4 = end y
		nParam5 = reserved
		nParam6 = reserved
		nParam7 = reserved
		nParam8 = reserved

****************************************************************/
YStrokeLine	(pStroke)
PStrokeStruct	pStroke;
{
	int	nStartX;
	int	nStartY;
	int	nEndX;
	int	nEndY;

	/* convert font coordinate to scaled coordinate, then
		convert it to window coordinate	*/

	nStartX	= YGetScaledX (pStroke -> nParam1) + gnNalFontOriginX;
	nStartY	= YGetScaledY (pStroke -> nParam2) + gnNalFontOriginY;
	nEndX	= YGetScaledX (pStroke -> nParam3) + gnNalFontOriginX;
	nEndY	= YGetScaledY (pStroke -> nParam4) + gnNalFontOriginY;

	XDrawLine (	gpNalFontDisplay,
			gpNalFontDrawable,
			gNalFontGC,
			nStartX,
			nStartY,
			nEndX,
			nEndY );
}

/*
Last modified
93.7.
93.8.
*/
