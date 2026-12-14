#include <vector>
#include <string>
// s = "cat"
// indicies = [1,0,2]
// act
std::string restoreString(std::string s, std::vector<int>& indices)
{
    std::string r = s;
    for(std::size_t i = 0; i < indices.size(); ++i){
        r[i] = s[indices[i]];
    }
    return r;
}
