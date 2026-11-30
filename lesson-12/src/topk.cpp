#include <iostream>
#include <queue>
#include <vector>

constexpr size_t TOP_K = 3;

int main()
{
    std::vector<int32_t> arr_orig = {1, 9, 4, 3, 5, 7, 10, 2};
    // Пробежаться k раз по массиву arr -- O(nk).

    // Отсортировать массив arr и взят первые k элементов
    // O(n log n)
    {
        std::vector<int32_t> arr{arr_orig};
        std::sort(std::begin(arr), std::end(arr), std::greater<int32_t>());
        for (size_t i = 0; i < TOP_K; ++i)
        {
            std::cout << arr[i] << std::endl;
        }
    }
    std::cout << "==============" << std::endl;
    // O(n log k)
    {
        std::priority_queue<int32_t, std::vector<int32_t>, std::greater<int32_t>> pq;
        std::vector<int32_t> arr{arr_orig};
        // O(n)
        for (size_t i = 0; i < arr.size(); ++i)
        {
            // O(log k)
            pq.push(arr[i]);
            if (pq.size() > TOP_K)
            {
                // O(log k)
                pq.pop();
            }
        }

        const size_t pq_size = pq.size();
        std::vector<int32_t> res;
        // O(k)
        for (size_t i = 0; i < pq_size; ++i)
        {
            // O(log k)
            res.push_back(pq.top());
            pq.pop();
        }
        std::reverse(std::begin(res), std::end(res));
        for (size_t i = 0; i < res.size(); ++i)
        {
            std::cout << res[i] << std::endl;
        }
    }
}
