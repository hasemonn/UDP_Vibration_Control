//
// Created by Genki Sasaki on 2020/11/20.
//

#ifndef F767_SIMPLE_UDP_F767ETH_H
#define F767_SIMPLE_UDP_F767ETH_H

#include "mbed.h"
#include "dataStruct.h"

DigitalOut LED(LED1);

class f767eth{
    ip_addr_t dst_addr;
    const unsigned short src_port = 1235;
    const uint16_t dst_port = 50000;
    struct udp_pcb *ptel_pcb;
    struct pbuf *p_send;
    inline static toMbed tombed;
    inline static toPC topc;
public:
    void init();
    void release();
    void bind();
    void send();
    static void recv(void *arg, struct udp_pcb *pcb, struct pbuf *p, struct ip_addr *addr, u16_t port);
};

void f767eth::init() {
    LED = 1;
    MX_LWIP_Setaddres("105.156.155.255");
    MX_LWIP_Init();

    ptel_pcb = udp_new();

    //  ip4_addr_t dst_addr;
//  ip_addr_t dst_addr;
//  const unsigned short src_port = 12345;
//  const unsigned short dst_port = 8080;

//    IP4_ADDR(&dst_addr,192,168,1,125);

    ip4addr_aton("10.0.1.4", &dst_addr); // set the adresses

//    printf("Checking addresses:%s\n\r", ip4addr_ntoa(&dst_addr)); // decode the adresses

    //  udp_bind(ptel_pcb, IP_ADDR_BROADCAST, 1234); //sdfasa
    MX_LWIP_Process();
    udp_bind(ptel_pcb, IP_ADDR_ANY, src_port);
    udp_recv(ptel_pcb, reinterpret_cast<udp_recv_fn>(recv), NULL);
}

void f767eth::send() {
    LED = !LED;
    topc.returnCount = 114514;
//    printf("sending\n\r");
    p_send = pbuf_alloc(PBUF_TRANSPORT, sizeof(topc), PBUF_RAM);
    memcpy(p_send->payload, &topc, sizeof(topc));
//    udp_send(ptel_pcb, p);
    udp_sendto(ptel_pcb, p_send, &dst_addr, dst_port);
//    udp_sendto_if(ptel_pcb, p_send, &dst_addr, dst_port, ip_route(&pcb->local_ip, &dst_addr));
    pbuf_free(p_send); //De-allocate packet buffer
}

void f767eth::recv(void *arg, struct udp_pcb *pcb, struct pbuf *p, struct ip_addr *addr, u16_t port) {
    if (p != nullptr) {
        memcpy(&tombed, p->payload, p->len);
        pbuf_free(p); //De-allocate packet buffer
        printf("tombed: %d\n\r", tombed.checkCount);
    }
}

#endif //F767_SIMPLE_UDP_F767ETH_H