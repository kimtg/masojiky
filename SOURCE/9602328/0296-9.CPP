#include <stdio.h>

class Ints {
public:
    Ints() { A = 3; Result = 5; }
private:
    int A, Result;
	friend void Add(Ints &ints, int b);
	friend void Print(const Ints &ints);
};

void Add(Ints &ints, int b)
{
    ints.Result = ints.A + b;
}

void Print(const Ints &ints)
{
    printf("Result = %d\n", ints.Result);
}

void main()
{
    Ints a;

    Add(a, 4);
    Print(a);
}
