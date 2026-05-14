#include <stdio.h>

class MemberClassA {
public:
    MemberClassA();
    MemberClassA(int a);
    int Print();
                                              
private:                               
    int A;                            
};                                    
                                           
class MemberClassB {
public:
    MemberClassB(int b = 3);
    int Print();

private:
    int B;
};

class CompositeClass {
public:
    CompositeClass(int a, int b, int c);

private:
    MemberClassA A;
	MemberClassB B;
	int C;
};

inline MemberClassA::MemberClassA()
{
    A = 0;
}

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
    A.Print();
    B.Print();
}

void InitCompositeClass()
{
    CompositeClass *cc = new CompositeClass(1, 2, 3);
}

void main()
{
    InitCompositeClass();
}