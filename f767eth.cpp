//
// Created by Genki Sasaki on 2020/12/08.
//
#include "mbed.h"
#include "lwip.h"
#include <inet.h>
#define __STDC_FORMAT_MACROS
#include "udp.h"
#include "dataStruct.h"
#include "f767eth.h"

extern DigitalOut my_led1;
extern DigitalOut my_led2;
extern DigitalOut my_led3;
Timer tim;


void f767eth::init() {
    printf("-----UDP settings st@rt-----\n\r");
    MX_LWIP_Setaddres(src_addr, src_gateway);
    MX_LWIP_Init();

    tim.start();

    ptel_pcb = udp_new();

    ip4addr_aton(dst_addr, &ip4_dst_addr); // set the dst_address

    MX_LWIP_Process();
    udp_bind(ptel_pcb, IP_ADDR_ANY, src_port);
    udp_recv(ptel_pcb, reinterpret_cast<udp_recv_fn>(recv), NULL);
    printf("set my port: %d\n\r", src_port);
    printf("set send address: %s\n\r", ip4addr_ntoa(&ip4_dst_addr));
    printf("set send port: %d\n\r", dst_port);
    my_led1 = 1;
    printf("-----UDP settings end-----\n\r");
    printf("-----UDP connection st@rt-----\n\r");
}

void f767eth::send() {
    topc.returnCount = tombed.checkCount + 1145;

    p_send = pbuf_alloc(PBUF_TRANSPORT, sizeof(topc), PBUF_RAM);
    memcpy(p_send->payload, &topc, sizeof(topc));

    udp_sendto(ptel_pcb, p_send, &ip4_dst_addr, dst_port);

    pbuf_free(p_send); //De-allocate packet buffer
    send_count++;
    if(send_count > 100000){
        my_led3 = !my_led3;
        send_count = 0;
        send_time = tim.read_us();
//        printf("send period: %f ms\n\r", (float)(send_time - send_old_time) / 1000 / 100000);
        send_old_time = tim.read_us();

        printf("send : %d\n\r", topc.returnCount);

    }
}

void f767eth::recv(void *arg, struct udp_pcb *pcb, struct pbuf *p, struct ip_addr *addr, u16_t port) {
    /* execute when get recv data */
    if (p != nullptr) {
        memcpy(&tombed, p->payload, p->len);
        pbuf_free(p); //De-allocate packet buffer
        recv_count++;
        printf("recved\n\r");
    }
//    topc.checkCount = check_count;
//    topc.mbedCheck = check_count - tombed.returnCount;
//    check_count++;

    if(recv_count > 100000){
//        printf("time: %d\n\r", recv_count);
        my_led2 = !my_led2;
        recv_count = 0;

        recv_time = tim.read_us();
//        printf("recv period: %f ms\n\r", (float)(recv_time - recv_old_time) / 1000 / 100000);
        recv_old_time = tim.read_us();

        printf("recv : %d\n\r", tombed.checkCount);
    }
}