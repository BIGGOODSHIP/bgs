#pragma once

#ifndef TIME_H
#define TIME_H

/******************************************************************************
 time.h
这是bgs库里面的time相关头文件，内含time相关聚合体，
TickClock时钟模板类,实现定时或不定时完成函数功能。
TimeChain时间链类，实现顺序执行任务,可以设置时间间隔。
StopWatch秒表类，实现高精度计时，可以设置时间单位。




以及时间相关的自由函数,用于便利开发过程时间相关的调用


*******************************************************************************/

#include<iostream>
#include<chrono>
#include<string>
#include<ctime>
#include<functional>
#include<tuple>
#include<thread>
#include<random>
#include<atomic>
#include<mutex>
#include<list>
#include<unordered_map>
#include<vector>


//********************TimeClock模板类 时钟************************************ */
/**************************************************************************** */
/**************************************************************************** */

//*************************************************************************** */
//TickClock使用说明
//TickClock类start()前要求参数设置完毕，中途读写参数会造成静默UB，
//setTime,setWork等不能再start()后再调用
//start()后只能finish()操作

// - - - - - - - - - - - - 
//*************************************************************************** */
namespace bgs::time{

    // 时间单位：指定要获取/打印的时间以什么粒度表示
    enum class TimeUnit{
        Milliseconds,   // 毫秒
        Seconds,        // 秒
        Minutes,        // 分钟
        Hours,          // 小时
        Days,           // 天
        Months,         // 月
        Years,          // 年
    };

    // 时间类型：区分“基准时间”和“本地时间”（主要体现在小时上）
    enum class TimeType{
        Base,   // 基准时间（UTC 时间）
        Local,  // 本地时间
    };


    // 时钟工作模式：决定 TickClock 按什么节奏触发任务
    enum class TickMode{
        REG,    // 固定间隔（regular intervals）
        IRE,    // 不规则间隔（irregular intervals）
    };

    // 模板类 TickClock
    // 一个定时器：按设定的时间间隔周期性地执行某个任务。
    // Args... 是任务函数的参数类型，可传入任意个数、任意类型的参数。
    template<typename ...Args>
    class TickClock{
    public:
        void start();                                                    // 启动时钟，开始周期性工作
        void finish();                                                   // 结束时钟，停止工作
        void setTime(const long long& interval);                         // 设置间隔时间（单位：毫秒）
        void setWork(std::function<void(Args...)> work);                 // 设置这个时钟需要执行的任务函数
        void setMode(const TickMode& mod);                               // 设置时钟的工作模式
        bool isRunning();                                                // 查询时钟当前是否正在运行
        void doWork();                                                   // 执行 _work 中保存的任务
        void setArgsTuple(Args&&...args);                                // 把要传给任务函数的参数打包成元组 _tp

        void set(std::function<void(Args...)> work,Args&&...args);      // 一次性设置任务函数及其参数
        void set_ire_args(const double& min,const double& max);         //设置ire模式下面的最大值和最小值

        void run();                                                     //时钟分配给线程的run函数

    private:
        long long                                   _time;      // 间隔时间（毫秒）
        std::function<void(Args...args)>            _work;      // 要执行的任务函数
        std::tuple<Args...>                         _tp;        // 任务函数的参数元组
        TickMode                                    _mod;       // 工作模式
        std::atomic<bool>                           _isrunning; // 运行状态标志：true 表示运行中
        std::mt19937 _gen{ std::random_device{}() };            //随机引擎，只创建一次，由随机数生成器作为种子就地构造
        std::uniform_real_distribution<double>      _dist;      //分布器，用于调用随机引擎从而诞生高质量随机数，默认构造是[0.0, 1.0]
        double                                      _random_max=1000.0;      //随机模式下最大值
        double                                      _random_min=0.0;         //随机模式下最小值

        std::thread                                 _t;             //保管该时钟对应线程



    public:
        // 构造函数：默认间隔 1000 毫秒、模式 REG、未运行，任务为空操作
        TickClock():_time(1000),_mod(TickMode::REG)
        ,_isrunning(false),_tp()
        {
            _work=[](Args...){};
        }

