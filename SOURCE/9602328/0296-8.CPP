#include <stdio.h>
#include <dos.h>

class StaticClass
{
public:
    void Set(int a);
    void Print(char c);

private:
    static int A;
};

// Explicit initialization
int StaticClass::A = 3;

inline void StaticClass::Set(int a)
{
    A = a;
}

inline void StaticClass::Print(char c)
{
    printf("Instance %c: A = %d\n", c, A);
}

void main()
{
    StaticClass a, b;

    a.Print('a');
    b.Print('b');
	a.Set(7);
    a.Print('a');
    b.Print('b');
}
