/*!
 * @file    function.h
 * @brief   Write a function here.
 * @author  Cooperative Robotics Lab, Tokyo Denki University
 * @date    2020/06/14
 */

#ifndef F7_UDP_FUNCTION_H
#define F7_UDP_FUNCTION_H
#include "config.h"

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

//    hap1 = udp.tombed.led7;

	/* Call the udp send function */
    udp.send();
}

void WithoutUDPTEST(){
    // ===== UDP通信なしで固定値で正弦波振動をテスト =====
    //vibrate PinNum ch4,5,8,9
    // wave power（0.0～1.0）
    Power[0] = 0.5;
    Power[1] = 1.0;
    Power[2] = 0.5;
    Power[3] = 1.0;

    // generate sine wave
    for (int i = 0; i < PinNum; ++i) {
        if (Power[i] > 0.0) {
            phase[i] += 2.0f * PI * frequency / sampling_rate;
            if (phase[i] > 2.0f * PI) phase[i] -= 2.0f * PI;

            // sine wave (0～4095)   use DAC is 12bit(=4096)
            float sine_value = sin(phase[i]);
            uint16_t dac_value = (uint16_t)(2048.0f + 2048.0f * Power[i] * sine_value);

            // output
            MCP.write(dac_value, i);
        } else {
            //2048 = center of amplitude
            MCP.write(2048, i);
            phase[i] = 0;
        }
    }
}

void Task1(){
    // UDP受信データをPower配列にコピー
    for (int i = 0; i < PinNum; ++i) {
        Power[i] = udp.tombed.Vibration[i];
    }

    // デバッグ出力（軽量版：50000回に1回 = 約5秒ごと）
    static int debug_counter = 0;
    if (debug_counter++ >= 50000) {
        debug_counter = 0;
        // 簡潔な1行出力のみ
        printf("RX: CH0=%.1f CH1=%.1f cnt=%d\r\n", Power[0], Power[1], udp.tombed.checkCount);
    }

    // 正弦波生成とDAC出力
    for (int i = 0; i < PinNum; ++i) {
        if (Power[i] > 0.0) {
            phase[i] += 2.0f * PI * frequency / sampling_rate;
            if (phase[i] > 2.0f * PI) phase[i] -= 2.0f * PI;

            float sine_value = sin(phase[i]);
            uint16_t dac_value = (uint16_t)(2048.0f + 2048.0f * Power[i] * sine_value);

            MCP.write(dac_value, i);
        } else {
            MCP.write(2048, i);
            phase[i] = 0;
        }
    }
}
#endif //F7_UDP_FUNCTION_H