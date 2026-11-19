#include<thread>
#include<functional>
#include<queue>
#include<mutex>
#include<random>
#include<chrono>
#include<memory>

//生产者消费者设计模式


using Task=std::function<void(int)>;
class Producer;
class Consumer;
struct workers{
    //这里的智能指针处理非常重要,否则emplaceback时直接移动producer或者consumer，
    //造成原临时对象 销毁，this指针指向对象消失，野指针。
    std::vector<std::unique_ptr<Consumer>> consumers;
    std::vector<std::unique_ptr<Producer>> producers;
};
struct shared_resource{
    std::queue<Task>            _task_queue;
    std::mutex                  _mtx;
    std::condition_variable     _cv;
    bool                        _running=false;
    size_t                      threads_num=10;

};

class Producer{
    private:
    shared_resource* ptr=nullptr;
    std::thread         _t;
    Task                _task;
    public:
    Producer(shared_resource* sr,Task& task){
        ptr=sr;
        _task=task;
        _t=std::thread(&Producer::producer_work,this);
    }
    Producer(Producer&& Producer) = default;                 // 移动构造
    Producer& operator=(Producer&& Producer) = default;      // 移动赋值
    ~Producer(){
        if(_t.joinable()){
            _t.join();
        }
    }
    void submit(){
        std::lock_guard<std::mutex> lk(ptr->_mtx);
        ptr->_task_queue.push(_task);
        ptr->_cv.notify_one();
    };
    void producer_work(){
        // 用 random_device 获取种子
            std::random_device rd;
            std::mt19937_64 gen(rd());
            std::uniform_real_distribution<double> real(0.0, 5.0);
            double ran_interval=real(gen)*1000;
            auto begin_time=std::chrono::steady_clock::now();
        while(ptr->_running){
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            auto now=std::chrono::steady_clock::now();
            auto interval=now-begin_time;
            auto _interval=std::chrono::duration_cast<std::chrono::milliseconds>(interval);
            if(_interval.count()>ran_interval){
                submit();
                begin_time=now;
            }
            ran_interval=real(gen)*1000;
        }
    }
};

class Consumer{
    private:
    shared_resource* ptr=nullptr;
    std::thread         _t;
    int count=0;
    public:
    Consumer(shared_resource* sr){
        ptr=sr;
        _t=std::thread(&Consumer::consumer_work,this);

    }
    Consumer(Consumer&& Consumer) = default;                 // 移动构造
    Consumer& operator=(Consumer&& Consumer) = default;      // 移动赋值
    ~Consumer(){
        if(_t.joinable()){
            _t.join();
        }
    }
    void consume(){
        std::unique_lock<std::mutex> lk(ptr->_mtx);

        // 谓词：队列非空才继续；否则解锁并阻塞，等 notify_one 唤醒
        ptr->_cv.wait(lk, [this]{ return !ptr->_task_queue.empty()
            ||!ptr->_running; });
        
        if(!ptr->_running&&ptr->_task_queue.empty()){return;}
        auto task = ptr->_task_queue.front();
        ptr->_task_queue.pop();
        lk.unlock();          // 取完任务先解锁，再执行（否则慢任务卡住别人）

        task(count++);        // 真正执行任务
    }
    void consumer_work(){
        while(ptr->_running){
            consume();
        }
    };
};




