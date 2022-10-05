/*!
 * @file    function.h
 * @brief   Write a function here.
 * @author  Cooperative Robotics Lab, Tokyo Denki University
 * @date    2020/06/14
 */

#ifndef F7_UDP_FUNCTION_H
#define F7_UDP_FUNCTION_H

/*!
 * @brief   Function of UDP sending
 * @details This function is called by the ticker of UDP send (see main.cpp).
 */
void send(){
	my_led1 = udp.get_initialized_state(); // Green LED turns on when initialization finished
	my_led2 = udp.get_recv_check_state(); // Blue LED turns on and off corresponding to UDP receive
	my_led3 = udp.get_send_check_state(); // Red LED turns on and off corresponding to UDP sending

	/* substitute them to the structure for UDP sending */
    udp.topc.ch1 = udp.tombed.ch1;
    udp.topc.ch2 = udp.tombed.ch2;
    udp.topc.ch3 = udp.tombed.ch3;
    udp.topc.ch4 = udp.tombed.ch4;

	/* Call the udp send function */
    udp.send();
}

#endif //F7_UDP_FUNCTION_H