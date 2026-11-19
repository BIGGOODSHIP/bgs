//工厂模式
/*工厂模式主要解决“创建哪个对象”和“如何创建对象”的问题。如果项目中只有一两个
对象，直接构造即可；只有当构造过程复杂、依赖配置、需要统一管理生命周期，或者
产品类型经常扩展时，引入工厂模式才比较有价值。*/
class Object{
    public:
        int index;
        int val;
        Object()=default;
        ~Object()=default;
        Object(int _index,int _val):index(_index),val(_val){};
};

class ObjectFactory{
    public:
    ObjectFactory()=default;
    ~ObjectFactory()=default;
    Object* Create(){
        Object* pobj=new Object();
        return pobj;
    };
    Object* Create(int _index,int _val){
        Object* pobj=new Object(_index,_val);
        return pobj;
    };

} ;

