#include "adt3.h"

void main()
{
    COMPLEX c1, c2, c3;

    c1.Initialize(10.0, 20.0);
    c2.Real = 5.0;
    c2.Imaginary = 3.7;
    c3.Initialize(7.0, 2.5);
    c1.Add(c2);
    c1.Multiply(c3);
    c1.Display();
}