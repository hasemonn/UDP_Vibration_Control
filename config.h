/*!
 * @file    config.h
 * @brief   Write a configuration here.
 * @author  Cooperative Robotics Lab, Tokyo Denki University
 * @date    2020/06/14
 */

#ifndef F7_UDP_CONFIG_H
#define F7_UDP_CONFIG_H

DigitalOut my_led1(LED1);   // LED1 is defined in mbed.h
DigitalOut my_led2(LED2);   // LED2 is defined in mbed.h
DigitalOut my_led3(LED3);   // LED3 is defined in mbed.h

f7eth udp{};     		  // f7eth is defined in f7eth.h

#endif //F7_UDP_CONFIG_H
