/*!
 * @file    main.cpp
 * @author  Cooperative Robotics Lab, Tokyo Denki University
 * @date    2020/06/14
 */

#include "mbed.h"
#include "lwip.h"
#define __STDC_FORMAT_MACROS
#include "f7eth.h"
#include "config.h"
#include "function.h"

int main() {
	printf("\n\r--------MCOM ST@RT--------\n\r");

	/* Set up tickers */
	Ticker recv_tick;
	Ticker send_tick;

	/* Initialize UDP */
	udp.init(
			true,
			"192.168.10.33/24",
			"192.168.10.1",
			1235,
			"192.168.10.115",
			12345
	);     // No call this function, no life

	/* Interval settings */
	float recv_time = 10 * 1e-6;    // receive interval [s],
									// Receiving interval has no problem to set too fast interval time,
									// We recommend to set 10us (10 * 1e-6).

	float send_time = 10 * 1e-3;    // send interval [s],
									// Sending interval is set more slowly than receiving interval,
									// We recommend that sending interval synchronous with your system's cycle time.


	/* set specifications of UDP */
	udp.division_counts_for_check = (int)(0.5 / send_time); // set the interval of division count
	udp.send_trg_initial_value = (int)(1.0 / send_time);    // set the auto-stop-time of sending

	/* Start tickers */
	recv_tick.attach(MX_LWIP_Process, recv_time);   // For UDP receiving
	send_tick.attach(send, send_time);              // For UDP sending

	while (1) {
		wait_us(1);
	}

	return 0;
}