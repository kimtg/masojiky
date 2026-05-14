#include <stdio.h> // for printf function.
#include "adt2.h"

void Initialize(COMPLEX &Complex, double real, double imaginary)
{
    Complex.Real = real;
    Complex.Imaginary = imaginary;
}

void Add(const COMPLEX &C1, const COMPLEX &C2, COMPLEX &Result)
{
    Result.Real = C1.Real + C2.Real;
    Result.Imaginary = C1.Imaginary + C2.Imaginary;
}

void Multiply(const COMPLEX &C1, const COMPLEX &C2, COMPLEX &Result)
{
    Result.Real = C1.Real * C2.Real - C1.Imaginary * C2.Imaginary;
    Result.Imaginary = C1.Real * C2.Imaginary + C1.Imaginary * C2.Real;
}

void Display(const COMPLEX &Complex)
{
    printf("(%f) + (%f)i", Complex.Real, Complex.Imaginary);
}