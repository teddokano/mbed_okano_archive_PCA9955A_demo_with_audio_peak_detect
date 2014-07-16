#include "mbed.h"

BusOut      leds( LED4, LED3, LED2, LED1 );
AnalogIn    ain( p20 );
//AnalogIn    ain( dp4 );

int main()
{
    float   in;
    float   coef    = 26.4;
    float   peak    = 0;
    
    while(1) {
        in      = (float)ain;
        peak    = in < peak ? peak : in;
        leds    = 0x1 << (int)(coef * peak);
        peak    *= 0.999;
    }

}
