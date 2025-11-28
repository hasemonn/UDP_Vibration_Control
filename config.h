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

// SPI communication setting (NUCLEO-F767ZI)
const int PinNum = 10;  // マイコンの使用ピン数
PinName CSs[PinNum] = {PG_9 ,PG_14 ,PF_15 ,PE_13 ,PF_14, PE_11, PF_9, PF_13, PF_12, PD_15};  // 各MCP4922のCSピン
MCP4922 MCP{PE_6, PE_2, CSs, PinNum};  // MOSI=PE_6, SCK=PE_2

// wave generator settings
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
const float PI = (float)M_PI;
const int ChannelNum = 10;  // FBデバイス数
float phase[ChannelNum] = {0};  // 各チャンネルの位相
float frequency = 100.0f;
float sampling_rate = 10000.0f;   // サンプリングレート (Hz)
float amplitude = 0;
float dac_value = 0;
double Power[ChannelNum] = {0}; // 各チャンネルの振幅 (0.0~1.0)


#endif //F7_UDP_CONFIG_H
