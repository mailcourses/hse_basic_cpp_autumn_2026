// Нужно посчитать сумму элементов массива параллельно
// ncores >= 1
// nums.size() > ncores

#include <future>
#include <vector>
#include <iostream>
#include <numeric>

using vec_t = std::vector<int32_t>;

int64_t calculate_sum(const std::vector<int32_t>& nums, size_t ncores)
{
    if (nums.empty())
        return 0;

    std::vector<std::future<int64_t>> futures;

    for (size_t i = 0; i < ncores; ++i)
    {
        vec_t::const_iterator begin = nums.cbegin() + nums.size() * i / ncores;
        // size_t to   = (i + 1 == g_parallel_cnt) ? nums.size() : (i + 1) * block_cnt;
        vec_t::const_iterator end = nums.cbegin() + nums.size() * (i + 1) / ncores;

        auto lambda = [](vec_t::const_iterator begin, vec_t::const_iterator end) -> int64_t {
            return std::accumulate(begin, end, int64_t{0});
        };

        auto future = std::async(std::launch::async, lambda, begin, end);
        futures.push_back(std::move(future));
    }

    int64_t sum = 0;
    for (auto& f: futures)
    {
        sum += f.get();
    }

    return sum;
}

int main()
{
    const size_t ncores = std::thread::hardware_concurrency();
    std::vector<int32_t> nums{0, 2, 6, 2, 3, 1, 3, 5,0, 10, 45, 3, 5, 6, 1};
    std::cout << calculate_sum(nums, ncores) << std::endl;
    return 0;
}


