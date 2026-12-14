#include <iostream>

struct A
{
    virtual void foo() = 0;
};

struct B : A
{
    void foo() override
    {
        std::cout << "B::foo()" << std::endl;
    }

    void specificB()
    {
        std::cout << "B::specificB()" << std::endl;
    }
};

struct C : A
{
    void foo() override
    {
        std::cout << "C::foo()" << std::endl;
    }
};

struct D : C
{
    void foo() override
    {
        std::cout << "D::foo()" << std::endl;
    }
};

void method(A* a)
{
    B* b = dynamic_cast<B*>(a);
    if (b)
    {
        b->specificB();
    } else {
        std::cerr << "Не класс B!!!" << std::endl;
    }
}

void method(A& a)
{
    B& b = dynamic_cast<B&>(a);
    b.specificB();
}

int main(int argc, char** argv)
{
    A* a = nullptr;
    if (strcmp(argv[1], "c") == 0)
        a = new C;
    if (strcmp(argv[1], "b") == 0)
        a = new B;
    method(a);
    method(*a);
}
