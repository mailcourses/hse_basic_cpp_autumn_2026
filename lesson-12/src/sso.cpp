#include <iostream>

namespace my
{

class string
{
public:
    string(const char* str) : capacity_(strlen(str))
    {
        if (use_stack())
        {
            std::cout << "Stack init" << std::endl;
            std::memcpy(stackbuf, str, capacity_);
        }
        else
        {
            std::cout << "Heap init" << std::endl;
            heapbuf.data_ = new char[capacity_];
            heapbuf.size_ = capacity_;
            std::memcpy(heapbuf.data_, str, capacity_);
        }
    }
private:
    size_t capacity_;

    union {
        struct
        {
            size_t size_;
            char* data_;
        } heapbuf;

        char stackbuf[sizeof(heapbuf)];
    };

    bool use_stack() const { return capacity_ < sizeof(heapbuf); }
};

} // namespace my

int main()
{
    my::string str1{"Hello world"};
    my::string str2{"Hello world again and again"};
}
