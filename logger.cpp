#include"logger.h"
#include<iostream>

/********************************************************************* */
/********************************************************************* */

//文件日志器函数实现
//
void bgs::logger::FileLogger::setPath(const std::string& newpath){
    if(_ofs.is_open())
    {
        _ofs.close();
    }
    _ofs.clear();
    _ofs.open(newpath, std::ios::out | std::ios::app);

    if(_ofs.is_open())
    {
        //打开成功：更新路径，恢复流指针
        _path = newpath;
        _out_stream = &_ofs;
    }
    else
    {
        //打开失败
        std::cout << "open new log path failed"<<std::endl;
        _out_stream = nullptr;
    }
}

//
void bgs::logger::FileLogger::open(){
    if(_ofs.is_open()){
        std::cout<<"already opened!\n";
        return;
    }
    else{
        _ofs.clear();//清楚上次错误标记
        _ofs.open(_path, std::ios::out | std::ios::app);
        if(!_ofs.is_open()){
            std::cout<<"open now log path failed"<<std::endl;
            _out_stream = nullptr;
        }
        else{
            _out_stream = &_ofs;
        }
    }
}

//
void bgs::logger::FileLogger::close(){
    if(!_ofs.is_open()){
        return;
    }
    else{
        _ofs.close();
        _out_stream=nullptr;
    }
}
/********************************************************************* */
/********************************************************************* */


/********************************************************************* */
/********************************************************************* */



// LOGGER cpp文件成员函数实现
//
void bgs::logger::LOGGER::set(size_t mode1, size_t mode2){
    if((_mode1==0||_mode1==1)&&(_mode2>=0&&_mode2<=4)){
        _mode1=mode1;
        _mode2=mode2;
        return;
    }
    else{
        std::cout<<"error args!\n";
        return;
    }
}

//
void bgs::logger::LOGGER::setpath(std::string path){
    _path=path;
}

void bgs::logger::LOGGER::check(){
    std::cout<<"mode1="<<_mode1
    <<" "<<"mode2="<<_mode2
    <<" "<<"head="<<_now_head
    <<" "<<"filepath="<<_path<<"\n";
}

//
void bgs::logger::LOGGER::addhead(const std::string& myloghead){
    _log_heads.insert({myloghead,myloghead});
}

//
void bgs::logger::LOGGER::delhead(const std::string& myloghead){
    _log_heads.erase(myloghead);
}

//
void bgs::logger::LOGGER::sethead(const std::string& myloghead){
    auto it=_log_heads.find(myloghead);
    if(it!=_log_heads.end()){
    _now_head=it->second;
    }
    else{
        return;
    }
    
}

//
void bgs::logger::LOGGER::printheads(){
    auto it=_log_heads.begin();
    while(it!=_log_heads.end()){
        std::cout<<it->second<<" ";
        ++it;
    }
}

//
void bgs::logger::LOGGER::log(const std::string& context){
    std::string temp;
    if(_mode2==0){
        temp+='['+getCurTimebyString(bgs::time::TimeType::Local)+']';
        temp+=context;
    }
    else if(_mode2==1){
        temp+="[ERROR]";
        temp+=context;
    }
    else if(_mode2==2){
        temp+="[LABEL]";
        temp+=context;
    }
    else if(_mode2==3){
        temp+="[INFO]";
        temp+=context;
    }
    else if(_mode2==4){
        temp+="["+_now_head+"]";
        temp+=context;
    }
    else if(_mode2==5){
        temp+="";
        temp+=context;
    }

    //开始输出
    if(_mode1==0){
        std::cout<<temp<<"\n";
    }
    else if(_mode1==1){
        std::ofstream ofs(_path, std::ios::out | std::ios::app);
        if(!ofs.is_open()){
            std::cout<<"file open failure!\n";
        }
        else{
            ofs<<temp<<"\n";
        }
    }
}

//
void bgs::logger::LOGGER::log(size_t mode1, size_t mode2, const std::string &context){
    std::string temp;
    if(mode2==0){
        temp+='['+getCurTimebyString(bgs::time::TimeType::Local)+']';
        temp+=context;
    }
    else if(mode2==1){
        temp+="[ERROR]";
        temp+=context;
    }
    else if(mode2==2){
        temp+="[LABEL]";
        temp+=context;
    }
    else if(mode2==3){
        temp+="[INFO]";
        temp+=context;
    }
    else if(mode2==4){
        temp+="["+_now_head+"]";
        temp+=context;
    }
    else if(mode2==5){
        temp+="";
        temp+=context;
    }

    //开始输出
    if(mode1==0){
        std::cout<<temp<<"\n";
    }
    else if(mode1==1){
        std::ofstream ofs(_path, std::ios::out | std::ios::app);
        if(!ofs.is_open()){
            std::cout<<"file open failure!\n";
        }
        else{
            ofs<<temp<<"\n";
        }
    }
}

//
void bgs::logger::LOGGER::log(size_t mode2, const std::string &context,const std::string& path){
    std::string temp;
    size_t mode1=1;
    if(mode2==0){
        temp+='['+getCurTimebyString(bgs::time::TimeType::Local)+']';
        temp+=context;
    }
    else if(mode2==1){
        temp+="[ERROR]";
        temp+=context;
    }
    else if(mode2==2){
        temp+="[LABEL]";
        temp+=context;
    }
    else if(mode2==3){
        temp+="[INFO]";
        temp+=context;
    }
    else if(mode2==4){
        temp+="["+_now_head+"]";
        temp+=context;
    }
    else if(mode2==5){
        temp+="";
        temp+=context;
    }

    //开始输出
    std::ofstream ofs(path, std::ios::out | std::ios::app);
    if(!ofs.is_open()){
        std::cout<<"file open failure!\n";
    }
    else{
        ofs<<temp<<"\n";
    }
}

/********************************************************************* */
/********************************************************************* */


//测试处
using namespace bgs::logger;
void test1(){
    ConsoleLogger CL;
    CL.log("from ConsoleLogger");

    FileLogger FL("111.txt");
    FL.log("hama");
    FL.open();
    FL.close();
    FL.log("adsadasdasd");
    FL.open();
    FL.log("adsadasdasd");
    FL.setPath("222.txt");
    std::cout<<"path:"<<FL.getPath()<<std::endl;
    FL.log("this is bgs lib");

}

void test2(){
    LOGGER logger;

    logger.log(0,3,"hello world!");
    logger.log(0,2,"hello world!");
    logger.log(0,1,"hello world!");
    logger.log(0,0,"hello world!");

    logger.addhead("111");
    logger.addhead("222");
    logger.addhead("333");
    logger.printheads( );

    logger.check();
    logger.check();
    logger.set(0,2);
    logger.check();

    logger.log("hello world");
    logger.set(0,0);
    logger.log("hello world");
    logger.set(1,4);
    logger.log("hamhama");
    logger.set(0,4);
    logger.sethead("111");
    logger.log("hamahama");

}






/*************main函数入口 */
/*int main(){
    //test1();
    test2();
    return 0;
}*/