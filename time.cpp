#include"time.h"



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
time_t getFromEpoch(){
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
void printTimeFromEpoch(TimeUnit timeunit){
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
            std::cout<<"Years:"<<timeFromEpoch/(3600LL*24LL*30LL*12LL)<<std::endl;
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
long long getCurrentTime(TimeUnit timeunit,TimeType timetype){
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
std::string getCurTimebyString(TimeType timetype){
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
int main(){
    printTimeFromEpoch(TimeUnit::Milliseconds);
    auto time=getCurrentTime(TimeUnit::Hours,TimeType::Base);
    std::cout<<time<<std::endl;
    auto string=getCurTimebyString(TimeType::Local);
    std::cout<<string<<std::endl;
    TickClock<int,int> TC;
    std::function<void(int,int)> func=[](int a,int b){std::cout<<"a="<<a<<"b="<<b<<std::endl;
        std::cout.flush();};
    TC.set(func,12,13);
    TC.set_ire_args(1000.0,6000.0);
    TC.setMode(TickMode::IRE);
    TC.start();

    return 0;
}
