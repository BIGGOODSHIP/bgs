//策略模式
#include<memory>
class BaseStrategy{
    public:
    virtual ~BaseStrategy()=default;
    virtual double Caculate(const double price)=0;
};

class NormalStrategy:public BaseStrategy{
    double Caculate(const double price){
        return price;
    }  
};

class VipStrategy:public BaseStrategy{
    double Caculate(const double price){
        return price*0.9;
    }
};

class SVipStrategy:public BaseStrategy{
    double Caculate(const double price){
        return price* 0.8;
    }
};


class Order{
    private:
    std::unique_ptr<BaseStrategy> m_strategy;           //策略指针，选择哪种策略
    public:
    Order(std::unique_ptr<BaseStrategy> strategy)
    :m_strategy(std::move(strategy)){};

    ~Order()=default;

    std::unique_ptr<BaseStrategy>& GetPtr(){
        return m_strategy;
    }

    void change(std::unique_ptr<BaseStrategy> other){
        m_strategy=std::move(other);
    }
};