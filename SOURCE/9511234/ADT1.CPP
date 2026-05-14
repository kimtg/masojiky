#include <stdio.h> // for printf function.
#include "adt1.h"

static double Real = 0.0;       // 실수 부분
static double Imaginary = 0.0;  // 허수 부분

void Add(double real, double imaginary)
{
    Real += real;
    Imaginary += imaginary;
}

void Multiply(double real, double imaginary)
{
    Real = Real * real - Imaginary * imaginary;
    Imaginary = Real * imaginary + Imaginary * real;
}

void Initialize(double real, double imaginary)
{
    Real = real;
    Imaginary = imaginary;
}

void Display()
{
    printf("(%f) + (%f)i", Real, Imaginary);
}

void main()
{
    Initialize(10.0, 20.0);
    Add(5.0, 3.7);
    Multiply(7.0, 2.5);
    Display();
}