/**
 * @file my_state_machine.c
 */

 #include <zephyr/smf.h>

 #include "LED.h"
 #include "my_state_machine.h"

 // Function Prototypes

//  static void led_on_state_entry(void* o);
//  static void led_off_state_entry(void* o);
 static enum smf_state_result led_on_state_run(void* o);
 
 static enum smf_state_result led_off_state_run(void* o);
 static void led_on_state_exit(void* o);
 static void led_off_state_exit(void* o);
 // Typedefs

 enum led_state_machine_states {
    S0, // all LEDS OFF
    S1, // LED1 BLINK 4HZ
    S2, // LED1+LED3 ON, LED2+LED4 OFF
    S3, // LED1+LED3 OFF, LED2+LED4 ON
    S4 // ALL LEDS BLINK 16HZ
 };

 typedef struct {
    struct smf_ctx ctx;

    uint16_t count;
 } led_state_object_t;

 //Local vars

 static const struct smf_state led_states[] = {
    [LED_ON_STATE] = SMF_CREATE_STATE(NULL, led_on_state_run, led_on_state_exit, NULL, NULL),
    [LED_OFF_STATE] = SMF_CREATE_STATE(NULL, led_off_state_run, led_off_state_exit, NULL, NULL)
 };

 static led_state_object_t led_state_object;

 //funcs
 void state_machine_init() {
    led_state_object.count = 0;
    smf_set_initial(SMF_CTX(&led_state_object), &led_states[LED_ON_STATE]);
 }

 int state_machine_run() {
    return smf_run_state(SMF_CTX(&led_state_object));
 }

//  static void led_on_state_entry(void* o) {
//     LED_set(LED0, LED_ON);
//  }

 static enum smf_state_result led_on_state_run(void* o) {
    if (led_state_object.count > 500) {
        led_state_object.count = 0;
        smf_set_state(SMF_CTX(&led_state_object), &led_states[LED_OFF_STATE]);
    } else {
        led_state_object.count++;
    }

    return SMF_EVENT_HANDLED;
 }

//  static void led_off_state_entry(void* o) {
//     LED_set(LED0, LED_OFF);
//  }

 static enum smf_state_result led_off_state_run(void* o) {
    if (led_state_object.count > 500) {
        led_state_object.count = 0;
        smf_set_state(SMF_CTX(&led_state_object), &led_states[LED_ON_STATE]);
    } else {
        led_state_object.count++;
    }

    return SMF_EVENT_HANDLED;
 }

 static void led_on_state_exit(void* o) {
    LED_set(LED0, LED_ON);
 }

 static void led_off_state_exit(void* o) {
    LED_set(LED0, LED_OFF);
 }