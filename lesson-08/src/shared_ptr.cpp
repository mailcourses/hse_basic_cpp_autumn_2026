#include <string>
#include <iostream>

struct A
{
    void foo() &
    {
        std::cout << "lvalue" << std::endl;
    }

    void foo() &&
    {
        std::cout << "rvalue" << std::endl;
    }
};

void some_method(std::string& str)
{
}

void increment(long long&& a)
{
    ++a;
}

namespace my
{

class shared_ptr
{
public:
    using T = int;

    shared_ptr() = default;
    shared_ptr(T* ptr) : obj_(new wrapper(ptr, 1)) {}
    shared_ptr(const shared_ptr& rhs)
    {
        obj_ = rhs.obj_;
        obj_->counter += 1;
    }

    shared_ptr(shared_ptr&& rhs)
    {
        obj_ = rhs.obj_;
        rhs.obj_ = nullptr;
    }

    shared_ptr& operator=(const shared_ptr& rhs)
    {
        if (this == &rhs)
        {
            return *this;
        }
        destroy();
        obj_ = rhs.obj_;
        obj_->counter += 1;
        return *this;
    }

    shared_ptr& operator=(shared_ptr&& rhs)
    {
        if (this == &rhs)
        {
            return *this;
        }

        destroy();
        obj_ = rhs.obj_;
        rhs.obj_ = nullptr;
        return *this;
    }

    ~shared_ptr()
    {
        destroy();
    }

    size_t use_count() const
    {
        return obj_ ? obj_->counter : 0;
    }

private:
    void destroy()
    {
        if (!obj_)
            return;
        obj_->counter -= 1;
        if (obj_->counter == 0)
        {
            delete obj_->data;
            delete obj_;
        }
    }
private:
    struct wrapper
    {
        T* data{nullptr};
        size_t counter{0};
    };

    wrapper* obj_{nullptr};
};


}; // namespace my
int main()
{
    {
        my::shared_ptr sp1{new int{100500}};
        std::cout << sp1.use_count() << std::endl;
        my::shared_ptr sp2{sp1};
        std::cout << sp1.use_count() << std::endl;
        {
            my::shared_ptr sp4{new int{42}};
            sp4 = sp2 = sp1;
            sp4 = sp4;
        }
        std::cout << sp1.use_count() << std::endl;

        my::shared_ptr sp3{new int{-10}};
    }

    {
        my::shared_ptr sp1{new int{-10}};
        std::cout << sp1.use_count() << std::endl;
        my::shared_ptr sp2{std::move(sp1)};
        std::cout << sp1.use_count() << std::endl;
        std::cout << sp2.use_count() << std::endl;
        my::shared_ptr sp3{new int{42}};
        sp3 = std::move(sp2) = std::move(sp3);
    }

    std::string str{"Hello world"};
    some_method(str);

    A a;
    a.foo();
    A{}.foo();

    int b = 100;
    increment(b);
    std::cout << "b: " << b << std::endl;
}
