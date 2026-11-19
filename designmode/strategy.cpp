#include"strategy.h"
#include<iostream>
#include"../framework.h"


#if 0
int main(){
    CHANGE_TERMINAL
    auto strategy1=std::make_unique<VipStrategy>();
    auto strategy2=std::make_unique<NormalStrategy>();
    auto strategy3=std::make_unique<SVipStrategy>();
    //vip用户策略
    Order order(std::move(strategy1));
    double price=order.GetPtr()->Caculate(100);
    std::cout<<"价格是:"<<price<<std::endl;
    //普通用户策略
    order.change(std::move(strategy2));
    price=order.GetPtr()->Caculate(100);
    std::cout<<"价格是:"<<price<<std::endl;
    //SVIP用户策略
    order.change(std::move(strategy3));
    price=order.GetPtr()->Caculate(100);
    std::cout<<"价格是:"<<price<<std::endl;



}
#endif