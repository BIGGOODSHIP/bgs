#include<iostream>
#include<thread>

/*这是一个为线程实现的rall对象
*我在学习C++并发编程的课程视频
*里看到后想要实现以下的
*
*
*       2026/9/28
*
*/
namespace bgs{
    struct bthread{
        std::thread         t_;
        explicit bthread(std::thread&& _thread_):t_(std::move(_thread_)){};
        ~bthread(){
            if(t_.joinable()){
                t_.joinable();
            }
        }
        void join(){
            if(t_.joinable()){
                t_.join();
            }
        };
        void detach(){
            t_.detach();
        }
    };
}