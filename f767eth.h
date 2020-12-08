//
// Created by Genki Sasaki on 2020/11/20.
//

#ifndef F767_SIMPLE_UDP_F767ETH_H
#define F767_SIMPLE_UDP_F767ETH_H

#include <Third_Party/LwIP/src/include/lwip/inet.h>
#include "mbed.h"
#include "dataStruct.h"

DigitalOut LED(LED1);

class f767eth{
    char *src_addr = {"10.0.1.3/24"};   //send address, must save the CIDR type (ex. {"10.0.1.3/24"}
    char *src_gateway = {"10.0.0.1"};   //send gatewey (ex. {"10.0.0.1"}
    const uint16_t src_port = 1235;     //send port (ex. 12345
    char *dst_sddr = {"10.0.1.4"};      //receive address, (ex. {"10.0.1.4"}
    const uint16_t dst_port = 50000;    //receive port (ex. 12345
    ip_addr_t ip4_dst_addr;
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
    printf("-----UDP settings st@rt-----\n\r");
    MX_LWIP_Setaddres(src_addr, src_gateway);
    MX_LWIP_Init();

    ptel_pcb = udp_new();

    ip4addr_aton("10.0.1.4", &ip4_dst_addr); // set the adresses

    MX_LWIP_Process();
    udp_bind(ptel_pcb, IP_ADDR_ANY, src_port);
    udp_recv(ptel_pcb, reinterpret_cast<udp_recv_fn>(recv), NULL);
    printf("set my port: %d\n\r", src_port);
    printf("set send address: %s\n\r", ip4addr_ntoa(&ip4_dst_addr));
    printf("set send port: %d\n\r", dst_port);
    printf("-----UDP settings end-----\n\r");
    printf("-----UDP connection st@rt-----\n\r");

}

void f767eth::send() {
    LED = !LED;
    topc.returnCount = 114514;

    p_send = pbuf_alloc(PBUF_TRANSPORT, sizeof(topc), PBUF_RAM);
    memcpy(p_send->payload, &topc, sizeof(topc));

    udp_sendto(ptel_pcb, p_send, &ip4_dst_addr, dst_port);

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