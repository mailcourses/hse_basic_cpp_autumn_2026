// Анаграм -- перестоновка букв в слове.
// кот ток

#include <unordered_map>
#include <cassert>
#include <iostream>
#include <vector>


using map_t = std::unordered_map<char, int64_t>;


map_t count_chars(const std::string &str){
    map_t kv;
    for (const char& ch: str){
        if (!kv.contains(ch)){
            kv[ch] = 1;
        }
        else{
            ++kv[ch];
        }
    }
    return kv;
}


bool is_anagram(const std::string &str1,
                const std::string &str2)
{
    if (str1.length() != str1.length()){
        return false;
    }
    
    if (str1.empty() && str2.empty()){
        return true;
    }
    
    map_t kv1 = count_chars(str1);
    map_t kv2 = count_chars(str2);

    return kv1 == kv2;
}

// "cat", "tcadcatv"
/*
{
}
*/

std::vector<size_t> find_all_anagrams(const std::string& text, const std::string& pattern)
{
    if (text.length() < pattern.length() || pattern.empty()){
        return {};
    }
    
    std::unordered_map<char, int64_t> kv = count_chars(pattern);
    
    for (size_t i = 0; i < pattern.size(); ++i){
        if (kv.contains(text[i])){
            --kv[text[i]];
        }
        if (kv[text[i]] == 0)
            kv.erase(text[i]);
    }

    std::vector<size_t> res;
    
    if (kv.empty()){
        res.push_back(0);
    }
    
    for (size_t i = pattern.size(); i < text.length(); ++i)
    {
        char first = text[i];
        if (kv.contains(first)){
            ++kv[first];
        }
        else if (!kv.contains(text[i])){
            kv[first] = 1;
        }
        if (kv[first] == 0)
            kv.erase(first);
        
        size_t pat_s = pattern.size();
        
        char last = text[i - pat_s];
        if (kv.contains(last)){
            --kv[last];
        }
        else if (!kv.contains(last)){
            kv[last] = -1;
        }
        
        if (kv[last] == 0)
            kv.erase(last);
        
    
        if (kv.empty()){
            res.push_back(i + 1 - pattern.length());
        }
    
    }
    
    
    return res;
}

int main()
{
    {
       assert(is_anagram("cat", "tca"));
       assert(!is_anagram("caat", "ttca"));
       assert(!is_anagram("abc", "def"));
       assert(!is_anagram("qwerty", "qwertyu"));
       assert(is_anagram("", ""));
       assert(!is_anagram("", "asd"));
       assert(!is_anagram("aads", "asd"));
    }
   
   assert(find_all_anagrams("cat", "tca") == std::vector<size_t>(1, 0));
   assert(find_all_anagrams("", "") == std::vector<size_t>{});
   assert(find_all_anagrams("", "asd") == std::vector<size_t>{});
   assert(find_all_anagrams("asd", "") == std::vector<size_t>{});
   
   assert(find_all_anagrams("tcadcatv", "cat") == std::vector<size_t>({0, 4}));
   assert(find_all_anagrams("ababa", "ab") == std::vector<size_t>({0, 1, 2, 3}));
   
   return 0;
}
