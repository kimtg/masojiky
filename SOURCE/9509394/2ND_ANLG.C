/*ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
  ³                                                                      ³
  ³           Open loop system simulation with step input                ³
  ³                                                                      ³
  ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ*/
#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <alloc.h>

#include <math.h>
#include <graphics.h>

#define SYSTEM_ORDER 2
#define TRUE  -1
#define FALSE 0

float state_equation( float input);

/* global variables */

float A[ SYSTEM_ORDER ][ SYSTEM_ORDER ];
float B[ SYSTEM_ORDER ];
float C[ SYSTEM_ORDER ];
float x[ SYSTEM_ORDER ];
float deltax[ SYSTEM_ORDER ];
float deltat, max_time;
float ax, cx;
float *u, *y;

int maxx, maxy, midx, midy, gstyle= TRUE;

void main()
{
  int i, n;
  int gd=DETECT, gm;

  initgraph( &gd, &gm, "");
  setviewport( 1, 1, maxx, maxy, 0);

  outtextxy( 20,10, "System Step Response");
  outtextxy( 20,20, "Implemented by Kang Myung Goo 95.5");
  outtextxy( 20,30, "Hit any key to quit!");

  setfactor();

  deltat = .02;
  max_time = 10.;

  n= max_time/deltat;

  u= malloc(sizeof(float)*n);
  y= malloc(sizeof(float)*n);

  system_setting();

  for ( i=0; i<n; i++)
  {
    u[i]= 1;
    y[i]= state_equation(u[i]);
  }
  gplot( 20, 180, n, 100, " input ",  u);
  gplot( 20, 020, n, 100, " Output ", y);

  free(u);
  free(y);

  getch();
  closegraph();
}

int system_setting(void)
{
  A[0][0] = 0.;
  A[0][1] = 1.;
  A[1][0] = -4.5;
  A[1][1] = -1.5;

  B[0] = 0.;
  B[1] = 1.;

  C[0] = 1.;
  C[1] = 0.;

  x[0] = 0.;
  x[1] = 0.;
}

float state_equation( float input)
{
  int i, j;

  for (i=0; i<SYSTEM_ORDER; i++)
  {
    ax=0;
    for (j=0; j<SYSTEM_ORDER; j++) ax += A[i][j]*x[j];

    deltax[i] = (ax + B[i]*input) * deltat;
  }
  for (i=0; i<SYSTEM_ORDER; i++) x[i] += deltax[i];
  cx=0;
  for (i=0; i<SYSTEM_ORDER; i++) cx += C[i]*x[i];

  return cx;
}

int setfactor(void)
{
  maxx= getmaxx();
  maxy= getmaxy();
  midx= getmaxx()/2;
  midy= getmaxy()/2;
}

int gplot( int gxi, int y, int gmaxx, int gmaxy, char *title, float *data)
{
  int i;
  int x0, y0;
  int gx, gy, gyi, gxf, gyf;
  float scale;
  float max=0, min=0, amax, amin, temp;
  char max_val[10], min_val[10];

  for ( i=0; i<gmaxx; i++)
  {
    temp= data[i];
    if ( temp>max ) max= temp;
    if ( temp<min ) min= temp;
  }

  amax= fabs( max);
  amin= fabs( min);

  scale= amax+amin;

  if ( scale==0 ) scale= 1.;

  sprintf( max_val, "%.2f", max);
  sprintf( min_val, "%.2f", min);

  gyi= maxy-(y);

  x0= gxi+max( max(textwidth(max_val),textwidth(min_val)),6*textwidth("W"));
  y0= maxy-(y+(int)(amin*(float)gmaxy/scale));

  gxf= x0+gmaxx;
  gyf= maxy-(y+gmaxy);

  scale = (float)gmaxy/scale;

  setlinestyle( SOLID_LINE, 0, NORM_WIDTH);
  setcolor( LIGHTCYAN);
  rectangle( gxi-2, gyi+8, gxf+8, gyf-8);
  rectangle( gxi-4, gyi+10, gxf+10, gyf-10);

  setfillstyle( SOLID_FILL, BLACK);
  bar( gxi, gyf-20, gxi+gmaxx, gyf-20+textheight("H"));
  settextstyle( SMALL_FONT, HORIZ_DIR, 5);
  setcolor( WHITE);
  outtextxy( gxi, gyf-20, title);

  setfillstyle( SOLID_FILL, RED);
  bar( gxi, gyi+7, x0-1, gyf-7);
  outtextxy( gxi, y0-(int)(scale*max), max_val);
  outtextxy( gxi, y0-(int)(scale*min), min_val);

/* plot the function f[k] */
  setlinestyle( SOLID_LINE, 0, NORM_WIDTH);
  moveto( x0, y0);
  gx= x0;
  for ( i=0; i<gmaxx; gx++, i++)
  {
    setcolor( BLACK);
    line( gx, gyi, gx, gyf);

    setcolor( YELLOW);
    if ( gstyle ) lineto( gx, y0-(int)(scale*data[i]));
    else line( gx, y0, gx, y0-(int)(scale*data[i]));
  }
}

