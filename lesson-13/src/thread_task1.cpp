#include <chrono>
#include <thread>
#include <iostream>

const size_t g_parallel_cnt = std::thread::hardware_concurrency();
int32_t results[12];

void execution(size_t id, size_t from, size_t to, const std::vector<int32_t>& nums)
{
    for (size_t i = from; i < to; ++i)
    {
        results[id] += nums[i];
    }
}

int main()
{
    std::memset(results, 0, 12 * 4);
    std::vector<int32_t> nums;
    int32_t num;
    while(std::cin >> num)
    {
        nums.push_back(num);
    }

    int32_t res{0};
    size_t block_cnt = nums.size() / g_parallel_cnt;
    std::vector<std::thread> threads;
    threads.reserve(g_parallel_cnt);

    for (size_t i = 0; i < g_parallel_cnt; ++i)
    {
        size_t from = i * block_cnt;
        size_t to   = (i + 1 == g_parallel_cnt) ? nums.size() : (i + 1) * block_cnt;
        threads.emplace_back(execution, i, from, to, std::ref(nums));
    }

    for (size_t i = 0; i < g_parallel_cnt; ++i)
    {
        threads[i].join();
        res += results[i];
    }
    std::cout << "res: " << res << std::endl;
    return 0;
}
