/*
* main.c
*/

#include <zephyr/kernel.h>
#include "BTN.h"
#include "LED.h"
#include <stdbool.h>

#define SLEEP_MS 10

int counter = 0;
int bin_arr [4];

#define PASSWORD_LENGTH 6
const int correctPassword[PASSWORD_LENGTH] = {BTN0, BTN1, BTN2, BTN0, BTN1, BTN2};  // password combo


int enteredPassword[PASSWORD_LENGTH];
int enteredIndex = 0;
enum State {LOCKED, UNLOCK_CHECK, WAITING};
enum State currentState = LOCKED;


void reset() {
    enteredIndex = 0;
    currentState = LOCKED;
    LED_set(LED0, LED_ON);
    printk("Resetting system, locking... \n");
}

int main(void){

if (0>BTN_init()){
    return 0;
}
if (0>LED_init()){
    return 0;
}

reset();

while(1){
    switch(currentState){
        case LOCKED:
            LED_set(LED0, LED_ON);
            if (BTN_check_clear_pressed(BTN0)) enteredPassword[enteredIndex++] = BTN0;
            if (BTN_check_clear_pressed(BTN1)) enteredPassword[enteredIndex++] = BTN1;
            if (BTN_check_clear_pressed(BTN2)) enteredPassword[enteredIndex++] = BTN2;
            
            if(enteredIndex >= PASSWORD_LENGTH) {
                enteredIndex = PASSWORD_LENGTH;
            }
            if (BTN_check_clear_pressed(BTN3)){
                currentState = UNLOCK_CHECK;
            }
            break;
        case UNLOCK_CHECK:
            bool correct = true;
                for (int i = 0; i < PASSWORD_LENGTH; i++) {
                    if (enteredPassword[i] != correctPassword[i]) {
                        correct = false;
                        break;
                    }
                }
            if (correct) {
                printk("Correct!\n");
                LED_set(LED0, LED_OFF);
                currentState = WAITING;
                break;
            } else {
                printk("Incorrect!\n");
                reset();
            }

            break;
        case WAITING:
            LED_set(LED0, LED_OFF);
            if (BTN_check_clear_pressed(BTN0) || BTN_check_clear_pressed(BTN1) ||  BTN_check_clear_pressed(BTN2) || BTN_check_clear_pressed(BTN3)){
                reset();
            }
        break;
    }
    k_msleep(SLEEP_MS);
}
    return 0;
}