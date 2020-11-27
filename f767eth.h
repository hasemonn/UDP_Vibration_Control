//
// Created by Genki Sasaki on 2020/11/20.
//

#ifndef F767_SIMPLE_UDP_F767ETH_H
#define F767_SIMPLE_UDP_F767ETH_H

#include "dataStruct.h"

class f767eth{
    ip_addr_t dst_addr;
    const unsigned short src_port = 12345;
    const unsigned short dst_port = 8080;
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
    MX_LWIP_Init();
    ptel_pcb = udp_new();

    //  ip4_addr_t dst_addr;
//  ip_addr_t dst_addr;
//  const unsigned short src_port = 12345;
//  const unsigned short dst_port = 8080;

//    IP4_ADDR(&dst_addr,192,168,1,125);
    ip4addr_aton("10.0.1.4", &dst_addr);

    printf("%s\n\r", ip4addr_ntoa(&dst_addr));

    printf("%d\n\r", dst_addr);

    //  udp_bind(ptel_pcb, IP_ADDR_BROADCAST, 1234); //sdfasd
    MX_LWIP_Process();
    udp_bind(ptel_pcb, IP_ADDR_ANY, 54321);
    udp_recv(ptel_pcb, reinterpret_cast<udp_recv_fn>(recv), NULL);
}

void f767eth::send() {
    p_send = pbuf_alloc(PBUF_TRANSPORT, sizeof(topc), PBUF_RAM);
    topc.test = tombed.test;
    memcpy(p_send->payload, &topc, sizeof(topc));
//    udp_send(ptel_pcb, p);
    udp_sendto(ptel_pcb, p_send, &dst_addr, 50000);
    pbuf_free(p_send); //De-allocate packet buffer
}

void f767eth::recv(void *arg, struct udp_pcb *pcb, struct pbuf *p, struct ip_addr *addr, u16_t port) {
    if (p != nullptr) {
        memcpy(&tombed, p->payload, p->len);
        pbuf_free(p); //De-allocate packet buffer
    }
}

#endif //F767_SIMPLE_UDP_F767ETH_H
