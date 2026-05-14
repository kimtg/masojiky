/**********************************************************************

	nalfont.h

	Naltang's scalable font header

	You should include this header to use NalFont

					written by Park ChangWook

**********************************************************************/

#ifndef	__NALFONT_H_
#define	__NALFONT_H_

#include <X11/Xlib.h>

extern	int		YGetScale	();
extern			YSetScale	();

extern	int		YGetAlignment	();
extern			YSetAlignment	();

extern	int		YGetStringLength();

extern			YDrawString	();

#endif
/*
Last modified
93.7.
*/
