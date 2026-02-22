#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "led_indicator.h"
#include "systick.h"

/****DEFINES & global variables****/
//hardware
#define SW1           0x10
#define SYSTICK_1MS   15999
//Switch variables
#define DEBOUNCE_TIME 30
#define DPRESS_TIME   400
#define LPRESS_TIME   2000
//Light variables
#define NORMAL        0
#define NORWEGIAN     1
#define EMERGENCY     2
#define LIGHT_TIME    1000

volatile uint8_t state = NORMAL;

/****functions****/

//Setup hardware
void init(void){
    init_RGB();
    //Note that i use my RGB library, because the EMP leds are connected to the same pins as
    //the onboard rgb_led. The values corresponding to the EMP leds are as below
    //CYAN=red_led, YELLOW=yellow_led, PINK=green_led, GREEN=red&yellow, WHITE= all off
    set_Color(WHITE);
    init_systick(SYSTICK_1MS); //set the sys timer to tick once every millisecond


    //SW1 setup
    GPIO_PORTF_DIR_R &= ~(SW1); //SW1 bit as input
    GPIO_PORTF_DEN_R |= SW1; // enable digital function
    GPIO_PORTF_PUR_R |= SW1; // enable pull-ups on SW pins
}

//For all input handling
void SW_handler(){
    static uint64_t lastSWevent = 0; //Timestamp For debouncing
    static uint8_t retrigger = 0; //flag to avoid retrigger on hold
    static uint64_t DpressDetection = 0; //Timestamp for double press detection

    //Detect if SW1 has been let go
    if((GPIO_PORTF_DATA_R & SW1) && retrigger && ((get_ticks() - lastSWevent) > DEBOUNCE_TIME)){
        //set debounce time and reset retrigger
        lastSWevent = get_ticks();
        retrigger = 0;


        DpressDetection = lastSWevent; //set timestamp for when switch was let go
    }

    //Detect single press of SW1, by checking portf, retrigger flag and
    //avoiding bouncing by checking the timestamp of the previous switch event
    if(!(GPIO_PORTF_DATA_R & SW1) && !retrigger && ((get_ticks() - lastSWevent) > DEBOUNCE_TIME)){
        //set debounce time and retrigger
        lastSWevent = get_ticks();
        retrigger = 1;

        //Fancy and cool ternary if statement
        //if state not EMERGENCY, assign NORWEGIAN to state, otherwise assign state to state B)
        state = (state != EMERGENCY) ? NORWEGIAN : state;
        //detect double press
        if((lastSWevent - DpressDetection) <= DPRESS_TIME){
            state = EMERGENCY;
        }

    }

    //Detect long press of SW1, by checking if SW1 in portF is still down and it being
    //more than 2000 ms since the last switch event
    if(!(GPIO_PORTF_DATA_R & SW1) && ((get_ticks() - lastSWevent) >= LPRESS_TIME)){
        state = NORMAL;
    }

}

//State machine for output lights
void Light_SM(){
    static uint64_t LastLightEvent = 0; //timestamp for light timing
    static uint8_t CurrentLight = WHITE;
    switch(state){

        case NORMAL:
            if((get_ticks() - LastLightEvent) >= LIGHT_TIME){ //It has been atleast LIGHT_TIME milliseconds since the last light event
                LastLightEvent = get_ticks();

                switch(CurrentLight){ //set next light in sequence
                    case CYAN: //light is red
                        CurrentLight = GREEN;
                        break;
                    case GREEN: //light is yellow+red
                        CurrentLight = PINK;
                        break;
                    case PINK: //green
                        CurrentLight = YELLOW;
                        break;
                    default: //light is yellow or something else
                        CurrentLight = CYAN; //cycle back to red
                        break;
                }
                set_Color(CurrentLight); //update light
            }
            break;

        case NORWEGIAN:
            CurrentLight |= 0b00001010; //make sure green and red led are off
            if((get_ticks() - LastLightEvent) >= LIGHT_TIME){ //It has been atleast LIGHT_TIME milliseconds since the last light event
                LastLightEvent = get_ticks();
                CurrentLight ^= 0b00000100; //XOR bit-magic that toggles current light between all off and only yellow
                set_Color(CurrentLight); //update light
            }
            break;

        case EMERGENCY:
            CurrentLight = CYAN;
            set_Color(CurrentLight);
            break;

        default:
            CurrentLight = WHITE;
            set_Color(CurrentLight);
    }
}

/****main function***/
int main(void)
{
    init();
    while(1){
        SW_handler();
        Light_SM();
    }
	return 0;
}
