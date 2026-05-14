#include <stdio.h> // for printf function.
#include "adt5.h"

COMPLEX::COMPLEX(double real, double imaginary)
{
    Real = real;
    Imaginary = imaginary;
}

void COMPLEX::Add(const COMPLEX &Complex)
{
    Real += Complex.Real;
    Imaginary += Complex.Imaginary;
}

void COMPLEX::Multiply(const COMPLEX &Complex)
{
    Real = Real * Complex.Real - Imaginary * Complex.Imaginary;
    Imaginary = Real * Complex.Imaginary + Imaginary * Complex.Real;
}

void COMPLEX::Display()
{
    printf("(%f) + (%f)i\n", Real, Imaginary);
}