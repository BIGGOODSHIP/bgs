//观察者模式
#include<vector>
#include<algorithm>
#include<iostream>
#include"../framework.h"
//观察者
class Observer{
    public:
    virtual ~Observer()=default;
    virtual void OnNotify()=0;   //收到通知
};

//被观察的主题
class Subject{
    public:
    virtual ~Subject()=default;
    virtual void Notify()=0;    //通知所有关联的观察者
    virtual void add(Observer* observer)=0;       //增加观察者
    virtual void del(Observer* observer)=0;       //删去观察者
    std::vector<Observer*> Observers;   //维护一个观察者名单
};


//具体实现,例子天气预报
class WeatherStation:public Subject{
    private:
    double temporature=0.0;
    public:
    void add(Observer* observer){
        Observers.push_back(observer);
    }
    void del(Observer* observer){
        auto it=std::find(Observers.begin(),Observers.end(),observer);
        Observers.erase(it);
    }

    void Notify(){
        for(auto& Obs:Observers){
            Obs->OnNotify();
        }
    }
    void ChangeTem(const double& tem){
        temporature=tem;
        Notify();
    }
    double GetTem(){
        return temporature;
    }
};


//观察者具体类型-电视
class TV:public Observer{
    private:
    std::string name;
    public:
    TV(const std::string name):name(name){};
    void OnNotify(){
        std::cout<<"电视台"<<name<<"收到天气预报通知"<<std::endl;
    }
    
};