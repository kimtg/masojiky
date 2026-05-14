#ifndef ADT3_H
#define ADT3_H

struct COMPLEX {
    double Real;
    double Imaginary;

    void Add(const COMPLEX &Complex);
    void Multiply(const COMPLEX &Complex);
    void Initialize(double real, double imaginary);
    void Display();
};

#endif
