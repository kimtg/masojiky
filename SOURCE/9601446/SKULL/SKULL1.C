/**************************************************************/
/* SKULL1.C                                                   */
/**************************************************************/

/* ·¡ Ïa¡‹aœ‘· ÄñÌa·©·i ¶áÐ¬á“e REND386 4.01¤á¸å·¡ Ï©¶aÐa”a */

#include <stdio.h>
#include <stdlib.h>
#include <dos.h>
#include <math.h>
#include <string.h>

/* ˆbÑA”áÑÁ·© a”a ´|µA¬á ´å‹s–E œa·¡§aœáŸ¡µA Ï©¶aÐe ¶w·¡ —i´á·¶”a. */
#include "..\rend386\rend386.h"
#include "..\rend386\intmath.h"
#include "..\rend386\plg.h"
#include "..\rend386\segio.h"
#include "..\rend386\segasupp.h"
#include "..\rend386\splits.h"
#include "..\rend386\pointer.h"
#include "..\rend386\tasks.h"
#include "..\rend386\cursor.h"
#include "..\rend386\userint.h"


#define to_rad(a) ((a) * 3.14159262 / 180.0)
#define sine(x)   sin(to_rad(x/65536L))
#define cosine(x) cos(to_rad(x/65536L))

/* ¬a¶w¸a Ç¡ ¸÷· */
#define HOME      0x4700
#define END       0x4F00
#define PGUP      0x4900
#define PGDN      0x5100
#define LEFT      0x4B00
#define RIGHT     0x4D00
#define UP        0x4800
#define DOWN      0x5000
#define SHLEFT    0x4B01
#define SHRIGHT   0x4D01
#define SHUP      0x4801
#define SHDOWN    0x5001
#define SHPGUP    0x4901
#define SHPGDN    0x5101
#define CTRLLEFT  0x7300
#define CTRLRIGHT 0x7400
#define CTRLHOME  0x7700
#define CTRLEND   0x7500
#define CTRLPGUP  0x8400
#define CTRLPGDN  0x7600
#define ESC       0x001B


extern unsigned _stklen = 12000;

/* ¸åµb¥e® */
/* º¡ ¬a¶w–E µ¡§a¹BËa Ÿ¡¯aËa 
   ¬a¶w–E ÑÁ·© :  keyboard, world, cursors
*/
OBJLIST   *objlist;

/* ·³ÁAµw¬w·i ¶áÐe Á¡‹¡ˆt 
   ¬a¶w–E ÑÁ·© :  keyboard, world, render
*/
STEREO          default_stereo = {800,250,320,50,1000000, 1*65536L};

/* ”a·q¥e®“e —¡¯aÏiA·¡–A“e µw¬w· ¬wÈŸi aÈa…”a.
   ¬å´å–E ‰µ : render.c
   ¬a¶w–E ÑÁ·© : keyboard, gloveptr, world, render
*/
int               stereo_type = MONOSCOPIC;

/* ”a·q¥e®“e ÑÁ¡e· Á¡‹¡¯¡¸b¶áÃ¡· —¡Í©Ëaˆt·i ¬å´åÐa“e•A ¬a¶w–E”a.
   ¬a¶w–E ÑÁ·© : keyboard, world
*/

VIEW default_view = {
		4500,160,-7500, /* ex,ey,ez */
		0,0,0, /* pan,tilt,roll */
		4*65536L, /* zoom */
		1000,15000,-5000, /* lx,ly,lz */
		0,63, /* point, ambient */
		0,319,0,200, /* left,right,top,bottom */
		1,100000, /* hither, yon */
		1/1.25*65536L, /* aspect ratio */
		0, /* flags */
		0,0, /* no offset */
		0 /* no flip */
}; /* don't init. matrix */


/* ”a·q Í¡·¥Èá“e Á¡‹¡ ¯¡´¡(default view)· ¶áÃ¡Ÿi Í¡·¥Ë·Ðº…”a.
   ¬a¶w–E ÑÁ·© : keyboard, world, render
*/
VIEW      *current_view = &default_view;

/* ·¡ Í¡·¥Èá“e Ïa¡‹aœ‘µA ¬a¶w–I Àa”e ËaŸ¡(split tree)· Á¡‹¡ˆt·¡”a.
   ¬a¶w–E ÑÁ·© : keyboard, world, render, cursors, hdmanip
*/
SPLIT           *split_tree = NULL;

