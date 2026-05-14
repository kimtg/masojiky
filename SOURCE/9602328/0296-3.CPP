#include <stdio.h>

class MemberClassA {
public:
    MemberClassA(int a);
    int Print();
                                              
private:                               
    int A;                            
};                                    
                                           
class MemberClassB {
public:
    MemberClassB(int b);
    int Print();

private:
    int B;
};

class CompositeClass {
public:
    CompositeClass(int a, int b, int c);
    ~CompositeClass();

private:
    MemberClassA *A;
	MemberClassB *B;
	int C;
};

inline MemberClassA::MemberClassA(int a)
{
    A = a;
}

inline int MemberClassA::Print()
{
    printf("A = %d\n", A);
}

inline MemberClassB::MemberClassB(int b)
{
    B = b;
}

inline int MemberClassB::Print()
{
    printf("B = %d\n", B);
}

inline CompositeClass::CompositeClass(int a, int b, int c)// : A(a), B(b)
{
    C = c;
    A = new MemberClassA(0);
    B = new MemberClassB(3);
}

inline CompositeClass::~CompositeClass()
{
    if (A) delete A;
    if (B) delete B;
}

void InitCompositeClass()
{
    CompositeClass *cc = new CompositeClass(1, 2, 3);
}

void main()
{
    InitCompositeClass();
}