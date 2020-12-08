//
// Created by Genki Sasaki on 2020/11/20.
//
#include "mbed.h"
#include "lwip.h"
#define __STDC_FORMAT_MACROS
#include "udp.h"
#include "f767eth.h"


DigitalOut my_led1(LED1);
DigitalOut my_led2(LED2);
DigitalOut my_led3(LED3);


f767eth udp{};

void buf(){
    udp.send();
}

int main() {
    printf("\n\r-----mbed st@rt-----\n\r");

    my_led1 = 0;
    my_led2 = 0;
    my_led3 = 0;

    udp.init();

    Ticker recv_tick;
    Ticker send_tick;

    recv_tick.attach(MX_LWIP_Process, 0.00001); //0.00001
    send_tick.attach(buf, 0.00002); //0.00002

    while (1){
        wait_us(1);
    }

    return 0;
}