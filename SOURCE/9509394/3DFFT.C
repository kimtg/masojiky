#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <graphics.h>

typedef enum {false, true} boolean;

#define UP      0x48
#define DOWN    0x50
#define LEFT    0x4b
#define RIGHT   0x4d

#define SIZE 3
#define ZROTATE -50
#define YROTATE 60.

#define RAD 0.0174532
#define ORDER 7
#define LENGTH 128

/* global variables */

int midx, midy;
int maxx, maxy;
int ydegree=YROTATE, zdegree=ZROTATE, plotted = false;

double rx, ry;
double czr, szr, cyr, syr, cxr, sxr;

float sr[LENGTH], si[LENGTH], tr[LENGTH], ti[LENGTH], mag[LENGTH], ph[LENGTH];

void setfactor(void);
void fft(int log2n, float *xr, float *xi, int ntype);

void setfactor(void)
{
 maxx= getmaxx();
 maxy= getmaxy();
}

void fft(int log2n, float *xr, float *xi, int ntype)
{
 int n=pow(2,log2n), n1=n-1, i, j=1, k, le, le1, id, ip;
 double ur, ui, wr, wi, tr, ti, theta;
 float sign, in;

 sign=-1;
 if (ntype <0) sign =1; /*inverse FFT */

 /* make bit reverse order */
 for (i=1; i<n1; i++)
 {
  ip=i-1;
  if(i<j) /* swap */
  {
   id = j-1;
   tr = xr[id];      ti = xi[id];
   xr[id] = xr[ip];  xi[id] = xi[ip];
   xr[ip] = tr;      xi[ip] = ti;
  }
  k=n/2;
  while(k<j) {j=j-k; k/=2;}
  j+=k;
 }

 for(k=1; k<=log2n; k++)
 {
  le = pow(2,k);
  le1= le/2;
  ur = 1;  ui = 0;
  theta = 2*M_PI/le;
  wr = cos(theta);
  wi = sign*sin(theta);

  for (j=1; j<=le1; j++)
  {
   for (i=j; i<=n; i+=le)
   {
    ip = i-1; id = ip + le1;
    tr = xr[id] * ur - xi[id] * ui;
    ti = xr[id] * ui + xi[id] * ur;

    xr[id] = xr[ip] - tr;        xi[id] = xi[ip] - ti;
    xr[ip] += tr;                xi[ip] += ti;
   }
   tr = ur * wr - ui * wi;       ti = ur * wi + ui * wr;
   ur = tr;                      ui = ti;
  }
 }
 if (ntype <0) { /* inverse FFT */
  in=n;
  for (i=0; i<n; i++)
  {
   xr[i] /= in;   xi[i] /= in;
  }
 }
}

void rotate3d(double *px, double *py, double *pz)
{
  double x=*px, y=*py, z=*pz;
  double x1, y1, z1;

  x1=x*czr-y*szr;
  y1=x*szr+y*czr;
  z1=z;

  *px=x1*cyr-z1*syr;
  *py=y1;
  *pz=x1*syr+z1*cyr;
}

void graph( double y, double z, int *plotted)
{
  if (*plotted) lineto((int)(y+midx),(int)(z+midy));
  else moveto(y+midx,z+midy);
  *plotted=true;
}

void gdraw( int n , int ydegree, int zdegree, int ax_color, int g_color)
{
 int i;
 double x, y, z, zr, yr,x2, y2, z2;

 zr=zdegree *M_PI /180.;
 yr=ydegree *M_PI /180.;

 czr=cos(zr);
 szr=sin(zr);
 cyr=cos(yr);
 syr=sin(yr);

 setcolor(ax_color);
 plotted=false;
 x2=LENGTH*1.5;
 y2=0;
 z2=0;

 rotate3d( &x2, &y2, &z2);
 graph(0, 0, &plotted);
 graph(y2, x2, &plotted);
 outtext("R");

 plotted=false;
 y2=LENGTH*1.5;
 x2=0;
 z2=0;
 rotate3d(&x2, &y2, &z2);
 graph(0, 0, &plotted);
 graph(y2, x2, &plotted);
 outtext("wt");

 plotted=false;
 z2=LENGTH*1.5;
 x2=0;
 y2=0;
 rotate3d(&x2, &y2, &z2);
 graph(0, 0, &plotted);
 graph(y2, x2, &plotted);
 outtext("I");

 plotted=false;
 setcolor(g_color);

 for (i=0; i<n; i++)
 {
   z=10*ti[i];
   y=i;
   x=10*tr[i];
   x2=x*SIZE;
   y2=y*SIZE/2;
   z2=z*SIZE;
   rotate3d(&x2, &y2, &z2);
   graph(y2, x2, &plotted);
 }
}

void main()
{
 char ch;
 int gd=DETECT, gm;
 int i, j, log2n=ORDER, n=pow(2, log2n);

 double xr, yr, zr;

 initgraph(&gd, &gm, "");

 setfactor();
 setviewport(1, 1, getmaxx(), getmaxy(), 0);

 setcolor(WHITE);
 for(i=-1;i<2;i+=2)
 {
  for (j=-1;j<2;j+=2)
  {
   outtextxy(20+i, 10+j, "FFT(Fast Fourier Transform) : 128 points");
   outtextxy(20+i, 20+j, "3D Display version");
   outtextxy(20+i, 30+j, "Implemented by Kang Myung Goo");
  }
 }
 outtextxy(20, 40, "Use your cursor key.");

 setcolor(BLACK);
 outtextxy(20, 10, "FFT(Fast Fourier Transform) : 128 points");
 outtextxy(20, 20, "3D Display version");
 outtextxy(20, 30, "Implemented by Kang Myung Goo");

 for (i=0; i<n; i++) {  tr[i]=0;  ti[i]=0;  }

 for (i=0;i<5;i++) tr[i]=1;

 fft(log2n, tr, ti, 1);
/*
 for (i=0; i<n; i++)
 {
   tr[i]=2*cos(5*2*M_PI*i/n);
   ti[i]=2*sin(5*2*M_PI*i/n);
 }
*/
 midx=getmaxx()/2;
 midy=getmaxy()/2;

 ch=DOWN;
 while( (ch==UP) || (ch==DOWN) || (ch==LEFT) || (ch==RIGHT))
 {
  gdraw( n, ydegree, zdegree, BLACK, BLACK);
  switch( ch )
  {
   case UP:    ydegree+=5;break;
   case DOWN:  ydegree-=5;break;
   case LEFT:  zdegree-=5;break;
   case RIGHT: zdegree+=5;break;
   default: break;
  }
  gdraw( n, ydegree, zdegree, LIGHTCYAN, YELLOW);
  if ((ch=getch())==0) ch=getch();
 }
 closegraph();
}


