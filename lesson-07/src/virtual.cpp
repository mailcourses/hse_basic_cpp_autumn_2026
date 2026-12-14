#include <iostream>

class IRanker
{
public:
    virtual void search() = 0;
    virtual void ranking() = 0;
    virtual void log(const std::string& message) = 0;
};

class BaseRanker : public IRanker
{
public:
    BaseRanker()
    {
        std::cout << "BaseRanker()" << std::endl;
    }

    virtual void search()
    {
        std::cout << "BaseRanker::search" << std::endl;
    }

    virtual void ranking()
    {
        std::cout << "BaseRanker::ranking" << std::endl;
    }

    virtual void log(const std::string& message)
    {
        std::cout << "BaseRanker::log: " << message << std::endl;
    }

    virtual ~BaseRanker()
    {
        std::cout << "~BaseRanker()" << std::endl;
    }
};

class VkMarketRanker : public BaseRanker
{
public:
    void ranking() override
    {
        std::cout << "VkMarket::ranking" << std::endl;
    }

    virtual void log(const std::string& message) override
    {
        std::cout << "VkMarket::log: " << message << std::endl;
    }

    void make_order()
    {
        std::cout << "VkMarket::make_order" << std::endl;
    }
};

class YoulaRanker : public BaseRanker
{
public:
    YoulaRanker() : nums_(new int32_t[1024])
    {
        std::cout << "YoulaRanker()" << std::endl;
    }

    void search()
    {
        std::cout << "YoulaRanker::search" << std::endl;
    }

    void ranking()
    {
        std::cout << "YoulaRanker::ranking" << std::endl;
    }

    ~YoulaRanker()
    {
        std::cout << "~YoulaRanker()" << std::endl;
        delete[] nums_;
    }
private:
    int* nums_;
};

BaseRanker* detectRanker(const std::string& project)
{
    if(project == "vk_market")
    {
        return new VkMarketRanker{};
    }
    if(project == "youla")
    {
        return new YoulaRanker{};
    }
    return new BaseRanker{};
}

struct Foo
{
    virtual void print()
    {
    }
};

void pipeline(IRanker* ranker)
{
    ranker->search();
    ranker->ranking();
    std::string message{"Some message"};
    ranker->log(message);

    VkMarketRanker* vk = dynamic_cast<VkMarketRanker*>(ranker);
    if (vk != nullptr)
    {
        vk->make_order();
    }
}

int main(int argc, char** argv)
{
    std::string project{argv[1]};
    BaseRanker* ranker = detectRanker(project);
    pipeline(ranker);
    std::cout << sizeof(Foo) << std::endl;
    delete ranker;

    return 0;
}