        // 析构函数：结束时钟
        ~TickClock(){
            finish();
        }
        // 禁止拷贝构造和拷贝赋值
        // 一个时钟只允许存在一份
        TickClock(const TickClock& other)=delete;
        TickClock& operator=(const TickClock& other)=delete;

        // 移动构造和移动赋值
        //禁止
        TickClock(TickClock&& other)=delete;
        TickClock& operator=(TickClock&& other)=delete;

    };


};//bgs::time 声明结束




//模板类TimeClock的成员函数实现:




// 设置间隔时间（毫秒）
template<typename ...Args>
void bgs::time::TickClock<Args...>::setTime(const long long& interval){
    this->_time=interval;
}

// 设置工作模式
template<typename ...Args>
void bgs::time::TickClock<Args...>::setMode(const bgs::time::TickMode& mode){
    this->_mod=mode;
}

// 查询是否正在运行
template<typename ...Args>
bool bgs::time::TickClock<Args...>::isRunning(){
    return this->_isrunning;
}

// 设置任务函数
template<typename ...Args>
void bgs::time::TickClock<Args...>::setWork(std::function<void(Args...)> work){
    this->_work=std::move(work);
}

// 将参数打包成元组保存
template<typename ...Args>
void bgs::time::TickClock<Args...>::setArgsTuple(Args&&... args){
    this->_tp=std::make_tuple(std::forward<Args>(args)...);
}

// 一次性设置任务函数和它的参数
template<typename ...Args>
void bgs::time::TickClock<Args...>::set(std::function<void(Args...)> work,Args&&...args){
    setWork(std::move(work));
    setArgsTuple(std::forward<Args>(args)...);
}

// 执行任务：若 _work 有效则用元组里的参数调用它，否则提示函数无效
template<typename ...Args>
void bgs::time::TickClock<Args...>::doWork(){
    if(_work){
        std::apply(_work,_tp);
    }
    else{
        std::cout<<"invalid function"<<std::endl;
    }
    
}

//修改时钟的随机范围，最大值和最小值
template<typename ...Args>
void bgs::time::TickClock<Args...>::set_ire_args(const double& min,const double& max){
    _random_min=min;
    _random_max=max;
}


template<typename ...Args>
void bgs::time::TickClock<Args...>::start(){
    if(_isrunning){
        return;
    }
    _isrunning=true;
    _t=std::thread(&TickClock<Args...>::run,this);
}

//时钟分配给线程的run函数
// 循环检测时间间隔，每隔 _time 毫秒执行一次任务。
// 每次循环先计算距离上次触发过了多久，达到间隔就 doWork() 并重置计时起点；
// 循环内每次休眠 10 毫秒以避免空转占用 CPU。
template<typename ...Args>
void bgs::time::TickClock<Args...>::run(){
    if(_mod==TickMode::REG){
        auto begin = std::chrono::steady_clock::now();      // 计时起点
        auto interval = std::chrono::milliseconds{_time};   // 目标间隔（毫秒）
        while(_isrunning){
            auto now = std::chrono::steady_clock::now();    // 当前时间点

            auto delta = now - begin;                       // 距离上次触发已经过去多久

            if(delta >= interval)
            {
                doWork();           // 到时间了，执行任务
                begin = now;        // 重置计时起点
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10)); // 短暂休眠，避免忙等
        }
    }
    else if(_mod==TickMode::IRE){
        _dist.param(typename decltype(_dist)::param_type{_random_min,_random_max});
        auto begin = std::chrono::steady_clock::now();      // 计时起点
        double interval=_dist(_gen);
        std::chrono::duration<double, std::milli> targetDuration=
         std::chrono::duration<double, std::milli>{ interval};

        while(_isrunning){
            auto now = std::chrono::steady_clock::now();    // 当前时间点

            auto delta = now - begin;                       // 距离上次触发已经过去多久

            if(delta >= targetDuration)
            {
                doWork();           // 到时间了，执行任务
                begin = now;        // 重置计时起点
                interval = _dist(_gen);       
                targetDuration = std::chrono::duration<double, std::milli>{ interval};
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10)); // 短暂休眠，避免忙等
        }
    }            
}

