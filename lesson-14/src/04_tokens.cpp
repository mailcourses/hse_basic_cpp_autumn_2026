// Прочитать из файла input.txt каждый токен и вывести ТОП-3 самых частоупотребляемых токенов.
// Токены разделены пробелом.

#include <set>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <unordered_map>

using pair_t = std::pair<std::string, size_t>;

std::string str_tolower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(),
                // static_cast<int(*)(int)>(std::tolower)         // wrong
                // [](int c){ return std::tolower(c); }           // wrong
                // [](char c){ return std::tolower(c); }          // wrong
                   [](unsigned char c){ return std::tolower(c); } // correct
                  );
    return s;
}


std::vector<pair_t> top_tokens_from_file(const std::string& filename)
{
    std::ifstream fin (filename);

    if (!fin){
        std::cerr<<"Ошибка открытия файла";
        return {};
    }

    std::unordered_map<std::string, size_t> kv;
    std::string buf;

    while (fin >> buf)
    {
        if (kv.contains(buf)){
            ++kv[buf];
        }
        else{
            kv[buf] = 1;
        }
    }

    std::vector<pair_t> res;
    res.reserve(kv.size());

    const std::set<std::string> stopwords{"a", "an", "the", "this", "that", "on", "to", "in", "of"};
    for (const auto&[k, v]: kv){
        std::string lk{str_tolower(k)};
        if (!stopwords.contains(lk))
        {
            res.emplace_back(lk, v);
        }
    }

    std::sort(res.begin(), res.end(), [](const pair_t& a, const pair_t& b){
        return a.second > b.second;
    });

    res.resize(3);

    return res;
}

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " <filename>" << std::endl;
        return 1;
    }
    std::string filename{argv[1]};
    auto res = top_tokens_from_file(filename);
    for (const auto& [key, freq] : res)
    {
        std::cout << "key{" << key << "}, freq{" << freq << "}" << std::endl;
    }
}
