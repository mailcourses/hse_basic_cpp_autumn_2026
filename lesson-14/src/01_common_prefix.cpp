/*
Напишите функцию для вычисления наибольшего общего префикса строк, переданных в
векторе words:
std::string common_prefix(const std::vector<std::string>& words);
Например, для пустого вектора функция должна вернуть пустую строку,
а для вектора из строк "apple", "apricot" и "application" — строку "ap".
{
 "apple",
 "apricot",
 "application"
}
*/

#include <cassert>
#include <string>
#include <vector>

std::string common_prefix(const std::vector<std::string>& words)
{
    if (words.empty())
        return "";
        
    const std::string& first = words[0];
    
    for (std::size_t i = 0; i < first.size(); ++i)
    {
        for (std::size_t j = 0; j < words.size(); ++j)
        {
            if (i >= words[j].size() || words[j][i] != first[i])
                return first.substr(0, i);
        }
    }
    
    return first;
}

int main()
{
    {
        const auto& actual = common_prefix({"apple", "apricot", "application"});
        assert(actual == "ap");
    }
    
    {
        const auto& actual = common_prefix({"cat", "dog", "ape"});
        assert(actual == "");
    }
    
    {
        const auto& actual = common_prefix({"apple", "apple", "apple"});
        assert(actual == "apple");
    }
    
    {
        const auto& actual = common_prefix({"apple", "apple", "app"});
        assert(actual == "app");
    }
}
