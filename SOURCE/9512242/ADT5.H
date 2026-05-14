#ifndef ADT5_H
#define ADT5_H

class COMPLEX {
public:
    COMPLEX(double real, double imaginary = 0.0);
    void Add(const COMPLEX &Complex);
    void Multiply(const COMPLEX &Complex);
    void Display();

private:
    double Real;
    double Imaginary;
};

#endif