/* ·¡ ¥e®“e ÌaAËaŸi ¸á¸wÐa“e•A ³a·¥”a.
   ¬a¶w–E ÑÁ·© : world
*/
unsigned char       palette[256*3];

/* ·¡ Í¡·¥Èá“e  éË¡ ÉA¯aÇ·· Á¡‹¡ˆt·¡”a.
   ¬a¶w–E ÑÁ·© : world
*/
TASK            *tasklist = NULL;

/* ·¡ Í¡·¥Èá“e Ñe¸ ¬a¶w–I §¡—¡µ¡—aœa·¡¤áŸi ”až“e•AµA ³a·¥”a.
   ¬a¶w–E ÑÁ·© : main program
*/
void             *v_driver_pointer = NULL;

/* ·¡ ¥e®“e ÄåÏ¡‰aÑÁ·©·¡a ¶©—aÑÁ·©· ¡—aÌ¯a(loadpath)Ÿi ¸á¸wÐa“e•A ¬a¶wÐe”a.
   ¬a¶w–E ÑÁ·© : world
*/
char              loadpath[100] = "";

/* ·¡ ¥e®“e ¡—aÌ¯a(loadpath)Ÿi Í¡ÐqÐa“e ·±¯¡ÑÁ·©‘A·±·i ¸á¸wÐa“e•A ¬a¶w–E”a.
   ¬a¶w–E ÑÁ·© : main program
*/
static char  tempname[100];


char              framefname[100];

/* ¶A¦ Ðq® ¬å´å */
extern void         *screen_data();

/* ”a·q¥e®“e Ñe¸ ¯aÇaŸ¥· ¸÷¥¡Ÿi ¸á¸wÐa“e•A ¬a¶w–E”a.
   ¬a¶w–E ÑÁ·© : gloveptr, mouseptr, render, userint
*/
extern struct        Screeninfo *screeninfo;

/* ”a·q ¥e®“e ¬a¶w¸a·¥ÈáÍA·¡¯aÑÁ·©µA ¬a¶w–E”a.
*/
PDRIVER  *menu_device = NULL;

/* ”a·q¥e®“e Ìa¶¡‹iœá§a· ÄåÏ¡‰a­AË·µA ¬a¶w–E”a.
   pointer device, translation and rotation.
   Files used: world
*/
float             gpdo_x = 1, gpdo_y = 1, gpdo_z = 2,
				gpdo_rx = 1, gpdo_ry = 1, gpdo_rz = 1;

/* ·¡ ¥e®—i·e ÑA—aËaœ‚Äá ¸wÃ¡· Á¡‹¡ ­AË·µA ¬a¶w–A´á ¡¢· ¶áÃ¡, ¡ÉA·¡­e·i 
   Ãb¸÷Ða“e•A ¬a¶w–E”a.
*/
float             hdo_x = 0, hdo_y = 0, hdo_z = 0; /* relative pos'n to neck */
float             hdo_rx = 0, hdo_ry = 0, hdo_rz = 0;

/* ”a·q ¥e®—i·e ¶©—aÑÁ·©µA¬á STEREOLEFT ¡ww· ÄåÏ¡‰a­AË·µA ¬a¶w–E”a.
   ¸a­AÐe ˆõ·e world.doc ·i ¬iÍa¥© ˆõ
   ¬a¶w–E ÑÁ·© : world keyboard
*/
int               sl_xflip = 0, sl_xoff = 0;
long              sl_left = -1, sl_top, sl_right, sl_bottom;

/* ·¡ ¥e®—i·e ¶©—aÑÁ·©µA¬á STEREORIGHT ¡ww· ÄåÏ¡‰a­AË·µA ¬a¶w–E”a.
   ¸a­AÐe ˆõ·e world.doc ·i ¬iÍa¥© ˆõ
   ¬a¶w–E ÑÁ·© : world keyboard
*/
int               sr_xflip = 0, sr_xoff = 0;
long              sr_left = -1, sr_top, sr_right, sr_bottom;

