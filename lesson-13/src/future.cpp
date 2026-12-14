#include <chrono>
#include <future>
#include <iostream>

int main()
{
    auto future = std::async(std::launch::async, []() {
        std::this_thread::sleep_for(std::chrono::milliseconds(3300));
        return 42;
    });
    while(true)
    {
        auto status = future.wait_for(std::chrono::seconds(1));
        if (status == std::future_status::deferred)
        {
            std::cout << "задача еще не стартовала" << std::endl;
        }
        else if (status == std::future_status::timeout)
        {
            std::cout << "результата не дождались" << std::endl;
        }
        else if (status == std::future_status::ready)
        {
            std::cout << "результат готов" << std::endl;
            std::cout << future.get() << std::endl;
            break;
        }
    }
}
