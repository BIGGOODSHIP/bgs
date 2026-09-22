#pragma once

#ifndef LOGGER_H
#define LOGGER_H

#include<iostream>
#include<string>
#include<fstream>
#include<unordered_map>
#include<cstring>
#include"time.h"


/******************************************************************************
logger.h
这是bgs库里日志器的头文件,定义了多种日志器，输出不同效果,方便开发调用。
基类日志器，拥有统一接口log打印信息，子类ConsoleLogger控制台日志器,打印信息到控制台，
子类FileLogger文件日志器，打印信息到指定文件，支持切换文件，手动管理文件流。

LOGGER类，新型大日志器，多参数多功能。




*******************************************************************************/

namespace bgs::logger{


    //日志器基类
    class Base_Logger{
        public:

        virtual void log(const std::string& context)=0;                           //统一接口,能够打印信息到控制台

        protected:

        std::ostream*             _out_stream=nullptr;           //输出流对象

        public:
        Base_Logger()=default;
        virtual ~Base_Logger()=default;

        Base_Logger(const Base_Logger& other)=delete;
        Base_Logger& operator=(const Base_Logger& other)=delete;

        Base_Logger(Base_Logger&& other)=delete;
        Base_Logger& operator=(Base_Logger&& other)=delete;
    };



    //控制台日志器
    class ConsoleLogger:public Base_Logger{

        public:

        void log(const std::string& context)override{
            if(!_out_stream){
                std::cout<<"ostream is nullptr!"<<std::endl;
                return;
            }
            *(_out_stream)<<context<<std::endl;
        }
        
        public:
        ConsoleLogger():Base_Logger(){
            _out_stream=&(std::cout);
        }
        ~ConsoleLogger()=default;

        ConsoleLogger(const ConsoleLogger& other)=delete;
        ConsoleLogger& operator=(const ConsoleLogger& other)=delete;

        ConsoleLogger(ConsoleLogger&& other)=delete;
        ConsoleLogger& operator=(ConsoleLogger&& other)=delete;
    };



    //文件日志器
    class FileLogger:public Base_Logger{

        public:
        
        std::string getPath(){return _path;}    //获取文件路径接口
        void setPath(const std::string& newpath);                       //修改文件路径，替换文件和输出流
        void open();                                                    //若流处于未连接状态，尝试打开当前path的文件流
        void close();                                                   //关闭文件流的连接

        private:
        std::string                      _path="";                  //文件路径
        std::ofstream                    _ofs;                      //文件流

        public:
        void log(const std::string& context)override{
            if(!_out_stream){
                std::cout<<"ostream is nullptr!"<<std::endl;
                return;
            }
            *(_out_stream)<<context<<std::endl;
        }
        
        public:
        FileLogger()=delete;
        FileLogger(const std::string& path):Base_Logger(){
            _path=path;
            _ofs.open(_path, std::ios::out | std::ios::app);
            if(!_ofs.is_open()){
                std::cout<<"file open failure!"<<std::endl;
                return;
            }
            _out_stream=&_ofs;

        }
        ~FileLogger()=default;

        FileLogger(const FileLogger& other)=delete;
        FileLogger& operator=(const FileLogger& other)=delete;

        FileLogger(FileLogger&& other)=delete;
        FileLogger& operator=(FileLogger&& other)=delete;
    };



    /***************************************************************************************
    LOGGER类，功能强大的日志器，适合多种情况下多模式输出日志
    mode1-输出流对象模式:0,1
    0:控制台输出模式
    1:文件输出模式
    mode2-日志信息头标签模式;0,1,2,3,4
    0:[日期显示]                [2026-8-29|13:32:55]
    1:[表示这是个错误提示]       [ERROR]
    2:[表示这是个标签]           [LABEL]
    3:[表示这是普通信息]         [INFO]  
    4:[用户自定义LOG信息头]      [XXXX]
    5:空                        ...


    核心接口:
    void log(const std::string& context);     //调用全局设置      

    void log(size_t mode1,size_t mode2,const std::string& context);   调用暂时参数

    void log(size_t mode2,const std::string& context,const std::string& path);   调用暂时参数


    ***************************************************************************************/
    class LOGGER{
        public:
        //核心输出操作
        void log(const std::string& context);                                               //核心函数,输出日志信息,调用全局设置
        void log(size_t mode1,size_t mode2,const std::string& context);                     //核心函数,输出日志信息,重载了带模式版本
        void log(size_t mode2,const std::string& context,const std::string& path);          //核心函数，输出日志信息,重载了带模式版本以及对应文件

        //针对LOGGER设置操作
        void set(size_t mode1,size_t mode2);                     //设置日志器模式值
        void setpath(std::string path);                          //设置对应文件路径

        //观察LOGGER内部参数接口
        void check();                           

        //针对日志头容器操作
        void addhead(const std::string& myloghead);                               //用户往存储log头的容器内添加自定义log头
        void delhead(const std::string& myloghead);                               //用户删除指定日志头
        void sethead(const std::string& myloghead);                               //从log头容器内选择对应log头设置为当前log头(mode2=4)
        void printheads();                                                 //打印所有log头到控制台供用户查看

        


        private:
        //全局设置，只能通过set函数修改
        size_t                          _mode1=0;            //控制输出流对象的值
        size_t                          _mode2=3;            //控制输出信息的类型

        std::unordered_map<std::string, std::string>        _log_heads;      //保存用户自定义的 log_heads

        std::string                     _now_head="";           //当前用户自定义的log头

        std::string                     _path="";                  //mode1=1模式下对应的文件地址

        
        public:
        //构造函数，析构函数
        LOGGER(){}
        ~LOGGER(){}

        //禁止拷贝构造拷贝赋值
        LOGGER(const LOGGER& other)=delete;
        LOGGER& operator=(const LOGGER& other)=delete;

        //禁止移动构造移动复制
        LOGGER(LOGGER&& other)=delete;
        LOGGER& operator=(LOGGER&& other)=delete;

        

    };


};
#endif