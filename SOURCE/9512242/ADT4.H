#ifndef ADT4_H
#define ADT4_H

class COMPLEX {
public:
    void Initialize(double real = 0.0, double imaginary = 0.0);
    void Add(const COMPLEX &Complex);
    void Multiply(const COMPLEX &Complex);
    void Display();

private:
    double Real;
    double Imaginary;
};

#endif
