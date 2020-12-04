//
// Created by Genki Sasaki on 2020/11/20.
//
#include "mbed.h"
#include "lwip.h"
#define __STDC_FORMAT_MACROS
#include "udp.h"
#include "f767eth.h"

f767eth udp{};

void buf(){
    udp.send();
}

int main() {
    printf("\n\r-----mbed st@rt-----\n\r");

    udp.init();

    Ticker test;
    Ticker test2;

    test.attach(MX_LWIP_Process, 0.01); //0.00001
    test2.attach(buf, 0.02); //0.00002

    while (1){
        wait_us(1);
    }

    return 0;
}