// 结束时钟：把运行状态标志置为 false，让 start() 中的循环退出
template<typename ...Args>
void bgs::time::TickClock<Args...>::finish(){
    _isrunning=false;
    if(_t.joinable()){
        _t.join();
    }
}
/**************************************************************************** */
/**************************************************************************** */


//*************************TimeChain类 时间链 ******************************** */
/**************************************************************************** */
/**************************************************************************** */
namespace bgs::time{

    //类TicmChain：
    //时间链，一个顺序存储执行函数的链表，可以通过成员函数启动从而依次执行任务
    class TimeChain{
        public:
            long long getNum();                                                              //获取目前任务个数
            void setTime(const long long time);                                              //设置任务间时间间隔
            void start();                                                                    //开始运行
            void setTask(const size_t index,std::function<void()> func);                  //设置时间链内某处的任务
            void insertTask(const size_t index,std::function<void()> func);               //时间链内部指定位置插入任务
            void delTask(const size_t index);                                             //删除指定位置一个任务
            void addTask(std::function<void()>);                                             //链尾加入新任务
            void popTask();                                                                  //去除链尾任务

        private:
            /*long long                                   _num;               //任务个数           已弃用*/
            long long                                   _time;              //时间间隔(毫秒)
            std::list<std::function<void()>>            _task_list;         //维护的任务链


        public:
            TimeChain():_time(1000){};
            ~TimeChain(){};

            TimeChain(const TimeChain& other):_time(other._time){
                _task_list=other._task_list;
            }
            TimeChain& operator=(const TimeChain& other){
                if(this==&other){
                    return *this;
                }
                _task_list=other._task_list;
                _time=other._time;
                return *this;
            }

    };

};//bgs::time 声明结束
/**************************************************************************** */
/**************************************************************************** */


//************************StopWatch类 秒表 *********************************** */
/**************************************************************************** */
/**************************************************************************** */

namespace bgs::time{

    enum class SWTimeUnit{
    NANOSECONDS,
    MILLISECONDS,
    SECONDS,
};

    //类StopWatch:
    //秒表，一个用于精准计时的类
    class StopWatch{
        public:
            void start();                                   //秒表开始计时
            void finish();                                  //秒表停止计时
            long long getResult()const;                     //获取最后一个所测时间结果值
            bool isRunning()const;                          //获取秒表是否在运行的值
            void lap();                                     //中途打点接口
            std::vector<long long> getMidResults()const;    //获取计时结果集接口    
            void reset();                                   //重置整个秒表      
            void setUnit(const SWTimeUnit timeunit);                                 //设置时间单位



        private:
            long long                               _res=0LL;           //测量结果值
            bool                                    _is_running=false;  //秒表是否在云翔
            std::vector<long long>                  _mid_results;       //中途记录下的测量结果值
            std::chrono::steady_clock::time_point   _start_time;        //使用纳秒高精度时钟记录起始时间戳
            SWTimeUnit                              _timeunit=SWTimeUnit::MILLISECONDS;          //时间单位


        public:
            StopWatch()=default;
            ~StopWatch(){
                finish();
            };

            StopWatch(const StopWatch& other)=delete;
            StopWatch& operator=(const StopWatch& other)=delete;

            StopWatch(StopWatch&& other)noexcept{
                _res=other._res;
                _is_running=other._is_running;
                _mid_results=std::move(other._mid_results);
                _start_time=other._start_time;
                _timeunit=other._timeunit;

                other._res=0LL;
                other._is_running=false;
            }
            StopWatch& operator=(StopWatch&& other)noexcept{
                if(this==&other){
                    return *this;
                }
                _res=other._res;
                _is_running=other._is_running;
                _mid_results=std::move(other._mid_results);
                _start_time=other._start_time;
                _timeunit=other._timeunit;

                other._res=0LL;
                other._is_running=false;

                return *this;
            }


    };














};//bgs::time 声明结束


//自由函数
namespace bgs::time{

    time_t getFromEpoch();

    void printTimeFromEpoch(TimeUnit timeunit);

    long long getCurrentTime(TimeUnit timeunit,TimeType timetype);

    std::string getCurTimebyString(TimeType timetype);

}
#endif