/* ·¡ ¥e®—i·e STEREOLEFT, STEREORIGHT¡ww· ¡ÉA·¡­eµA ‰ÅÐe 
   ÄåÏ¡‰a ­AË·µA ¬a¶w–E”a.
   ¸a­AÐe ˆõ·e world.doc ·i ¬iÍa¥© ˆõ
   ¬a¶w–E ÑÁ·© : world keyboard.
*/
float             sl_xrot = 0, sr_xrot = 0;

/* ·¡ ¥e®—i·e ‹iœá§aˆa ¬a¶w–A“eˆa ´a“¥ˆaŸi aÈaº…”a.
   0 = ¬a¶wÐa»¡ ´g·q
   ¬a¶w–E ÑÁ·© : cursors hdmanip
*/
int               use_glove = 0;

/* ”a·q ¥e®“e ÑA—aËaœÄáˆa ¬a¶w–A“eˆa ´a“¥ˆaŸi aÈaº…”a.
   0 = ¬a¶wÐa»¡ ´g·q 
   ¬a¶w–E ÑÁ·© : render
*/
int               use_ht = 0;

/* ”a·q ¥e®“e VGAµA¬á »¡¶¥–A“e —A´é¡¡—a HMD —¡¯aÏiA·¡ 
   ¯¡¯aÉQ·¡ ¬a¶w–A“eˆa ´a“¥ˆa aÈaº…”a.
   0 = ¬a¶wÐa»¡ ´g·q
   ¬a¶w–E ÑÁ·© : render
*/
int               use_wide = 0;

/* ”a·q ¥e®“e ¡¡‘¡Ça± ¯¡¯aÉQ·¡ ¬a¶w–A“eˆa ´a“¥ˆaŸi 
   aÈaº…”a.
   0 = ¬a¶w–A»¡ ´g·q
   ¬a¶w–E ÑÁ·© : render
*/
int               use_BW = 0;

/* ”a·q ¥e®“e  e´¢ Sega· 3D glassesœa“e ­aÈá‹iœ¯aŸi ¬a¶wÐaµa
   —¡¯aÏiA·¡ˆa ¬á¡ ¯a¶áÃ¡ –A“e ‰w¶ 1¡ –…”a.
   ¬a¶w–E ÑÁ·© : render
*/
int               swap_eyes = 0;

/* ”a·q ¥e®“e fancy backgroundŸi —¡¯aÏiA·¡Ða‹¡ ¶áÐ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : keyboard render
*/
int               fancy_background = 0;

/* ”a·q ¥e®“e ¯aÇaŸ¥· ´aœ½¢µA ¤e¬aÐa“e Î‰¸w·i ‹aaº‹¡ ¶áÐ 
   ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : keybaord render
*/
int               reflection_pool = 0;

/* ”a·q ¥e®“e ¬a¶w¸aˆa —¡¯aÏiA·¡ Ð´¡Ði ¡‰¡· ·A¢µA ·Ð ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : render
*/
int               have_logo = 0;

/* ”a·q¥e®“e —¡¯aÏiA·¡Ð´¡Ði ¡‰¡ˆa ·¶·i˜ —¡¯aÏiA·¡Ÿi
   ®Ð—Ða‹¡ ¶áÐ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : render keyboard
*/
int               show_logo = 0;

/* ”a·q¥e®“e Ñe¸· ¶áÃ¡Ÿi ¯aÇaŸ¥µA Îa¯¡Ða‹¡¶áÐ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : render keyboard
*/
int               show_location = 0;

/* ”a·q¥e®“e Ñe¸· 3D ÄñÌa¯aŸi Îa¯¡Ða‹¡¶áÐ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : render keyboard
*/
int               show_compass = 0;

/* ”a·q¥e®“e Ñe¸· Á¡”w ÏaA·± §¡·I·i Îa¯¡Ða‹¡ ¶áÐ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : render keyboard
*/
int               show_framerate = 0;

/* ”a·q¥e®“e ˆb ÏaA·± a”a ¯aÇaŸ¥·i ÒA®á¯¡Åaº‹¡ ¶áÐ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : render world keyboard
*/
int               do_screen_clear = 1;

/* ”a·q¥e®“e "frame"·i ‹aaº‹¡ ¶áÐ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : world render
*/
int               use_frame = 0;

