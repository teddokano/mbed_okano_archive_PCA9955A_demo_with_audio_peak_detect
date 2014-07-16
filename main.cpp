#include "mbed.h"
#include    "PCA9955A.h"

BusOut      leds( LED4, LED3, LED2, LED1 );
AnalogIn    ain( p20 );
//AnalogIn    ain( dp4 );

PCA9955A     led_driver( p28, p27, 0x02 );   // SDA, SCL, I2C_slave_sddress

Ticker      t;

int     led_change  = 0;


void    set_color( int v );
void    led_cntl();




int main()
{
    float   in;
    float   coef    = 26.4;
    float   peak    = 0;
    int     shift;

    led_driver.set_all_intensity( 0xFF );           //  PWM
    led_driver.set_all_intensity( 0x10, true ); //  IREF

    set_color( 1 );

    t.attach( &led_cntl, 0.02 );

    while(1) {
        in      = (float)ain;
        peak    = in < peak ? peak : in;
        shift  = (int)(coef * peak);
        leds    = 0x1 << shift;
        peak    *= 0.999;


        if ( shift > 2 ) {
            led_change  = 1;
        }
    }

}

void    led_cntl()
{
    static int      count       = 1;
    static float    intensity   = 1.0;

    if ( led_change ) {
        count   = (count & 0x10) ? 0x1 : count << 1;
        set_color( count );
        led_change  = 0;
        intensity   = 1.0;
    }
    
    led_driver.set_all_intensity( (char)(intensity * (float)0xFF) );
    
    intensity   *= 0.90;
}

void set_color( int v )
{
    led_driver  = (v << 12) | (v << 8) | (v << 4) | v;
}

