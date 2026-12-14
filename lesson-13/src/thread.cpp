#include <chrono>
#include <thread>
#include <iostream>

size_t g_parallel_cnt = std::thread::hardware_concurrency();

void execution(size_t external_id, std::string& history)
{
    const std::thread::id internal_id = std::this_thread::get_id();
    std::this_thread::sleep_for( std::chrono::milliseconds( (g_parallel_cnt - external_id - 1) * 100 ) );
    std::cout << external_id << ":" << internal_id << std::endl;
    history += std::to_string(external_id) + ";";
}

int main()
{
    std::cout << "parallel_cnt: " << g_parallel_cnt << std::endl;
    std::vector<std::thread> threads;
    std::string history;
    for (size_t i = 0; i < g_parallel_cnt; ++i)
    {
        threads.emplace_back(execution, i, std::ref(history));
    }
    //std::thread t1 = std::move(threads[0]);
    for (auto& thread : threads)
    {
        thread.join(); // .detach()
    }
    std::cout << "history: " << history << std::endl;
    return 0;
}
