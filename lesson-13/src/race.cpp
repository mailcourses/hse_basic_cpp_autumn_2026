#include <iostream>
#include <atomic>
#include <thread>

std::atomic<int> i = 17;
void plus1()
{
    i += 1;
}

int main()
{
    std::thread t1(plus1);
    std::thread t2(plus1);
    t1.join();
    t2.join();
    std::cout << i << std::endl; // ???
}