/* ”a·q¥e®—i·e "frame"· ¶áÃ¡Ÿi ¸÷·Ðº…”a.
   ¬a¶w–E ÑÁ·© : world render
*/
int               frame_x = 0, frame_y = 0, frame_w = 320, frame_h = 200;

/* ”a·q¥e®“e ¬a¶wÐi —¡¯aÏiA·¡· ¡¡—aŸi  xÂ´á º“e•A ¬a¶wÐe”a.
   ¬a¶w–E ÑÁ·© : render world
*/
int              vdmode = 0x14;

/* ”a·q¥e®“e Ñe¸· ¯¡´¡Ÿi ¸ÄñÏAË·Ði Ï©¶aˆa ·¶·i˜ 1¡ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : world keyboard
*/
int               review = 1;

/* ”a·q¥e®“e  e´¢ ¬a¶w¸aˆa ÑÁ¡e·i ¸Š¬÷Ða‰¡¸a Ðe”a¡e 1¡ ­AË·Ðaµa´¡ Ðe”a.
   ¬a¶w–E ÑÁ·© : keyboard world colormap render rendrep
*/
int               reframe = 0;


/* ”a·q ¥e®“e ¬a¶w¸aˆa 'shift' Ç¡Ÿi ¬a¶wÐa“eˆa· µa¦Ÿi ­AË·Ðº…”a.
   ¬a¶w–E ÑÁ·© : main program keyboard
*/
int               shifted = 0;

/* ”a·q ¥e®“e Ñe¸ ¬a¶wÐa“e §¡º´é ÍA·¡»¡Ÿi ¸s´aº“e•A ¬a¶w–E”a.
   ¬a¶w–E ÑÁ·© : render userint
*/
int              v_page = 0;

/* ”a·q ¥e®“e ‹iœá§aŸi ¬a¶wÐi ® ·¶“eˆa· µa¦Ÿi ­AË·Ðº…”a.
   ¬a¶w–E ÑÁ·© : world cursors
*/
int               have_glove = 0;

/* ”a·q¥e®“e Í¡·¥Èá —¡¤a·¡¯a· ¬a¶wˆa“w µa¦Ÿi ­AË·Ðº…”a.
   ¬a¶w–E ÑÁ·© : world cursors
*/
int               have_ptr = 0;

/* ”a·q¥e®“e ¬a¶w¸aˆa  a¶¯a ¹¡¸b·i Ði ® ·¶“e ¬wÈ·¥»¡Ÿi ­AË·Ðº…”a.
   ¬a¶w–E ÑÁ·© : keyboard
*/
int               manip_2D_avail = 0;

/* ”a·q¥e®“e º ®Ð—žÏaŸi ®Ð—Ða•¡¢ ­AË·Ðº…”a.
   ¬a¶w–E ÑÁ·© : main
*/
int             execution = 1;

/* ”a·q¥e®“e ¯aÇaŸ¥ ¸Š¬÷·¡ Ï©¶aÐeˆa· µa¦Ÿi ­AË·Ðº…”a.
   ¬a¶w–E ÑÁ·© : keyboard anim world cursors render hdmanip
*/
int              redraw = 1;

/* ”a·q¥e®“e ®Íw¬å·¡ ‹aa¹a´¡ e Ða“eˆa· µa¦Ÿi ­AË·Ðº…”a.
   ¬a¶w–E ÑÁ·© : keyboard render colormap
*/
int              do_horizon = 1;

/* ”a·q ¥e®Ã¡“e ¶©—aÑÁ·©·i É·Ð ´á—¡¬áa ¸÷·–I ® ·¶‹¡˜¢…µA Ï©¶a´ô”a.
   do_horizon ¥e®ˆa 1¡ ­AË·–A´ö·i ˜, ¯aÇaŸ¥·¡ ÇiŸ¡´á –E Ò ®Íw¬å
   ¶õ¦¦…·a¡ Ã©Ð»¡“e ¦¦…·¡”a.
   ¬a¶w–E ÑÁ·© : world render colormap
*/
extern            sky_color;

/* ”a·q ¥e®Ã¡“e ¶©—aÑÁ·©·i É·Ð ´á—¡¬áa ¸÷·–I ® ·¶‹¡˜¢…µA Ï©¶a´ô”a.
   do_horizon ¥e®ˆa 1¡ ­AË·–A´ö·i ˜, ¯aÇaŸ¥·¡ ÇiŸ¡´á –E Ò ®Íw¬å
   ´aœ¦¦…·a¡ Ã©Ð»¡“e ¦¦…·¡”a.
   ¬a¶w–E ÑÁ·© : world render colormap
*/
extern            ground_color;

