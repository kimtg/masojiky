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

private:
	MemberClassB B;
    MemberClassA A;
	int C;
};

static MemberClassA p = NULL;

inline MemberClassA::MemberClassA(int a)
{

    printf("Constructor for MemberClassA is called.\n");
    A = a;
}

inline int MemberClassA::Print()
{
    printf("A = %d\n", A);
}

inline MemberClassB::MemberClassB(int b)
{
    printf("Constructor for MemberClassB is called.\n");
    B = b;
}

inline int MemberClassB::Print()
{
    printf("B = %d\n", B);
}

inline CompositeClass::CompositeClass(int a, int b, int c) : A(a), B(b)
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