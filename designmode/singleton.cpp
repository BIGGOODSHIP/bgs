#include"singleton.h"
void testSingleton(){
    TestObj& obj=Singleton<TestObj>::GetInstance();
    obj.func1();
    obj.func2();
    obj.set1(999);

    TestObj& otherobj=Singleton<TestObj>::GetInstance();
    otherobj.func1();

    //TestObj tsobj;这行不可访问 ,单例的设计思想
    

}
#if 0
int main(){
    testSingleton();
}

#endif