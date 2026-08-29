#include"time.h"
#include<windows.h>

//********************************************************************************
// 函数名：getFromEpoch
// 功能：获取从纪元（1970-01-01 00:00:00 UTC）起至当前时刻的秒数。
//
// 参数：无
//
// 返回值：
//   time_t —— 当前时刻的纪元秒数（Unix 时间戳）。
//
// 说明：
//   内部使用 std::chrono::system_clock 获取系统时钟的当前时间点，
//   再通过 to_time_t 转换为 C 风格的 time_t 类型返回。
//********************************************************************************
time_t bgs::time::getFromEpoch(){
    auto now=std::chrono::system_clock::now();
    std::time_t time=std::chrono::system_clock::to_time_t(now);
    return time;
}


//********************************************************************************
// 函数名：printTimeFromEpoch
// 功能：按指定的时间单位打印自纪元以来的时间，结果为近似值。
//
// 参数：
//   @param timeunit —— 想要打印的时间单位（TimeUnit 枚举）。
//                     支持：毫秒 / 秒 / 分 / 时 / 天 / 月 / 年。
//
// 返回值：无（直接向标准输出打印一行结果）。
//
// 说明：
//   月按 30 天、年按 365 天近似换算，因此是“近似值”。
//   若传入的时间单位非法，则打印 "timeunit error!"。
//********************************************************************************
void bgs::time::printTimeFromEpoch(TimeUnit timeunit){
    time_t timeFromEpoch=getFromEpoch();
    switch(timeunit){
        case TimeUnit::Milliseconds:
            std::cout<<"Milliseconds:"<<timeFromEpoch*1000LL<<std::endl;
            break;
        case TimeUnit::Seconds:
            std::cout<<"Seconds:"<<timeFromEpoch<<std::endl;
            break;
        case TimeUnit::Minutes:
            std::cout<<"Minutes:"<<timeFromEpoch/60LL<<std::endl;
            break;
        case TimeUnit::Hours:
            std::cout<<"Hours:"<<timeFromEpoch/3600LL<<std::endl;
            break;
        case TimeUnit::Days:
            std::cout<<"Days:"<<timeFromEpoch/(3600LL*24LL)<<std::endl;
            break;
        case TimeUnit::Months:
            std::cout<<"Months:"<<timeFromEpoch/(3600LL*24LL*30LL)<<std::endl;
            break;
        case TimeUnit::Years:
            std::cout<<"Years:"<<timeFromEpoch/(3600LL*24LL*365LL)<<std::endl;
            break;
        default:
            std::cout<<"timeunit error!"<<std::endl;
            break;
    }
}


//********************************************************************************
// 函数名：getCurrentTime
// 功能：获取当前时间的某个分量（年/月/日/时/分/秒）。
//
// 参数：
//   @param timeunit —— 想要获取的时间分量（TimeUnit 枚举）。
//   @param timetype —— 时间类型（TimeType 枚举），主要在“小时”上区分：
//                      Base  表示基准时间（UTC），Local 表示本地时间。
//
// 返回值：
//   long long —— 对应时间分量的整数值；若时间单位非法则返回 -1。
//
// 说明：
//   示例：timeunit=Years  -> 2026；timeunit=Months -> 8（八月）；
//         timeunit=Days   -> 25；   timeunit=Hours  -> 本地小时数。
//   年需要加 1900、月需要加 1，因为 struct tm 中 tm_year 从 1900 起算、
//   tm_mon 从 0（一月）起算。
//********************************************************************************
long long bgs::time::getCurrentTime(TimeUnit timeunit,TimeType timetype){
    long long res=0;
    time_t timeFromEpoch=getFromEpoch();
    time_t& tfe=timeFromEpoch;
    tm* tm=gmtime(&tfe);          // 先用 UTC 时间解析出 tm 结构
    switch(timeunit){
        case TimeUnit::Years:{
            int year=tm->tm_year+1900;
            res=(int)year;
            break;
        }
        case TimeUnit::Months:{
            int month=tm->tm_mon+1;
            res=month;
            break;
        }
        case TimeUnit::Days:{
            int day=tm->tm_mday;
            res=day;
            break;
        }
        case TimeUnit::Hours:{
            if(timetype==TimeType::Base){
                // 基准时间（UTC）的小时
                int hour=tm->tm_hour;
                res=hour;
                break;
            }
            else if(timetype==TimeType::Local){
                // 本地时间的小时
                auto time=std::time(nullptr);
                std::tm* localTm=localtime(&time);
                int hour=localTm->tm_hour;
                res=hour;
                break;
            }
            break;  // 兜底：避免落入下方 Minutes 分支

        }
        case TimeUnit::Minutes:{
            int min=tm->tm_min;
            res=min;
            break;
        }
        case TimeUnit::Seconds:{
            int sec=tm->tm_sec;
            res=sec;
            break;
        }
        default:{
            std::cout<<"timeunit error!"<<std::endl;
            return -1;
        }
    }
    return res;
}


