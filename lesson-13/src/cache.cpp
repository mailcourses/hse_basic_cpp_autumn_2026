#include <ctime>
#include <chrono>
#include <vector>
#include <future>
#include <cstdlib>
#include <optional>
#include <iostream>
#include <shared_mutex>
#include <unordered_map>

const size_t g_parallel_cnt = std::thread::hardware_concurrency();

template<class K, class V>
class ThreadSafeCache
{
public:
    ThreadSafeCache() = default;

    bool get(const K& key, std::optional<V>& value)
    {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        if (auto it = data_.find(key); it != data_.end())
        {
            value = std::make_optional(it->second);
            return true;
        }
        value = std::nullopt;
        return false;
    }

    bool set(const K& key, const V& value)
    {
        if (auto it = data_.find(key); it == data_.end())
        {
            std::unique_lock<std::shared_mutex> lock(mutex_);
            data_[key] = value;
            return true;
        }
        return false;
    }

    bool erase(const K& key)
    {
        if (auto it = data_.find(key); it != data_.end())
        {
            std::unique_lock<std::shared_mutex> lock(mutex_);
            data_.erase(key);
            return true;
        }
        return false;
    }
private:
    std::unordered_map<K, V> data_;
    std::shared_mutex mutex_;
};

ThreadSafeCache<std::string, int64_t> cache;

void reader()
{
    while(true)
    {
        std::optional<int64_t> value;
        bool success = cache.get("cat", value);
        if (success && value)
        {
            std::cout << "value: " << value.value() << std::endl;
        }
        else {
            std::cout << "not found" << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void writer()
{
    std::srand(std::time(0));
    while(true)
    {
        int32_t res = std::rand() % 10;
        if (res == 1) {
            cache.erase("cat");
        } else if (res == 2) {
            cache.set("cat", std::rand());
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

int main()
{
    std::vector<std::future<bool>> futures;

    auto reader_future = std::async(std::launch::async, reader);
    auto writer_future = std::async(std::launch::async, writer);
    reader_future.wait();
    writer_future.wait();
    return 0;
}
