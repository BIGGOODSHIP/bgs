#include"factory.h"
#include<iostream>

#if 0
int main(){
    ObjectFactory fac;
    Object* obj=fac.Create(1,213);
    system("chcp 65001 > nul"); 
    std::cout<<"index是"<<obj->index<<",val是"<<obj->val<<std::endl;
}
#endif