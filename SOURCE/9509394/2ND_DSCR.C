#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <graphics.h>

#define SYSTEM_ORDER 2

/* global variables */
int maxx, maxy;
float *u, *y;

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
/*    line( gx, y0, gx, y0-(int)(scale*data[i]));*/
    lineto( gx, y0-(int)(scale*data[i]));
  }
}

float reference( int i)
{
  return  ( ((i/(166/1))%2) ? -1.: 1.);
}

float tmp_mat[2][2], tmp_vect[2], tmp_vect1[2];

void vector_transform( float *vect_d, float *mat, float *vect, int n)
{
  int i, j;
  float tmp_vector[4];

  for ( i=0; i<n; i++)
  {
    *(tmp_vector+i)= 0;
    for( j=0; j<n; j++) *(tmp_vector+i) += *(mat + n*i + j) * *(vect + j);
  }
  for ( i=0; i<n; i++) *(vect_d+i)= *(tmp_vector+i);
}

void matrix_multiply( float *pre, float *post, int n)
{
  int i, j, k;

  for( i=0; i<2; i++)
    for( j=0; j<2; j++)
    {
      *(*(tmp_mat+i)+j)= 0;
      for( k=0; k<n; k++) *(*(tmp_mat+i)+j) += *(pre+2*i+k) * *(post+j+2*k);
  }
  for( i=0; i<2; i++)
    for( j=0; j<2; j++) *(post+2*i+j)= *(*(tmp_mat+i)+j);
}

int discretize( int order, float *A, float *B, float deltat)
{
  int i, j, k;
  float I[2][2], Psi[2][2], Gamma[2], factorial=1., tdeltat;

  tdeltat= deltat;

  for ( i=0; i<order; i++)
  {
    for ( j=0; j<order; j++)
    {
      I[i][j]=Psi[i][j]=0.;
      if (i == j) I[i][j]=1.;
    }
  }
  for (k=1; k<5; k++)
  {
    for ( i=0; i<order; i++)
      for ( j=0; j<order; j++) Psi[i][j] += I[i][j]*tdeltat/factorial;
    factorial *= (k+1);
    tdeltat *= deltat;

    matrix_multiply( A, I, 2);
  }

  matrix_multiply( Psi, A, 2);
  for ( i=0; i<order; i++)
    for ( j=0; j<order; j++) if (i == j) *(A+2*i+j) += 1.;

  vector_transform( Gamma, Psi, B, 2);

  for ( i=0; i<order; i++)
  {
    B[i]=Gamma[i];
  }
}


float controller( float error)
{
  static float ze, ze_i=0, ze_d=0, u;

  ze_d = error - ze;

  u= 14.86 * error;
/*
  u+= 3.1 * ze_i;
  u+= 5. * ze_d;

  ze_i += error;
  ze= error;
*/
  return u;
}

void main()
{
  int i, j, k, n;
  int gd=DETECT, gm;

  float	A[SYSTEM_ORDER][SYSTEM_ORDER];
  float	B[SYSTEM_ORDER];
  float	C[SYSTEM_ORDER];
  float	x[SYSTEM_ORDER];
  float	t= 0, max_time= 40, sampling;
  float	ax, cx;
  float e, r;

  initgraph( &gd, &gm, "");
  setviewport( 1, 1, maxx, maxy, 0);

  outtextxy( 20,10, "System Step Response");
  outtextxy( 20,20, "Implemented by Kang Myung Goo 95.4");
  outtextxy( 20,30, "Hit any key to quit!");

  maxx= getmaxx();
  maxy= getmaxy();

  n= 400;
  u= malloc(sizeof(float)*n);
  y= malloc(sizeof(float)*n);

  A[0][0]= 0.;		A[0][1]= 1.;
  A[1][0]= -4.5;	A[1][1]= -1.5;

  B[0]= 0.;
  B[1]= 1.;

  C[0]= 1.;
  C[1]= 0.;

  x[0]= 0.;
  x[1]= 0.;
/*
  A[0][0]= -0.02;	A[0][1]= 0.01;
  A[1][0]= 0.01;	A[1][1]= -0.02;

  B[0]= 0.01;
  B[1]= .0;
*/
  discretize( SYSTEM_ORDER, A, B, 0.10);

  cx= 0;

  for ( k=0; k<n; k++)
  {
    r= reference(k);

    e= r - cx;
    u[k]= controller( e);

    u[k]= r;

    for ( i=0; i<SYSTEM_ORDER; i++)
    {
      ax=0;
      for ( j=0; j<SYSTEM_ORDER; j++) ax += A[i][j]*x[j];
      x[i] = ax + B[i]*u[k];
    }
    cx=0;
    for ( i=0; i<SYSTEM_ORDER; i++) cx += C[i]*x[i];
    y[k]= cx;
  }
  gplot( 50, 200, "input", k, u);
  gplot( 50, 80, "output", k, y);

  free(u);
  free(y);
  getch();
  closegraph();
}
