#include "mbed.h"

PwmOut      myled( LED1 );
AnalogIn    ain( p20 );
//AnalogIn    ain( dp4 );

int main() // ﾃｽﾄﾉｺｰﾄﾞﾀﾞﾖ
{
    float   peak    = 0;
    
    while(1) {
        myled = (float)ain;
    }

}
