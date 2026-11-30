#include <iostream>
#include <vector>

int main()
{
    std::vector<int32_t> arr{1, 4, 3, 6, 8, 3};
    std::cout << count(arr.begin(), arr.end(), 3) << std::endl; // arr[i] == 3
    std::cout << count_if(arr.begin(), arr.end(), [](int32_t num) { return num % 2 == 0; } ) << std::endl;

    // find
    {
        auto it = std::find(std::begin(arr), std::end(arr), 13);
        if (it != arr.end())
            std::cout << *it << std::endl;
    }

    {
        auto it = std::find_if(std::begin(arr), std::end(arr), [](int32_t num){ return num > 7 && num % 2 == 0; });
        if (it != arr.end())
            std::cout << *it << std::endl;
    }

    {
        std::vector<int32_t> randomNumbers;
        auto iter = std::back_inserter(randomNumbers);
        std::generate_n(iter, 10, std::rand);

        std::copy(std::begin(randomNumbers), std::end(randomNumbers), std::ostream_iterator<int32_t>(std::cout, " "));
    }
    using pair_t = std::pair<int, char>;
    std::vector<pair_t> arr2 = {{5, 'd'}, {3, 'a'}, {6, 'o'}, {3, 'b'}, {2, 'e'}, {3, 'c'}};
    std::stable_sort(std::begin(arr2), std::end(arr2), [](pair_t p1, pair_t p2){ return p1.first < p2.first; });
    //std::sort(std::begin(arr2), std::end(arr2), [](pair_t p1, pair_t p2){ return p1.first < p2.first; });
    for (size_t i = 0; i < arr2.size(); ++i)
    {
        std::cout << "{" << arr2[i].first << ", " << arr2[i].second << "}" << std::endl;
    }
}
