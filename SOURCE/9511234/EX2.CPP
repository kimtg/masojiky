#include "adt2.h"

void main()
{
    COMPLEX c1, c2, c3;

    Initialize(c1, 10.0, 20.0);
    c2.Real = 5.0;  // To show how fragile this adt is...
    c2.Imaginary = 3.7;
    Initialize(c3, 7.0, 2.5);
    Add(c1, c2, c1);
    Multiply(c1, c3, c1);
    Display(c1);
}