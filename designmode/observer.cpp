#include"observer.h"
#include"../framework.h"


#if 0
int main(){
    CHANGE_TERMINAL
    TV tv1("电视1"),tv2("电视2");
    WeatherStation WS;
    WS.add(&tv1);
    WS.add(&tv2);

    WS.ChangeTem(25.4);

    WS.del(&tv2);
    WS.ChangeTem(26.4);
}
#endif