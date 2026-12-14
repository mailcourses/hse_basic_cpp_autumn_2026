#include <string>
#include <cassert>
//. ()))
// (())(()) 
// )(
// (()))
int minAddToMakeValid(std::string s) {
    
    std::pair<size_t, size_t> brackets{0, 0};

    for (const char& elem: s){
        if (elem == ')')
        {
            if (brackets.first == 0)
                ++brackets.second;
            else
                --brackets.first;
        } 
        else if (elem == '(')
        {
            ++brackets.first;
        } 
    }
    
    return brackets.first + brackets.second;
}

int main()
{
    assert(minAddToMakeValid("()") == 0);
    assert(minAddToMakeValid(")(") == 2);
    assert(minAddToMakeValid("(()") == 1);
    assert(minAddToMakeValid("())") == 1);
    assert(minAddToMakeValid("(())(())") == 0);
}
