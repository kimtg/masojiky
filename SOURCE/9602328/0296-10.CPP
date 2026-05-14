#include <stdio.h>

class CascadingOperation {
public:
    CascadingOperation(int a);
	CascadingOperation &Add(int a);
	CascadingOperation &Print(char c);

private:
    int A;
};

CascadingOperation::CascadingOperation(int a)
{
    A = a;
}

CascadingOperation &CascadingOperation::Add(int a)
{
    printf("Add function is called.\n");
    A += a;
    return *this;
}

CascadingOperation &CascadingOperation::Print(char c)
{
    printf("Print function is called.\n");
    printf("instance %c: A = %d\n", c, A);
    return *this;
}

int &NothingDone(int &k)
{
    return k;
}

void main()
{
    int b = 5;

    int &i = NothingDone(b);

    printf("i = %d\n", i);
    i++;
    printf("i is incremented.\n");
    printf("b = %d\n", b);
    printf("i = %d\n", i);
    NothingDone(b) = 7;
    printf("b = %d\n", b);

    CascadingOperation c(3);
    c.Add(4);
    c.Print('c');

    CascadingOperation d(3);
    d.Add(4).Print('d');
}
