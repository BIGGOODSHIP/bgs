#include"fileManager.h"
#include<filesystem>
#include<iostream>
#include<string>
#include<sstream>
using namespace file;
void fileManager::setmaxsize(const long long& maxsize){
    max_read_size=maxsize;
}

void fileManager::setrootpath(const std::string& path){
    rootpath=path;
}

std::filesystem::path& fileManager::Getrootpath(){
    return rootpath;
}

void fileManager::write1line(const std::string& path,
    const std::string& text,WriteMode mode){
    std::ofstream ofs;
    if(mode==overwrite){
        ofs.open(path,std::ios::out|std::ios::trunc);
    }
    else if(mode==append){
        ofs.open(path,std::ios::out|std::ios::app);
    }

    if(!ofs.is_open()){
        return;
    }
    else{
        ofs<<text<<"\n";
    }

}

void fileManager::read1line(const std::string& path,std::string& buffer){
    std::ifstream ifs;
    ifs.open(path);
    if(!ifs.is_open()){
        return;
    }
    else{
        std::string temp;
        std::getline(ifs,buffer);
    }

}

void fileManager::writeAll(const std::string& path,
    const std::string text,WriteMode mode){
    std::ofstream ofs;
    if(mode==overwrite){
        ofs.open(path,std::ios::trunc|std::ios::out);
    }
    else if(mode==append){
        ofs.open(path,std::ios::app|std::ios::out);
    }
    if(!ofs.is_open()){
        return;
    }
    else{
        ofs<<text;
    }
}

void fileManager::readAll(const std::string& path,std::string& buffer){
    std::ifstream ifs;
    ifs.open(path);
    if(!ifs.is_open()){
        return;
    }
    else{
        std::ostringstream ss;
        ss<<ifs.rdbuf();
        buffer=ss.str();

    }
}


