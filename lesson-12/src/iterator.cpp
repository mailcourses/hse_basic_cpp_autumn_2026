#include <iostream>
#include <array>
#include <numeric>
#include <iterator>

namespace my
{

template<class T>
class ArrayIterator : public std::iterator<std::forward_iterator_tag, T>
{
public:
    ArrayIterator(T* ptr) : ptr_(ptr)
    {
    }

    bool operator==(const ArrayIterator<T>& rhs) const
    {
        return ptr_ == rhs.ptr_;
    }

    ArrayIterator<T>& operator++()
    {
        ++ptr_;
        return *this;
    }

    T operator*()
    {
        return *ptr_;
    }
private:
    T* ptr_;
};

template<class T, size_t n>
class array
{
public:
    array(std::initializer_list<T> lst) : size_(lst.size())
    {
        auto it = lst.begin();
        for (size_t i = 0; it != lst.end(); ++it, ++i)
        {
            data_[i] = *it;
        }
    }

    ArrayIterator<T> begin()
    {
        return ArrayIterator<T>(data_);
    }

    ArrayIterator<T> end()
    {
        return ArrayIterator<T>(data_ + n);
    }
private:
    size_t size_;
    T data_[n];
};

} // namespace my

int main()
{
    my::array<int32_t, 5> arr1 = {5, 3, 6, 1, 2};
    std::array<int32_t, 5> arr2 = {5, 3, 6, 1, 2};
    std::cout << std::accumulate(std::begin(arr2), std::end(arr2), 0) << std::endl;
    std::cout << std::accumulate(std::begin(arr1), std::end(arr1), 0) << std::endl;

    std::sort(std::begin(arr2), std::end(arr2));
    std::sort(std::begin(arr1), std::end(arr1));
}
