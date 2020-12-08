//
// Created by Genki Sasaki on 2020/11/20.
//

#ifndef F767_SIMPLE_UDP_F767ETH_H
#define F767_SIMPLE_UDP_F767ETH_H

#include <inet.h>
#include "mbed.h"
#include "dataStruct.h"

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
    inline static int recv_count;
    inline static int send_count;
    inline static int check_count;
    inline static int send_time;
    inline static int send_old_time;
    inline static int recv_time;
    inline static int recv_old_time;
 public:
    void init();
    void release();
    void bind();
    void send();
    static void recv(void *arg, struct udp_pcb *pcb, struct pbuf *p, struct ip_addr *addr, u16_t port);
};

#endif //F767_SIMPLE_UDP_F767ETH_H