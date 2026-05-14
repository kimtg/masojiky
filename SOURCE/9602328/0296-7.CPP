#include <stdio.h>
#include <dos.h>

class A
{
public:
    static void PrintThisPointer(char c);
};

void A::PrintThisPointer(char c)
{
    // Following line will cause compiler error since there is no this pointer
    // in static member function.
    printf("The address of this pointer in instance %c"
           " of class A is %X:%X\n", c, FP_SEG(this), FP_OFF(this));
}

void main()
{
    A a;

	a.PrintThisPointer('a');
}
