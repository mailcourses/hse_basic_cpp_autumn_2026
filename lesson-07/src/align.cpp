#include <iostream>

struct A
{
    int32_t a; // 4
    int32_t c; // 4
    int64_t b; // 8
};

int main()
{
    std::cout << sizeof(A) << std::endl;
}