//********************************************************************************
// 函数名：getCurTimebyString
// 功能：以字符串形式返回当前时间。
//
// 参数：
//   @param timetype —— 时间类型（TimeType 枚举），决定“小时”用基准还是本地时间。
//
// 返回值：
//   std::string —— 格式为 "年-月-日|时:分:秒" 的字符串。
//
// 说明：
//   年、月、日、分、秒均按基准时间（UTC）取，小时按 timetype 决定。
//   示例返回值："2026-8-25|20:55:18"。
//********************************************************************************
std::string bgs::time::getCurTimebyString(TimeType timetype){
    std::string time="";
    std::string year={};
    std::string month={};
    std::string day={};
    std::string hour={};
    std::string minute={};
    std::string second={};

    year=std::to_string(getCurrentTime(TimeUnit::Years,TimeType::Base));
    month=std::to_string(getCurrentTime(TimeUnit::Months,TimeType::Base));
    day=std::to_string(getCurrentTime(TimeUnit::Days,TimeType::Base));
    minute=std::to_string(getCurrentTime(TimeUnit::Minutes,TimeType::Base));
    second=std::to_string(getCurrentTime(TimeUnit::Seconds,TimeType::Base));
    if(timetype==TimeType::Base){
        hour=std::to_string(getCurrentTime(TimeUnit::Hours,TimeType::Base));
    }
    else if(timetype==TimeType::Local){
        hour=std::to_string(getCurrentTime(TimeUnit::Hours,TimeType::Local));
    }
    std::string res(year+"-"+month+"-"+day+"|"+hour+":"+minute+":"+second);
    return res;
}








/**************************************************************************** */
/**************************************************************************** */

//TimeChain的成员函数cpp实现

//获取当前任务个数
long long bgs::time::TimeChain::getNum(){
    return this->_task_list.size();
}

//设置执行任务相隔时间
void bgs::time::TimeChain::setTime(const long long time){
    this->_time=time;
}

//在指定位置插入任务
void bgs::time::TimeChain::insertTask(const size_t index, std::function<void()> func){
    if(_task_list.size()==0){
        std::cout<<"error for list index"<<std::endl;
        return;
    }
    else if(index>_task_list.size()-1||index<-1){
        std::cout<<"error for list index"<<std::endl;
        return;
    }
    auto task=func;
    auto it=_task_list.begin();
    for(long long i=0;i<index;i++){
        it++;
    }
    _task_list.insert(it,task);

}

//删除指定位置的任务
void bgs::time::TimeChain::delTask(const size_t index){
    if(_task_list.size()==0){
        std::cout<<"error for list index"<<std::endl;
        return;
    }
    else if(index>_task_list.size()-1||index<-1){
        std::cout<<"error for list index"<<std::endl;
        return;
    }
    auto it=_task_list.begin();
    for(long long i=0;i<index;i++){
        it++;
    }
    _task_list.erase(it);

}

//链尾部增加新任务
void bgs::time::TimeChain::addTask(std::function<void()> func){
    _task_list.push_back(func);
}

//链尾部删除任务
void bgs::time::TimeChain::popTask(){
    _task_list.pop_back();
}

//修改指定位置的任务
void bgs::time::TimeChain::setTask(const size_t index,std::function<void()> func){
    if(_task_list.size()==0){
        std::cout<<"error for list index"<<std::endl;
        return;
    }
    else if(index>_task_list.size()-1||index<-1){
        std::cout<<"error for list index"<<std::endl;
        return;
    }
    auto it=_task_list.begin();
    for(long long i=0;i<index;i++){
        it++;
    }
    *it=std::move(func);
}

//时间链开始工作
void bgs::time::TimeChain::start(){
    auto interval = std::chrono::milliseconds{_time};
    auto it=_task_list.begin();
    long long downnum=0;
    auto begin=std::chrono::steady_clock::now();
    while(downnum<this->getNum()){
        auto now=std::chrono::steady_clock::now();

        auto delta = now - begin;
        if(delta>=interval){
            (*it)();
            it++;
            begin=now;
            downnum++;
        }
        Sleep(10);
    }
}

/**************************************************************************** */
/**************************************************************************** */




/**************************************************************************** */
/**************************************************************************** */

//StopWatch的成员函数cpp实现

//启动秒表
void bgs::time::StopWatch::start(){
    if(_is_running)
        return;
    this->reset();
    _is_running=true;
    _start_time=std::chrono::steady_clock::now();
}