/* ”a·q ¥e®Ã¡“e ¶©—aÑÁ·©·i É·Ð ´á—¡¬áa ¸÷·–I ® ·¶‹¡˜¢…µA Ï©¶a´ô”a.
   do_horizon ¥e®ˆa 0·a¡ ­AË·–A´ö·i ˜, ¯aÇaŸ¥·¡ ÇiŸ¡´á –E Ò ÑÁ¡e¸åÁAµA
   Ã©·i Ðº…”a.
   ¬a¶w–E ÑÁ·© : world render colormap
*/
extern int      screen_clear_color;


/* ”a·q ¥e®“e ÂA‰¡¡ ˆa“wÐe Äiœa· ®•¸aŸi ˆa»¥”a.
   ¬a¶w–E ÑÁ·© : render colormap
*/
extern            highest_color;

/* ”a·q ¥e®“e ÌiAËaˆa ¡—a–A»¡ ´g´v·i ‰w¶µE 0
   ¡—a–E ‰w¶µE 1¡ ­AË·–E”a.
   ¬a¶w–E ÑÁ·© : world
*/
int               npalette = 0;

/* ”a·q ¥e®“e Ñe¸· ­aÈá‹iœ¯a —aœa·¡¤á· ·¡Ÿq·i ˆa»¥”a.
   ¬a¶w–E ÑÁ·© : world
*/
char              swdname[40] = "sega";

/* ”a·q ¥e®“e Ñe¸ ‹iœá§a Í¡·¥Èá· ·¡Ÿq·i ˆa»¥”a.
   ¬a¶w–E ÑÁ·© : world
*/
char              gpdname[40] = "pglove";

/* ”a·q ¥e®“e Ñe¸ ÑA—a ËaœÄá —aœa·¡¤á· ·¡Ÿq·i ˆa»¥”a.
   ¬a¶w–E ÑÁ·© : world
*/
char              hdname[40] = "none";

/* ”a·q ¥e®“e ‹iœá§aÍ¡·¥Èá¡ •·¸bÐa“e Ï¡‰aÑÁ·©· ·¡Ÿq·i ˆa»¥”a.
   ¬a¶w–E ÑÁ·© : world
*/
char              gpcursor[40] = "handsm.fig";

/* ”a·q ¥e®“e Ñe¸ §¡—¡µ¡—aœa·¡¤á· ·¡Ÿq·i ˆa»¥”a.
   ¬a¶w–E ÑÁ·© : main program and world
*/
char            vdname[40] = "vd256.rvd";

/* ”a·q ¥e®“e Ñe¸·  a¶¯a—aœa·¡¤á· ·¡Ÿq·i ˆa»¥”a.
   ¬a¶w–E ÑÁ·© : world
*/
char            mdname[40] = "mouse";

int head_device = 0;

long ROT_SIZE = 5;
int  MOVE_SIZE = 150;

/* µa‹¡¬á¦Èá“e Ðq® ¦¦…·a¡ ©a” Ðq® ·¡£a¡ ¬—œ¢–E ¦¦…•¡ ¬w”wÓ¡ ’…µA ›a·¥”a */

void refresh_display(){

  fast_view_factors ( current_view );
  screen_refresh ( current_view );
}


void prprint(int x,int y, int color, char *t)
{
		int bk = (color>8) ? 0 : 15;

		printxyr(x,y,bk,t,0);
		printxyr(x+1,y+1,color,t,0);
}



int resize_viewport(void)
{
}

int save_pcx_file(void)
{
}


int screendump(void) /* alt-F10 */
{
}

int status_on_screen(void)
{
}

/* Ç¡ ·³b·i ¤h“e Ðq® */
unsigned getkey(){
  unsigned c;
  union REGS regs;

  regs.h.ah = 2;

  int86(0x16, &regs,&regs );
  shifted = (regs.h.al & 3);

  if ((c=bioskey (0)) & 0xff) c &= 0xff;
  else if ( shifted ) c |= 1;
  return c;
}



