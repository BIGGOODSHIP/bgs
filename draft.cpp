#include<sstream>
#include<string>
#include<iostream>
int main(){
    std::stringstream str;
    str<<"hello";
    std::cout<<str.str()<<std::endl;

    std::istringstream input("helladado");
    std::string name;
    input>>name;
    std::cout<<name<<std::endl;

}