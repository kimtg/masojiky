#ifndef ADT2_H
#define ADT2_H

struct COMPLEX {
    double Real;
    double Imaginary;
};


void Add(const COMPLEX &C1, const COMPLEX &C2, COMPLEX &Result);
void Multiply(const COMPLEX &C1, const COMPLEX &C2, COMPLEX &Result);
void Initialize(COMPLEX &Complex, double real, double imaginary);
void Display(const COMPLEX &Complex);

#endif
