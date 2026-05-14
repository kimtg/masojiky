#include "adt5.h"

void main()
{
//    COMPLEX c4;     // error
    COMPLEX c1(10.0, 20.0); // c1.Real = 0.0, c1.Imaginary = 0.0;
	COMPLEX c2(5.0, 3.7); // c2.Real = 3.0, c2.Imaginary = 2.0;
	COMPLEX c3 = COMPLEX(7.0, 2.5); // c3.Real = 2.0, c3.Imaginary = 2.1;
    COMPLEX c5 = 1.0;

    COMPLEX arrayComplex[3] = { COMPLEX(2.0, 2.1), COMPLEX(3.0, 2.0), COMPLEX(1.0) };

    c1.Display();
    c2.Display();
    c3.Display();
    c5.Display();
    c1.Add(c2);
    c1.Multiply(c3);
    c1.Display();

    for (int i = 0; i < 3; i++)
        arrayComplex[i].Display();
}