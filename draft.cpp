#include <vector>
#include <chrono>

namespace bgs::time{

class StopWatch
{
public:
    void start();
    void finish();
    long long getRes() const;
    bool isFinish() const;
    // 中途打点接口
    void lap();

private:
    // 新增：起始时间戳，使用纳秒高精度时钟
    std::chrono::steady_clock::time_point _start_time;
    long long                               _res = 0LL;
    bool                                    _is_finish = false;
    std::vector<long long>                  _mid_results;

public:
    StopWatch() = default;
    ~StopWatch() = default;

    // 禁用拷贝
    StopWatch(const StopWatch& other) = delete;
    StopWatch& operator=(const StopWatch& other) = delete;

    // 移动构造，加上 noexcept
    StopWatch(StopWatch&& other) noexcept
    {
        _start_time    = std::move(other._start_time);
        _res           = other._res;
        _is_finish     = other._is_finish;
        _mid_results   = std::move(other._mid_results);

        // 源对象重置为合法状态
        other._res = 0;
        other._is_finish = false;
    }

    // 移动赋值，加上 noexcept、return *this、正确move other
    StopWatch& operator=(StopWatch&& other) noexcept
    {
        if(this == &other)
            return *this;   // 防止自移动
        
        _start_time    = std::move(other._start_time);
        _res           = other._res;
        _is_finish     = other._is_finish;
        _mid_results   = std::move(other._mid_results);

        other._res = 0;
        other._is_finish = false;
        return *this;
    }
};

}