class MemberClassA {
public:
    MemberClassA() { A = 0; }
    MemberClassA(int a);
                                              
private:                               
    int A;                            
};                                    
                                           
class MemberClassB {
public:
    MemberClassB() { B = 0; }
    MemberClassB(int b);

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

MemberClassA::MemberClassA(int a)
{
    A = a;
}

MemberClassB::MemberClassB(int b)
{
    B = b;
}

CompositeClass::CompositeClass(int a, int b, int c)// : A(a), B(b)
{
//    A(a};
//    B(b);
    C = c;
}

void InitCompositeClass()
{
    CompositeClass *cc = new CompositeClass(1, 2, 3);
}

