#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <alloc.h>
#include <dos.h>
#include <io.h>

#define RESET		0x06
#define READ_DATA	0x0A
#define WRITE_DATA	0x0C
#define DATA_AVAILABLE	0x0E

#define DAC_ON      0xD1
#define DAC_OFF     0xD3

void interrupt (*old_vect)();
long pointer=0;

unsigned char *data;
unsigned int size;

int playing=0, filter_sw= 0;
int DSP_base, IRQNum=0;

int DSP_data_available(int base)
{
  if ( 0x80 & inportb(base+DATA_AVAILABLE) ) return -1;
  else return 0;
}

int reset_DSP( void)
{
  int base;
  int i;

  for (base=0x220; base<0x270; base+=10)
  {
    for (i=0; i<100; i++)
    {
      outportb( base+RESET, 1);
      delay(1);
      outportb( base+RESET, 0);
      delay(1);
      if (DSP_data_available(base))
      {
	if (inportb(base+READ_DATA)==0xAA)
	{
	  DSP_base = base;
	  return base;
	}
      }
    }
  }
  return 0;
}

void read_sound_file(char *filename)
{
  int i;
  FILE *fp;

  if ((fp = fopen(filename, "rb")) == NULL)
  {
    printf("File open error!\n");
    exit(1);
  }
  size = filelength(fileno(fp));
  data = malloc(size);
  fread(data, size, 1, fp);
  fclose(fp);
}

void write_DSP(int value)
{
  while( inportb(DSP_base+WRITE_DATA) & 0x80 );
    outportb(DSP_base+WRITE_DATA, value);
}

int read_DSP(void)
{
  int value;

  write_DSP(0x20);
  while( !(inportb(DSP_base+DATA_AVAILABLE) & 0x80) );
    value= inportb(DSP_base+READ_DATA);

  return value;
}

float K= .0572, alpha1=2., alpha2=1., beta1=-1.2189, beta2=.4477;
float prv_delay1= 0, prv_delay2= 0;
float cur_delay1, cur_delay2, new_delay;
float input, output;

void interrupt new_vect()
{
  asm cli

  if (filter_sw)
  {
    // Digital low pass filter
    input= (float)*(data+pointer);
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

    write_DSP(0x10);
    write_DSP((char)output);
  }
  else
  {
    write_DSP(0x10);
    write_DSP(*(data+pointer));
  }
  pointer++;
  if (pointer >= size) playing=0;
  // send EOI command to 8259 ICU
  asm mov al, 0x20;
  asm out 0x20, al;
  asm sti
}

void sound_card(void)
{
  outportb(0x43, 0x34);
  outportb(0x40, 0x64);
  outportb(0x40, 0);
  outportb(0x43, 0x90);

  write_DSP(DAC_ON);

  playing=1;
  old_vect = getvect(8);
  disable();
  setvect( 8, new_vect);
  enable();

  while(playing);

  disable();
  setvect( 8, old_vect);
  enable();

  write_DSP(DAC_OFF);

  outportb(0x43, 0x34);
  outportb(0x40, 0x36);
  outportb(0x40, 0xff);
  outportb(0x43, 0xff);
}

void main(char argc, void **argv)
{
  if ( argc<2 )
  {
    printf("Usage : lpf_snd [filename.ext]\n");
    exit(1);
  }
  read_sound_file(argv[1]);

  printf("\nCompare original sound to filterd sound!");
  printf("\nHit any key to continue.");
  getch();

  reset_DSP();

  printf("\n 1) Original sound");
  // filter off
  filter_sw= 0;
  pointer=0;
  sound_card();

  getch();

  printf("\n 2) Filtered sound\n");
  // filter on
  filter_sw= -1;
  pointer=0;
  sound_card();
}
