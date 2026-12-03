/*
这是一个fileManager类，用于管理一个项目中的文件相关操作，
包括读写，已经文件路径的读写全局函数等等，可复用于项目当中
实现代码重用，开发提效

@BIGGOODSHIP 2026.12.3
*/

#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include<fstream>
#include<string>
#include<memory>
#include<array>
#include<filesystem>

namespace file{

    //写模式
    enum WriteMode{
        append,         //文件末尾追加
        overwrite,      //覆盖内容
    };



    class fileManager{
        public:
        //通用接口
        void write1line(const std::string& path,
            const std::string& text,WriteMode mode);                         //写文件1行
        void read1line(const std::string& path,std::string& buffer);         //读文件1行

        void writeAll(const std::string& path,
            const std::string text,WriteMode mode);                         //写文件
        void readAll(const std::string& path,std::string& buffer);           //读文件

        //参数配置接口
        std::filesystem::path& Getrootpath();           //获取项目根目录
        void setmaxsize(const long long& maxsize);      //设置最大读取大小值
        void setrootpath(const std::string& rootpath);  //设置项目根目录路径
        private:
        //成员尽量保存配置
        long long                   max_read_size;              //最大允许读取的大小
        std::filesystem::path       rootpath;                   //项目根目录


    };
}





#endif