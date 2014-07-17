#include    "mbed.h"
#include    "PCA9955A.h"

BusOut      leds( LED4, LED3, LED2, LED1 );
DigitalOut  pin( p21 );
AnalogIn    ain( p20 );
AnalogOut   aout( p18 );

PCA9955A    led_driver( p28, p27, 0x02 );   // SDA, SCL, I2C_slave_sddress

Ticker  led_maintenance;
Ticker  sample_timing;

int     led_change  = 0;
int     sampling    = 0;


void    set_color( int v );
void    led_cntl();
void    ad_cntl();




int main()
{
    float   in;
    float   coef        = 26.4;
    float   peak        = 0;
    float   thresold    = 0.05;
    int     shift;

    led_driver.set_all_intensity( 0xFF );
    led_driver.set_all_intensity( 0x40, true );

    set_color( 1 );

    led_maintenance.attach( &led_cntl, 0.02 );
    sample_timing.attach( &ad_cntl, 0.01 );

    while(1) {

        if ( sampling ) {
            sampling    = 0;

            pin =0;
            in      = (float)ain;

            if ( 0.06 < in ) {
                if ( peak < in ) {
                    if ( thresold < (in - peak) ) {
                        thresold    = in - peak;
                        led_change  = 1;
                    }
                    peak    = in;
                }
            }

            shift  = (int)(coef * peak);
            leds    = 0x1 << shift;
            peak    *= 0.99;
            thresold*= (thresold < 0.07) ? 0.07 : thresold * 0.9;
            pin =1;
            aout    = peak;

            if ( shift > 2 ) {
                //led_change  = 1;
            }
        }
    }

}


int peak_detect()
{
    }

void ad_cntl()
{
    sampling    = 1;
}


void led_cntl()
{
    static int      count       = 0;
    static float    intensity   = 1.0;

    if ( led_change ) {
        set_color( count++ & 0x3 );
        led_change  = 0;
        intensity   = 1.0;
    }

    led_driver.set_all_intensity( (char)(intensity * (float)0xFF) );

    intensity   *= 0.90;
}

void set_color( int v )
{
    v   = 0x1 << v;
    led_driver  = (v << 12) | (v << 8) | (v << 4) | v;
}

