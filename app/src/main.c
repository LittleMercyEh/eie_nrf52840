/*
* main.c
*/

#include <zephyr/kernel.h>
#include "BTN.h"
#include "LED.h"

#define SLEEP_MS 1

int counter,temp = 0;
int bin_arr [4];

int main(void){

if (0>BTN_init()){
    return 0;
}
if (0>LED_init()){
    return 0;
}
while(1){
    if (counter > 15){
        counter = 0;
    }
    if (BTN_check_clear_pressed(BTN0)){
        counter++;   
    }
    if(counter & 0x0001){
       LED_set(LED0, LED_ON);
    } else { LED_set(LED0, LED_OFF);}
    if(counter & 0x0002){
        LED_set(LED1, LED_ON);
    } else { LED_set(LED1, LED_OFF);}
    if(counter & 0x0004){
        LED_set(LED2, LED_ON);
    } else { LED_set(LED2, LED_OFF);}
    if(counter & 0x0008){
        LED_set(LED3, LED_ON);
    } else { LED_set(LED3, LED_OFF);}


    k_msleep(SLEEP_MS);
}
    return 0;
}