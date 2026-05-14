#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <graphics.h>

// global variables
int maxx, maxy;

void gplot( int gxi, int y, char *title, int gmaxx, float *data)
{
  int i;
  int x0, y0;
  int gx, gy, gyi, gxf, gyf, gmaxy=120;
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
  setfillstyle( SOLID_FILL, BLACK);
  bar( gxi, gyf-20, gxi+30*textwidth("W"), gyf-20+textheight("H"));
  setcolor( WHITE);
  outtextxy( gxi, gyf-20, title);

  setfillstyle( SOLID_FILL, RED);
  bar( gxi, gyi+7, x0-1, gyf-7);

  outtextxy( gxi, y0-(int)(scale*max), max_val);
  outtextxy( gxi, y0-(int)(scale*min), min_val);

// plot the function f[k]
  setlinestyle( SOLID_LINE, 0, NORM_WIDTH);
  moveto( x0, y0);
  gx= x0;
  for ( i=0; i<gmaxx; gx++, i++)
  {
    setcolor( BLACK);
    line( gx, gyi, gx, gyf);

    setcolor( YELLOW);
//    line( gx, y0, gx, y0-(int)(scale*data[i]));
    lineto( gx, y0-(int)(scale*data[i]));
  }
}

float K= .0572, alpha1=2., alpha2=1., beta1=-1.2189, beta2=.4477;
float iir( float input)
{
  static float prv_delay1= 0, prv_delay2= 0;
  float cur_delay1, cur_delay2, new_delay;
  float output;

  output= K * input;

  cur_delay1= prv_delay1;
  cur_delay2= prv_delay2;
  // pole
  output -= beta1 * cur_delay1;
  new_delay = output - beta2 * cur_delay2;
  // zero
  output = new_delay + alpha1 * cur_delay1 + alpha2 * cur_delay2;

  prv_delay2 = cur_delay1;
  prv_delay1 = new_delay;

  return output;
}


void main()
{
  int i, n= 500, tmp;
  int gd=DETECT, gm;
  float *u, *y;

  u= malloc(sizeof(float)*n);
  y= malloc(sizeof(float)*n);

  initgraph( &gd, &gm, "");
  setviewport( 1, 1, maxx, maxy, 0);

  outtextxy( 20,10, "IIR(Infinte Impluse Response) filter");
  outtextxy( 20,20, "Implemented by Kang Myung Goo 95.8");
  outtextxy( 20,30, "Press 'X' to quit!");

  maxx= getmaxx();
  maxy= getmaxy();

  for ( i=0; i<n; i++)
  {
    u[i] = 1.;
    y[i] = iir( u[i]);
  }

  gplot( 50, 220, "Step nput", n, u);
  gplot( 50, 50, "Response output", n, y);
  getch();

  for(;;)
  {
    for ( i=0; i<n; i++)
    {
      u[i] = sin(50*M_2_PI*i/n)+(float)(rand()%100)/500.;
    }
    for ( i=0; i<n; i++)
    {
      y[i] = iir( u[i]);
    }

    gplot( 50, 220, "Noised Sin input", n, u);
    gplot( 50, 50, "Filtered output", n, y);
    tmp= getch();
    if (tmp=='X' || tmp=='x') break;
  }
  free(u);
  free(y);
  closegraph();
}
