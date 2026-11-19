#include"producer_consumer_pattern.h"
#include<functional>
#include<iostream>
workers _workers;
shared_resource* sr=new shared_resource();
Task the_task=[](int index){
    std::cout<<"任务执行中...这是任务"<<index<<std::endl;
};

void create_workers(size_t pro_num,size_t con_num){
    for(int i=0;i<pro_num;i++){
        _workers.producers.emplace_back(std::make_unique<Producer>(sr,the_task));
    }
    for(int i=0;i<con_num;i++){
        _workers.consumers.emplace_back(std::make_unique<Consumer>(sr));
    }
}

void start(){
    sr->_running=true;
    std::cout<<"===生产者消费者设计模式演示开始==="<<std::endl;
    create_workers(10,10);
}
/*
int main(){
    system("chcp 65001 > nul"); 
    start();
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));
    sr->_running=false;
    sr->_cv.notify_all();
    return 0;
}
*/

