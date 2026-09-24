#include"fixed_pool.h"

struct TestObj{
    int a;
    double b;
    char c;
    TestObj(int _a,double _b,char _c){
        a=_a;
        b=_b;
        c=_c;
    }

    void print(){
        std::cout<<a<<" "<<b<<" "<<c<<std::endl;
    }
};

void testFixedPool(){
    FixedPool fp(10,sizeof(TestObj));
    void* obj1_mem=fp.alloc();//获取内存
    TestObj* obj1=new(obj1_mem) TestObj(12,2.0,'c');
    obj1->print();

    obj1->~TestObj();
    fp.free(obj1_mem);

    void* obj2_mem=fp.alloc();//获取内存
    TestObj* obj2=new(obj2_mem) TestObj(555,23.0,'g');
    obj2->print();
    
    // 批量测试
    void* arr[5];
    for (int i = 0; i < 5; ++i) {
        arr[i] = fp.alloc();
        std::cout << "alloc " << i << " ptr=" << arr[i] << "\n";
    }
    for (int i = 0; i < 5; ++i) {
        fp.free(arr[i]);
        std::cout << "free " << i << "\n";
    }
}

int main(){
    testFixedPool();
    return 1;
}