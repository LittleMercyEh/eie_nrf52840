/*
* main.c
*/

#include <zephyr/kernel.h>
#include "BTN.h"
#include "LED.h"
#include <stdbool.h>

#define SLEEP_MS 10
#define ENTRY_WINDOW 3000
#define PASSWORD_LENGTH 6

int counter = 0;
int bin_arr [4];



int enteredPassword[PASSWORD_LENGTH];
int userPassword[PASSWORD_LENGTH];
int enteredIndex = 0;
enum State {LOCKED, UNLOCK_CHECK, WAITING, ENTRY };
enum State currentState;


void reset() {
    enteredIndex = 0;
    currentState = LOCKED;
    LED_set(LED0, LED_ON);
    printk("try again\n");
    printk("Saved password: ");
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        printk("%d ", userPassword[i]);
    }
    printk("\n");

    printk("Entered password: ");
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        printk("%d ", enteredPassword[i]);
    }
    printk("\n");

}
void start() {
    int time_elapsed = 0;
    LED_set(LED3, LED_ON);
    printk("3 seconds to interact \n");
    while(ENTRY_WINDOW > time_elapsed){
        if (BTN_check_clear_pressed(BTN3)) {
            printk("set 6 digit passord\n");
            currentState = ENTRY;
            return;
        }
        k_msleep(SLEEP_MS);
        time_elapsed += SLEEP_MS;
    }
    LED_set(LED3, LED_OFF);
    printk("system locked permanently, start code not entered\n");
    while(1){
        k_msleep(ENTRY_WINDOW);
    }

    
}
int main(void){


if (0>BTN_init()){
    return 0;
}
if (0>LED_init()){
    return 0;
}

start();


while(1){
    switch(currentState){
        case LOCKED:
            static bool prompted = 0;
            if (!prompted) {
                printk("Enter your password please\n");
                prompted = 1;
                enteredIndex = 0;
            }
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
                    if (enteredPassword[i] != userPassword[i]) {
                        correct = false;
                        break;
                    }
                }
            if (correct) {
                printk("Correct! welcome to the system\n");
                LED_set(LED0, LED_OFF);
                currentState = WAITING;
                break;
            } else {
                printk("Incorrect! idiot\n");
                reset();
            }

            break;
        
        case WAITING:
            LED_set(LED0, LED_OFF);
            if (BTN_check_clear_pressed(BTN0) || BTN_check_clear_pressed(BTN1) ||  BTN_check_clear_pressed(BTN2) || BTN_check_clear_pressed(BTN3)){
                reset();
            }
        break;
        case ENTRY:
            static bool prompt = 0;
            if (!prompt) {
                printk("Enter a 6-digit password please\n");
                prompt = 1;
                enteredIndex = 0;
            }
                if (BTN_check_clear_pressed(BTN0)) userPassword[enteredIndex++] = BTN0;
                if (BTN_check_clear_pressed(BTN1)) userPassword[enteredIndex++] = BTN1;
                if (BTN_check_clear_pressed(BTN2)) userPassword[enteredIndex++] = BTN2;
            
                if(enteredIndex >= PASSWORD_LENGTH) {
                    enteredIndex = PASSWORD_LENGTH;
                }
                if (BTN_check_clear_pressed(BTN3)){
                    printk("pword saved :P");
                    prompt = 0;
                    currentState = LOCKED;
                }
            

        break;
    }
    k_msleep(SLEEP_MS);
}
    return 0;
}