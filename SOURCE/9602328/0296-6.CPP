#include <stdio.h>
#include <dos.h>

class A
{
public:
    void PrintThisPointer(char c);
};

class B
{
public:
    void PrintThisPointer(char c);
};

void A::PrintThisPointer(char c)
{
    printf("The address of this pointer in instance %c"
           " of class A is %X:%X\n", c, FP_SEG(this), FP_OFF(this));
}

void B::PrintThisPointer(char c)
{
    printf("The address of this pointer in instance %c"
           " of class B is %X:%X\n", c, FP_SEG(this), FP_OFF(this));
}

void main()
{
    A a, b;
    B c, d;
	
	a.PrintThisPointer('a');
	printf("The address of instance a is %X:%X\n",
           FP_SEG(&a), FP_OFF(&a));
	b.PrintThisPointer('b');
	printf("The address of instance b is %X:%X\n",
           FP_SEG(&b), FP_OFF(&b));
	c.PrintThisPointer('a');
	printf("The address of instance c is %X:%X\n",
           FP_SEG(&a), FP_OFF(&c));
	d.PrintThisPointer('b');
	printf("The address of instance d is %X:%X\n",
           FP_SEG(&b), FP_OFF(&d));
}
