#pragma once
#include<iostream>
#include<queue>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<functional>
#include<atomic>

constexpr size_t INITIAL_NUM =5;
/*这是一个线程池的头文件，
*实现了基本的线程池类，内部维护一个任务队列和工作线程组，
*通过外部接口提交任务到工作队列，再通过线程组的自动安排
*进行工作，生产者消费者模型
*
*
*
*       2026/9/22
*
*/
using TASK=std::function<void()>;

namespace bgs::thread_pool{
    class Thread_Pool{
        public:
            Thread_Pool(int thread_num);
            Thread_Pool() : Thread_Pool(INITIAL_NUM){};
            ~Thread_Pool();

            Thread_Pool(const Thread_Pool& other)=delete;
            Thread_Pool& operator=(const Thread_Pool& other)=delete;
            Thread_Pool(Thread_Pool&& other)=delete;
            Thread_Pool& operator=(Thread_Pool&& other)=delete;



            void submit(TASK task);
            void work_loop();
            
            void start();
            void close();
            
            //void set(size_t thread_num);



        private:
            std::queue<TASK>            task_queue_;
            std::vector<std::thread>    thread_pool_;
            std::mutex                  mutex_;
            std::condition_variable     cv_;

            std::atomic<bool>           _is_running;
            int                         _thread_num;





};
}


/*1. **生产者消费者模型是线程池的底层核心**。任务队列是缓冲区，submit 是生产者，work_loop 是消费者。互斥锁保护共享数据，条件变量解决线程等待与唤醒，这一套组合是并发程序最基础、最常用的范式。写代码最容易踩坑的地方就是锁的范围，锁只保护共享变量读写，**执行业务任务、join 等待线程这类阻塞操作绝对不能放在锁内，极易死锁**。
2. **条件变量 wait 的谓词判断非常关键**。wait 存在虚假唤醒，必须搭配谓词；关闭线程池时，谓词不能只判断队列是否为空，还必须同时判断线程池停止标记。否则当队列空、线程池关闭时，线程会卡在 wait 无法唤醒，close 的 join 永久阻塞。
3. **停止标记只是通知，join 才是资源安全的保障**。`_is_running=false`仅仅是给工作线程的一个布尔通知，线程不会立刻终止。有些线程可能正在执行业务函数，无法被 notify 唤醒。主线程必须通过`join`阻塞等待所有子线程函数 return，确认子线程不再访问线程池对象成员，才能销毁线程池，防止野指针、未定义行为。C++ 标准强制要求 std::thread 对象在析构前必须 join 或 detach，否则程序直接崩溃。
4. **并发逻辑顺序不能乱**。关闭线程池的顺序：上锁修改停止标记 → notify_all 唤醒线程 → 释放锁 → join 等待线程退出。如果顺序颠倒，会出现逻辑异常甚至死锁。同时关闭之后要禁止继续提交新任务，防止任务继续入队。
5. **取舍设计要提前想好**。线程池关闭有两种方案：一种是跑完队列剩余任务再退出（当前实现），适合任务不能丢失的场景；另一种是关闭时直接清空队列丢弃任务，适合可以舍弃未执行任务的场景。两种方案代码差异很小，但业务含义完全不同，开发时要根据业务选择。
6. **并发 bug 很难复现，逻辑要严谨**。多线程问题不是每次运行都会触发，数据竞争、死锁往往是偶现问题。写并发代码不能靠测试碰运气，要从代码逻辑层面分析时序、线程状态，每一处共享变量访问都要考虑线程并发场景。
7. **线程池的优势与局限**
优势：复用线程，减少线程频繁创建销毁开销；控制并发线程数量，防止大量线程耗尽 CPU、内存资源；解耦任务提交和任务执行。
局限：固定线程数量的线程池无法适配波动极大的任务负载；无界任务队列会出现任务堆积、内存持续上涨，高吞吐场景需要增加队列上限做限流。
*/