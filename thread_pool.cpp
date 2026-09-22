#include "thread_pool.h"

//提交任务函数
void bgs::thread_pool::Thread_Pool::submit(TASK task)
{
    std::unique_lock<std::mutex> lk(mutex_);
    if(!_is_running)
    {
        // 线程池已经关闭,return,禁止提交新任务
        return;
    }
    task_queue_.push(std::move(task));
    cv_.notify_one();
}

//线程池内每个线程持有的循环拿去任务函数,具体工作函数又工作函数自身实现
void bgs::thread_pool::Thread_Pool::work_loop()
{
    while(_is_running){
        std::unique_lock<std::mutex> lk(mutex_);
        //线程进入休眠，释放锁
        cv_.wait(lk,[this]{
            return !task_queue_.empty()||!_is_running;
        });
        if(!_is_running&&task_queue_.empty()){
            break;
        }
        auto task=std::move(task_queue_.front());
        task_queue_.pop();
        lk.unlock();

        task();

    }
}

void bgs::thread_pool::Thread_Pool::start()
{
    _is_running=true;
    cv_.notify_all();
}

// 线程池关闭函数,释放资源
void bgs::thread_pool::Thread_Pool::close()
{
    {
        std::unique_lock<std::mutex> lk(mutex_);
        _is_running=false;
        cv_.notify_all();
    }
    //保留剩余任务模式，若不保留，增加以下代码
    /*while(!task_queue_.empty()){
        task_queue_.pop();
    }
    */

    for(int i=0;i<_thread_num;i++){
        if(thread_pool_[i].joinable())
        {
            thread_pool_[i].join();
        }
    }
    
}

/*void bgs::thread_pool::Thread_Pool::set(size_t thread_num)
{
    if(thread_num<=0){
        std::cout<<"error for thread_num"<<std::endl;
        return;
    }
    else if(thread_num<_thread_num){
        for(int i=0;i<_thread_num-thread_num;i++){
            thread_pool_.pop_back();
        }
    }
    else if(thread_num>_thread_num){
        for(int i=0;i<thread_num-_thread_num;i++){
            thread_pool_.pop_back();
        }
    }
    else{
        return;
    }
}
*/

//线程池构造函数
bgs::thread_pool::Thread_Pool::Thread_Pool(int thread_num)
{
    if(thread_num<=0){
        std::cout<<"thread_num err in struct functioin"<<std::endl;
    }
    _thread_num=thread_num;
    for(int i=0;i<thread_num;i++){
        thread_pool_.emplace_back(std::thread(&Thread_Pool::work_loop, this));
    }
}

bgs::thread_pool::Thread_Pool::~Thread_Pool()
{
    close();
}

//测试处*****************************************************************
std::mutex print_mtx; // 打印互斥锁

void test()
{
    std::cout << "===== 线程池测试开始 =====" << std::endl;

    bgs::thread_pool::Thread_Pool pool(4);
    std::cout << "创建线程池完成，调用 start() 启动线程池\n";
    pool.start();

    for (int i = 0; i < 10; ++i)
    {
        pool.submit([i]()
        {
            std::lock_guard<std::mutex> lock(print_mtx);
            std::cout << "任务[" << i << "] 开始执行，线程ID：" << std::this_thread::get_id() << std::endl;
        });
        // 模拟耗时任务，放到锁外面！！不要锁sleep
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        {
            std::lock_guard<std::mutex> lock(print_mtx);
            std::cout << "任务[" << i << "] 执行完毕，线程ID：" << std::this_thread::get_id() << std::endl;
        }
    }

    std::cout << "所有任务提交完成\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(1200));

    std::cout << "\n>>> 准备调用 close() 关闭线程池 <<<\n";
    pool.close();
    std::cout << "close() 返回，所有工作线程已经join完毕\n";

    std::cout << "\n>>> 线程池已关闭，尝试提交新任务（预期不会执行） <<<\n";
    pool.submit([](){
        std::lock_guard<std::mutex> lock(print_mtx);
        std::cout << "【ERROR】这个任务不该运行！" << std::endl;
    });

    std::cout << "\n===== 线程池测试结束 =====" << std::endl;
}

/*
int main(){
    test();
    return 0;
}
*/