/**************************************************************************
  ”a·q Ðq®“e 'name'·¡ "\\"·¡ ´a“¥ ‰w¶µÁ "/"·¡ ´a“¥‰w¶µÁ §¡´á·¶»¡ ´g·e‰w¶· 
  ­Aˆa»¡ ¹¡ˆå·i ÐqA  e¹¢Ði ‰w¶µA '¡—aÌ³a(loadpath)'Ÿi µe‰i¯¡Åaº“e•A ¬a¶w–E
  ”a. ”a·qÑÁ·©µA ·Ð ¬a¶w–E”a : world.c.
**************************************************************************/
char *fix_fname(char *name)
{

		if (loadpath[0] && !strchr(name, '\\') && !strchr(name, '/'))
				sprintf(tempname, "%s\\%s", loadpath, name);
		else
				strcpy(tempname, name);
		return tempname;
}


/**************************************************************************
  ”a·qÐq®“e ¬a¶w¸aˆa ‹aœÏ¢Ïa¡‹aœ‘·i ¹·žaÐi˜ ®Ð—–E”a.
  ‹aœÏ¢¯¡¯aÉQ·i ¹·ža¯¡Åaº¡a, E”áŸ·Ïa¡‹aœ‘µA¬á ¨a¹aaµ¡‰A Ðe Ò Ïa¡‹aœ‘µA¬á
  ¨a¹aaµ¡‰A –E”a.
**************************************************************************/
void closeall(){

  exit_graphics();
  reset_render();
}

/* ¯¡¸ñ ¸å»¥ Ðq® */
void move_viewpoint_forward (int distance)
{
  long x, z;

  x = distance * sine(current_view->pan);
  z = distance * cosine(current_view->pan);

  current_view->ex += x;
  current_view->ez += z;
  redraw = 1;
}
/* ¯¡¸ñ Ò»¥ Ðq® */
void move_viewpoint_backward (int distance)
{
  long x, z;

  x = distance * sine(current_view->pan);
  z = distance * cosine(current_view->pan);
  current_view->ex -= x;
  current_view->ez -= z;
  redraw = 1;

}
/* ¯¡´¡ ¹Á·¡•· Ðq® */
void move_viewpoint_left(int distance)
{
  long x,z;

  x = -distance*cosine(current_view->pan);
  z = distance*sine(current_view->pan);
  current_view->ex += x;
  current_view->ez += z;
  redraw = 1;
}

/* ¯¡¸ñ ¶·¡•· Ðq® */
void move_viewpoint_right(int distance)
{
  long x, z;

  x = distance*cosine(current_view->pan);
  z = -distance*sine(current_view->pan);
  current_view->ex += x;
  current_view->ez += z;
  redraw = 1;
}

/* ¯¡¸ñ ¹ÁÒA¸å Ðq® */
void pan_viewpoint_left(long distance)
{
  long x = -distance*65536L;

  current_view->pan += x;
  redraw = 1;
}

/* ¯¡¸ñ ¶ÒA¸å Ðq® */
void pan_viewpoint_right(long distance)
{
  long x = distance*65536L;

  current_view->pan += x;
  redraw = 1;
}

/* ¯¡¸ñ ¬w·¡•· Ðq® */
void move_viewpoint_up (int distance)
{
  current_view->ey += distance;
  redraw = 1;
}

/* ¯¡¸ñ Ða·¡•· Ðq® */
void move_viewpoint_down (int distance)
{
  current_view->ey -= distance;
  redraw = 1;
}

/* ¯¡¸ñ ¬wÒA¸å Ðq® */
void tilt_viewpoint_up (long distance)
{
  current_view->tilt -= (distance * 65536L);
  redraw =1;
}
/* ¯¡¸ñ ÐaÒA¸å Ðq® */
void tilt_viewpoint_down (long distance)
{
  current_view->tilt += (distance * 65536L);
  redraw =1;
}
/* ¯¡¸ñ ¹Á®‚·± Ðq® */
void roll_viewpoint_left (long distance)
{
  current_view->roll -= (distance * 65536L);
  redraw = 1;
}
/* ¯¡¸ñ ¶®‚·± Ðq® */
void roll_viewpoint_right (long distance)
{
  current_view->roll += (distance* 65536L);
  redraw = 1;
}


