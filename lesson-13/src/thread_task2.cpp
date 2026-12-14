#include <chrono>
#include <thread>
#include <future>
#include <iostream>

const size_t g_parallel_cnt = std::thread::hardware_concurrency();

int32_t execution(size_t from, size_t to, const std::vector<int32_t>& nums)
{
    int32_t res{0};
    for (size_t i = from; i < to; ++i)
    {
        res += nums[i];
    }
    return res;
}

void calculate()
{
    std::cout << "starting calculate" << std::endl;
}

int main()
{
    std::vector<int32_t> nums;
    int32_t num;
    while(std::cin >> num)
    {
        nums.push_back(num);
    }

    int32_t res{0};
    size_t block_cnt = nums.size() / g_parallel_cnt;
    std::vector<std::future<int32_t>> futures;
    futures.reserve(g_parallel_cnt);

    for (size_t i = 0; i < g_parallel_cnt; ++i)
    {
        size_t from = i * block_cnt;
        size_t to   = (i + 1 == g_parallel_cnt) ? nums.size() : (i + 1) * block_cnt;
        auto future = std::async(std::launch::async, execution, from, to, std::ref(nums));
        futures.push_back( std::move(future));
    }

    for (size_t i = 0; i < g_parallel_cnt; ++i)
    {
        res += futures[i].get();
    }
    std::cout << "res: " << res << std::endl;

    auto future = std::async(std::launch::deferred, calculate);
    std::cout << "before return" << std::endl;
    future.get();
    return 0;
}
