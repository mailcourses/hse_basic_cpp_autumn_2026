#include <iostream>

namespace X
{

struct A
{
    int x{0};
    int y{0};
};

/*std::ostream& operator<<(std::ostream& os, const A& a)
{
    os << "A(" << a.x << ", " << a.y << ")";
    return os;
}*/

} // namespace X

namespace SpaceX
{

std::ostream& operator<<(std::ostream& os, const X::A& a)
{
    os << "A(" << a.x << ", " << a.y << ")";
    return os;
}

} // namespace SpaceX

int main()
{
    X::A a;
    //std::cout << a << std::endl;
    SpaceX::operator<<(std::cout, a) << std::endl;
}
