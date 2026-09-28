#include<iostream>


template<typename T>
class Singleton
{
    protected:
        Singleton()=default;
        ~Singleton()=default;
    public:
        static T& GetInstance(){
            static T instance_;
            return instance_;
        }

        Singleton(const Singleton& other)=delete;
        Singleton& operator=(const Singleton& other)=delete;

        Singleton(Singleton&& other)=delete;
        Singleton& operator=(Singleton&& other)=delete;

};

class TestObj:private Singleton<TestObj>{
    friend class Singleton<TestObj>;
    public:
        void func1(){
            std::cout<<a<<std::endl;
        };
        void func2(){
            std::cout<<b<<std::endl;
        };
        void func3(){
            std::cout<<c<<std::endl;
        };

        void set1(int x){
            a=x;
        }
        void set2(int x){
            b=x;
        }
        void set3(int x){
            c=x;
        }

    private:
        int a=0;
        int b=1;
        int c=2;

    private:
        TestObj()=default;
    public:
        ~TestObj()=default;
};

/*单例模式属于创建型设计模式，其核心设计思想是**保证一个类在整个程序中仅有
唯一的实例对象，同时提供一个全局可访问该实例的接口**，避免重复创建对象带来
的资源浪费与多实例状态不一致的问题。从实现角度，需要将类的构造函数设置为私
有，阻止外部通过`new`、栈定义等方式随意实例化对象；借助静态接口对外获取实例
，实例可以选择饿汉式程序启动即创建，也可以选择懒汉式延迟初始化，在第一次调用
接口时才完成对象构造。现代 C++ 工程中优先采用 CRTP 奇异递归模板结合函数局
部静态变量（magic‑static）实现，依靠 C++11 标准保证多线程下实例初始化的线
程安全，同时删除拷贝、移动相关成员函数，禁止实例被复制、转移，进一步保护唯
一实例。该模式适用于全局管理器、配置类、日志类等只需要一份对象的场景，但也要
警惕程序退出时静态对象的析构顺序依赖问题，避免析构阶段引发异常。
*/