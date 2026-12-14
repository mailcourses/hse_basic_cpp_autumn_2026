#include <iostream>

struct A
{
    A(int num) : a(num % 10), b((num >> 8) % 10), c((num >> 16) % 10)
    {
        std::cout << "A()" << std::endl;
    }

    ~A()
    {
        std::cout << "~A()" << std::endl;
    }
    int a;
    int b;
protected:
    int c;
};

struct C
{
    C()
    {
        std::cout << "C()" << std::endl;
    }

    ~C()
    {
        std::cout << "~C()" << std::endl;
    }

    void helper()
    {
        std::cout << "C::helper" << std::endl;
    }
};

struct B : public A,/*public*/ C
{
// protected:
//  int a;
//  int b;
    B() : A(1234)
    {
        std::cout << "B()" << std::endl;
    }

    ~B()
    {
        std::cout << "~B()" << std::endl;
    }

    void helper2()
    {
        std::cout << "B::helper" << std::endl;
        std::cout << "a: " << a << std::endl;
        std::cout << "b: " << b << std::endl;
        std::cout << "c: " << c << std::endl;
    }
};

int main()
{
    {
        B b;
        b.helper();
        C& a = b;
        a.helper();
    }

    {
        B* b = new B;
        //b->helper();
        A* a = b;
        //a->helper();
    }
    //std::cout << "b.c = " << b.c << std::endl;
    //std::cout << "b.a = " << b.a << std::endl;
}
