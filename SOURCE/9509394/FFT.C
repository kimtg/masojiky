#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <graphics.h>

#define ORDER 8

typedef enum { false, true} boolean;

/* global variables */
int maxx, maxy, midx, midy;

float *sr, *si, *rr, *ri, *mag, *ph;

void setfactor(void)
{
 maxx= getmaxx();
 maxy= getmaxy();
}

void gplot( int gxi, int y, char *title, int gmaxx, float *data)
{
  int i;
  int x0, y0;
  int gx, gy, gyi, gxf, gyf, gmaxy=80;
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

  x0= gxi+max(max(textwidth(max_val),textwidth(min_val)),6*textwidth("W"));
  y0= maxy-(y+(int)(amin*(float)gmaxy/scale));

  gxf= x0+gmaxx;
  gyf= maxy-(y+gmaxy);

  scale = (float)gmaxy/scale;

  setlinestyle( SOLID_LINE, 0, NORM_WIDTH);
  setcolor( LIGHTCYAN);
  rectangle( gxi-2, gyi+8, gxf+8, gyf-8);
  rectangle( gxi-4, gyi+10, gxf+10, gyf-10);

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

//    lineto( gx, y0-(int)(scale*data[i]));
    line( gx, y0, gx, y0-(int)(scale*data[i]));

  }
}

void fft( int log2n, float *xr, float *xi, int inverse)
{
  int n=pow( 2, log2n), n1=n-1, i, j=1, k, le, le1, id, ip;
  float ur, ui, wr, wi, rr, ri, theta;
  float sign, in;

  sign= -1;
  if ( inverse ) sign= 1; /*inverse FFT */

/* make bit reverse order */
  for ( i=1; i<n1; i++)
  {
    ip= i-1;
    if( i<j )  /* swap */
    {
      id= j - 1;
      rr= xr[id];
      ri= xi[id];
      xr[id]= xr[ip];
      xi[id]= xi[ip];
      xr[ip]= rr;
      xi[ip]= ri;
    }
    k= n/2;
    while ( k<j )
    {
      j= j-k;
      k /= 2;
    }
    j+=k;
  }

  for ( k=1; k<=log2n; k++)
  {
    le= pow( 2, k);
    le1= le/2;
    ur= 1;
    ui= 0;
    theta= 2*M_PI/le;
    wr= cos( theta);
    wi= sign*sin( theta);

    for ( j=1; j<=le1; j++)
    {
      for ( i=j; i<=n; i+=le)
      {
	 ip= i - 1;
	 id= ip + le1;
	 rr= xr[id] * ur - xi[id] * ui;
	 ri= xr[id] * ui + xi[id] * ur;

	 xr[id] = xr[ip] - rr;
	 xi[id] = xi[ip] - ri;
	 xr[ip] += rr;
	 xi[ip] += ri;
      }
      rr= ur * wr - ui * wi;
      ri= ur * wi + ui * wr;
      ur= rr;
      ui= ri;
    }
  }
  if ( inverse )  /* inverse FFT */
  {
    in= n;
    for ( i=0; i<n; i++)
    {
      xr[i] /= in;
      xi[i] /= in;
    }
  }
}

void array_loc(int size)
{
  sr= malloc( sizeof(float)*size);
  si= malloc( sizeof(float)*size);
  rr= malloc( sizeof(float)*size);
  ri= malloc( sizeof(float)*size);
  mag= malloc( sizeof(float)*size);
  ph= malloc( sizeof(float)*size);
}
void array_free(void)
{
  free(sr);
  free(si);
  free(rr);
  free(ri);
  free(mag);
  free(ph);
}

void fir(void)
{
  int i, j;
  int log2n= ORDER, n= pow(2, log2n);

  for ( i=0; i<n; i++)
  {
    sr[i]=0;
    si[i]=0;
  }

  for( j=0; j<n; j++)
  {
    if ( kbhit() ) break;

    sr[j]= 1;

    for ( i=0; i<n; i++)
    {
      rr[i]= sr[i];
      ri[i]= si[i];
    }

    gplot( 20, 300, "Windowing Sequence", n, sr);

    fft( log2n, rr, ri, 0);
    for ( i=0; i<n; i++)
    {
      mag[i]= sqrt( rr[i]*rr[i] + ri[i]*ri[i]);

      if (rr[i]==0 && ri[i]==0) ph[i]=0;
      else ph[i]= atan2( ri[i], rr[i]);
    }

    gplot( 20, 170, "Magnitude Spectrum", n, mag);
    gplot( 20, 30, "Phase Spectrum", n, ph);
  }
}

void main()
{
  int gd=DETECT, gm;

  int i, j;
  int log2n=ORDER, n=pow(2, log2n);

  initgraph( &gd, &gm, "");

  maxx= getmaxx();
  maxy= getmaxy();
  midx= (maxx>>1)+30;
  midy= maxy>>1;

  setfactor();

  setviewport( 1, 1, maxx, maxy, 0);

  array_loc(n);

  for(i=-1;i<2;i+=2)
    for (j=-1;j<2;j+=2)
      outtextxy( 20+i, 10+j, "FFT ; Fast Fourier Transform");

  setcolor( BLACK);
  outtextxy( 20,10, "FFT ; Fast Fourier Transform");
  setcolor( WHITE);
  outtextxy( 20,34, "Implemented by Kang Myung Goo");
  outtextxy( 20,46, "Hit any key to quit!");

  fir();

  getch();

  closegraph();
  array_free();
}