/**************************************************************************
   ”a·qÐq®“e ¬a¶w¸aµA ·Ð ’‰a»¥ Ç¡Ÿi ÀáŸ¡Ða“e•A ¬a¶w–E”a.
**************************************************************************/
void handle_key ( unsigned c ){
FILE *infile;

  long x, y, z;

  switch ( c ) {
	case 'q':
	case 'Q':popmsg ( "Do you wish to quit? (y/n)" );
			 if ( toupper(getkey())== 'Y' ) execution = 0;
			 else redraw = 1;
			 break;

	case UP:       move_viewpoint_forward(MOVE_SIZE); break;
	case DOWN:     move_viewpoint_backward(MOVE_SIZE); break;
	case LEFT:     pan_viewpoint_left(ROT_SIZE); break;
	case RIGHT:    pan_viewpoint_right(ROT_SIZE); break;
	case SHLEFT:  move_viewpoint_left(MOVE_SIZE); break;
	case SHRIGHT: move_viewpoint_right(MOVE_SIZE); break;
	case SHUP:    tilt_viewpoint_up(ROT_SIZE); break;
	case SHDOWN:  tilt_viewpoint_down(ROT_SIZE); break;
	case PGUP:     move_viewpoint_up(MOVE_SIZE); break;
	case PGDN:     move_viewpoint_down(MOVE_SIZE); break;
  }
}


void main_loop()
{
  while ( execution )
  {
	if (bioskey(1))    handle_key (getkey());
	if (redraw)      refresh_display();
  }
}


/**************************************************************************
  ”a·qÐq®“e §¡—¡µ¡ —aœa·¡¤áŸi Ñ¡Â‰Ða“e Ðq®·¡”a.  Í¡·¥Èá v_driver_pointer“e 
  §¡—¡µ¡ —aœa·¡¤áŸi ”až“e•A ¬a¶w–E”a.
  ¥e® v_driver_pointer “e ”a·qÑÁ·©µA ¬a¶w–E”a : main µA¬á e
**************************************************************************/
void load_video_driver ( char *dfile )
{
  v_driver_pointer = load_driver ( dfile );
  if ( v_driver_pointer == NULL )
  {
	fprintf ( stderr, "Bad video driver/n" );
	exit ( 1 );
  }
}


/* main Ðq® */
main(int argc, char *argv[]){
  char *fname, *in_filename;
  FILE *in;
  int i;


  for (i=1; i < argc; ++i)
  {
	if (argv[i][0] == '/' || argv[i][0] == '-')
	{
	  switch(toupper(argv[i][1]))
	  {
		case 'h':
	case '?': printf ( "\n\nusage: skeleton [-][/] ?");
				  printf ( "\n\n       ?,h = This help information");
				  exit(0);
				  break;
	  }
	}
  }

  setup_render(55,1000); /* # of K, # of polys */
  atexit(closeall);

  set_global_split_root ( &split_tree );
  initial_world_split ( &split_tree );
  set_move_handler ( split_move_handler );
  objlist = new_objlist();

  load_video_driver ( vdname );
  screeninfo = screen_data();
  highest_color = screeninfo->colors-1;
  preset_default_colors();

  frame_x = screeninfo->xmin;
  frame_y = screeninfo->ymin;
  frame_w = screeninfo->xmax - screeninfo->xmin+1;
  frame_h = screeninfo->ymax - screeninfo->ymin+1;

  default_view.left = screeninfo->xmin;
  default_view.top = screeninfo->ymin;
  default_view.right = screeninfo->xmax;
  default_view.bottom = screeninfo->ymax;
  default_view.aspect = screeninfo->aspect;

  screen_clear_color = 0;

  sky_color  = 1; ground_color = 2;

  if ((in = fopen ( "airbase.wld", "r" )) == NULL )
  {
	fprintf ( stderr, "Error opening world file.\n" );
	exit(1);
  }

  if (read_world(in))
  {
	fprintf ( stderr, "Error reading world file.\n");
	exit(1);
  }


  if (enter_graphics())
  {
	  fprintf(stderr, "Could not enter graphics mode\n");
	  exit(1);
  }

  initialize_screen_factors ( current_view );
  fast_view_factors ( current_view );

  main_loop();   /* start us off */
}
 


