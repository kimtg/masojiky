/****************************************************************

	naltest.c

	NalFont example program

				written by Park, ChangWook

****************************************************************/

#include	<Xm/Xm.h>
#include	<Xm/DrawingA.h>
#include	<Xm/Form.h>
#include	<X11/Xlib.h>
#include	<stdlib.h>

#include	"nalfont.h"

/************************************/
Widget	gwTopLevel;
XtAppContext	xContext;

Widget	wForm;
Widget	wDrawingArea;

Dimension	nWidth, nHeight;
GC		gcNormal;
GC		gcStamp;

char	sTitle[] = "NalFont Test Example";
char	sOutput[1000] = "Nalfont ABCabc123";

char	sVSYN[] = "\1";


/***************************************************************

        ColorGet

***************************************************************/
Pixel   ColorGet (sColor)
char*   sColor;
{
    Colormap    cmap;
    XColor      c0, c1;

    cmap = XDefaultColormap ( XtDisplay ( gwTopLevel ), 0 ) ;
    XAllocNamedColor ( XtDisplay ( gwTopLevel ), cmap, sColor, &c0, &c1 );
    return (c1.pixel);
}

/***************************************************************

	ExposeCB

***************************************************************/
ExposeCB ( wDA, client_data, call_data)
Widget	wDA;
XtPointer	client_data;
XmAnyCallbackStruct*	call_data;
{
	int	nLoop, nOffsetY;
	int	nOffsetX;

	/*
	To setup Nalfont, first printing should be printed on
	VISIBLE area. The following line ensures this, without
	giving side effects
	*/

	YDrawString (XtDisplay (wDA), XtWindow (wDA), gcNormal,
			0, 0,
			"", 0);

	nOffsetY = 10;
	for (nLoop = 0; nLoop < 8; nLoop ++)
	{
		nOffsetX = 10;	/* Left margin */
		YSetScale (nLoop * nLoop * nLoop);
		nOffsetY += YGetScale () + 30;	/* 30 = line spacing */
		YDrawString (XtDisplay (wDA), XtWindow (wDA), gcNormal,
				nOffsetX, nOffsetY,
				sOutput, strlen (sOutput));
		nOffsetX += YGetStringLength (sOutput);
		YDrawString (XtDisplay (wDA), XtWindow (wDA), gcStamp,
				nOffsetX, nOffsetY,
				sVSYN, strlen (sVSYN));
	}
}
	
/***************************************************************

	ResizeCB

***************************************************************/
ResizeCB ( wDA, client_data, call_data)
Widget	wDA;
XtPointer	client_data;
XtPointer	call_data;
{
	Arg	arg [30];
	int	n;

	n = 0;
	XtSetArg (arg[n], XmNheight, &nHeight);			n++;
	XtSetArg (arg[n], XmNwidth, &nWidth);			n++;
	XtGetValues (wDA, arg, n);
	if (XtIsRealized (wDA))
	{
		XClearArea (XtDisplay (wDA), XtWindow (wDA), 0,0,0,0, True);
	}
}

/***************************************************************

	SetupGC

***************************************************************/
SetupGC ()
{
	int	nForeground, nBackground;
	XGCValues	xVal;
	Arg	arg[10];
	int	n;

	n = 0;
	XtSetArg (arg[n], XmNforeground, &nForeground);		n++;
	XtSetArg (arg[n], XmNbackground, &nBackground);		n++;
	XtGetValues (wDrawingArea, arg, n);

	xVal.foreground = ColorGet ("black");
	xVal.background = nBackground;

	gcNormal = XtGetGC (wDrawingArea,
			GCForeground |
			GCBackground,
			&xVal);

	xVal.foreground = ColorGet ("red");

	gcStamp = XtGetGC (wDrawingArea,
			GCForeground |
			GCBackground,
			&xVal);
}

/***************************************************************

	WindowCreate

***************************************************************/
WindowCreate ( wParent )
Widget	wParent;
{
	Arg	arg [30];
	int	n;
	
	n = 0;
	wForm = XmCreateForm (wParent, "NTFORM", arg, n);
	XtManageChild (wForm);

	n = 0;
	XtSetArg (arg[n], XmNtopAttachment, XmATTACH_FORM);	n++;
	XtSetArg (arg[n], XmNbottomAttachment, XmATTACH_FORM);	n++;
	XtSetArg (arg[n], XmNrightAttachment, XmATTACH_FORM);	n++;
	XtSetArg (arg[n], XmNleftAttachment, XmATTACH_FORM);	n++;
	wDrawingArea = XmCreateDrawingArea (wForm, "NTDA", arg, n);
	XtAddCallback (wDrawingArea, XmNexposeCallback,
			ExposeCB, NULL);
	XtAddCallback (wDrawingArea, XmNresizeCallback,
			ResizeCB, NULL);

	XtManageChild (wDrawingArea);

	SetupGC ();
}

/*****************************************************************

	main

*****************************************************************/
main (nArg, pArg)
int	nArg;
char*	pArg[];
{
	Arg	arg [30];
	int	n;
	Pixmap	pixmap;

	gwTopLevel = XtAppInitialize (	&xContext,
					"",
					NULL,
					0,
					&nArg,
					pArg,
					NULL,
					NULL,
					0);
	n = 0;
	XtSetArg (arg[n], XmNheight, 400);		n++;
	XtSetArg (arg[n], XmNwidth, 600);		n++;
	XtSetArg (arg[n], XmNtitle, sTitle);		n++;
	XtSetValues (gwTopLevel, arg, n);

	WindowCreate	(gwTopLevel);

	XtRealizeWidget (gwTopLevel);
/*
	printf ("string:");
	gets (sOutput);
*/
/*
	sOutput [strlen (sOutput) + 1] = 0;
	sOutput [strlen (sOutput)] = 1;
*/
	XtAppMainLoop	(xContext);
}
/*
Last modified
93.7.
*/
