#include <stdio.h> // for printf function.
#include "adt4.h"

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

void COMPLEX::Initialize(double real, double imaginary)
{
    Real = real;
    Imaginary = imaginary;
}

void COMPLEX::Display()
{
    printf("(%f) + (%f)i", Real, Imaginary);
}