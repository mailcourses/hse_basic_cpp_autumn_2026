#include <iostream>

class MyInteger
{
public:
    using num_t = int32_t;
    MyInteger(num_t num) : num_(num)
    {
    }

    MyInteger add(const MyInteger& rhs)
    {
        return MyInteger{num_ + rhs.num_};
    }

    MyInteger operator+(const MyInteger& rhs)
    {
        return MyInteger{num_ + rhs.num_};
    }

    //++i
    MyInteger& operator++()
    {
        num_ += 1;
        return *this;
    }

    //i++
    MyInteger operator++(int)
    {
        MyInteger tmp{num_};
        num_ += 1;
        return tmp;
    }

    friend std::ostream& operator<<(std::ostream& os, const MyInteger& rhs);
private:
    num_t num_;
};

std::ostream& operator<<(std::ostream& os, const MyInteger& rhs)
{
    os << rhs.num_;
    return os;
}

int main()
{
    MyInteger mint1{10};
    MyInteger mint2{30};
    // 10 + 30
    //MyInteger mint3 = mint1.add(mint2);
    MyInteger mint3 = mint1 + mint2;
    std::cout << mint3 << std::endl;
    operator<<(std::cout, mint3) << std::endl;
}
