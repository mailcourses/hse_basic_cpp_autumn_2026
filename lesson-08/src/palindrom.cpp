// Дана строка из строчных латинских букв и пробелов.
// Проверьте, является ли она палиндромом без учета пробелов.
#include <cstddef>
#include <string>
#include <cassert>

bool isPalindrom(const std::string& str)
{
    if (str.empty())
        return true;
    size_t left = 0;
    size_t right = str.size() - 1;
    
    while (left < right) {
        
        if (isspace(static_cast<unsigned char>(str[left]))){
            ++left;
            continue;
        }
        
        if (isspace(static_cast<unsigned char>(str[right]))){
            --right;
            continue;
        }
        
        if (str[left] != str[right])
            return false;
        
        ++left;
        --right;
    }
    
    return true;
    
}

int main()
{
    assert(isPalindrom("") == true);
    assert(isPalindrom("    ") == true);
    assert(isPalindrom("a") == true);
    assert(isPalindrom("abba") == true);
    assert(isPalindrom("abbb2") == false);
    
}
