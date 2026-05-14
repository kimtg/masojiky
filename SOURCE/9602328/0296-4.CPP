#include <stdio.h>

class MemberClassA {
public:
    MemberClassA();
    MemberClassA(int a);
    void Print();
                                              
private:                               
    const int A;
};

inline MemberClassA::MemberClassA() : A(3)
{
}


inline MemberClassA::MemberClassA(int a) : A(a)
{
}


inline void MemberClassA::Print()
{
    printf("A = %d\n", A);
}

void main()
{
    MemberClassA a;
    MemberClassA b(4);

    a.Print();
    b.Print();
}