//结束秒表，获得一个最终计时
void bgs::time::StopWatch::finish(){
    if(!_is_running)
        return;
    auto now=std::chrono::steady_clock::now();
    auto delta=now-_start_time;
    switch(_timeunit){
        case SWTimeUnit::MILLISECONDS:{
            _res=std::chrono::duration_cast<std::chrono::milliseconds>(delta).count();
            break;
        }
        case SWTimeUnit::NANOSECONDS:{
            _res=std::chrono::duration_cast<std::chrono::nanoseconds>(delta).count();
            break;
        }
        case SWTimeUnit::SECONDS:{
            _res=std::chrono::duration_cast<std::chrono::seconds>(delta).count();
            break;
        }
        default:{
            std::cout<<"StopWatch time unit error!"<<std::endl;
            return;
        }    
    }
    _is_running=false;
}

//获取最终计时
long long bgs::time::StopWatch::getResult()const{
    return _res;
}

//获取秒表运行状态
bool bgs::time::StopWatch::isRunning()const{
    return _is_running;
}

//中途打点，记录一个中途计时存到内部midresults容器内
void bgs::time::StopWatch::lap(){
    if(!_is_running)
        return;
    auto now=std::chrono::steady_clock::now();
    auto delta=now-_start_time;
    long long _mid_res;
    switch(_timeunit){
        case SWTimeUnit::MILLISECONDS:{
            _mid_res=std::chrono::duration_cast<std::chrono::milliseconds>(delta).count();
            break;
        }
        case SWTimeUnit::NANOSECONDS:{
            _mid_res=std::chrono::duration_cast<std::chrono::nanoseconds>(delta).count();
            break;
        }
        case SWTimeUnit::SECONDS:{
            _mid_res=std::chrono::duration_cast<std::chrono::seconds>(delta).count();
            break;
        }
        default:{
            std::cout<<"StopWatch time unit error!"<<std::endl;
            return;
        }    
    }
    _mid_results.emplace_back(_mid_res);
}

//获取midreuslts结果集
std::vector<long long> bgs::time::StopWatch::getMidResults()const{
    return _mid_results;
}

//重置整个秒表
void bgs::time::StopWatch::reset(){
    _res=0LL;
    _is_running=false;
    _mid_results.clear();
    _start_time = std::chrono::steady_clock::time_point{};
}

//设置时间单位
void bgs::time::StopWatch::setUnit(const SWTimeUnit timeunit){
    _timeunit=timeunit;
}


/**************************************************************************** */
/**************************************************************************** */
















//********************************************************************************
// 函数名：main
// 功能：测试入口，依次演示本文件中的各个时间函数，以及 TickClock 定时器的用法。
//
// 说明：
//   1. 打印自纪元以来的毫秒数；
//   2. 打印当前 UTC 小时数；
//   3. 打印本地时间的完整字符串；
//   4. 创建一个 TickClock<int,int>，设置任务函数、参数、间隔（1000 毫秒）与
//      固定间隔模式 REG，然后启动。启动后每隔 1 秒执行一次任务函数。
//********************************************************************************

/*
using namespace bgs::time;
void test1(){
    TickClock<int,int> TC;
    std::function<void(int,int)> func=[](int a,int b){std::cout<<"a="<<a<<"b="<<b<<std::endl;
    std::cout.flush();};
    TC.set(func,12,13);
    TC.set_ire_args(5.0,6000.0);
    TC.setMode(TickMode::IRE);
    TC.start();
    int i=0;
    while(1){
        i++;
        Sleep(250);
        if(i>=30){
            TC.finish();
            std::cout<<"TC已结束"<<std::endl;
            break;
        }
    }
}



void func1(int arg1,int arg2){
    std::cout<<"1="<<arg1<<" and 2="<<arg2<<std::endl;
}
void func2(std::string name){
    std::cout<<"I am "<<name<<std::endl;
}
void test2(){
    std::function<void()> a1=[](){
        func1(11,21);
    };
    std::function<void()> a2=[](){
        func2("baohaofan");
    };

    TimeChain TC;
    TC.addTask(a1);
    TC.addTask(a2);
    TC.setTime(2500);
    TC.popTask();
    TC.start();
}

void test3(){
    StopWatch SW;
    SW.setUnit(SWTimeUnit::MILLISECONDS);
    for(int i=0;i<999;i++){
        if(i==1){
            SW.start();
        }
        if(i%15==0){
            SW.lap();
        }
        std::cout<<"很奶很奶"<<std::endl;
        Sleep(2);
    }
    SW.finish();
    std::cout<<SW.getResult()<<std::endl;
    for(int i=0;i<SW.getMidResults().size();i++){
        std::cout<<SW.getMidResults().at(i)<<std::endl;
    }
}

*/




/*int main(){
    printTimeFromEpoch(TimeUnit::Milliseconds);
    auto time=getCurrentTime(TimeUnit::Hours,TimeType::Base);
    std::cout<<time<<std::endl;
    auto string=getCurTimebyString(TimeType::Local);
    std::cout<<string<<std::endl;
    test1(); //TickClock

    test2();//TimeChain

    test3();//StopWatch
    while(1);
    return 0;
}
*/

