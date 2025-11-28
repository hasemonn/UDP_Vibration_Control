/*!
 * @file    dataStruct.h
 * @brief   This struct is for communication between the mbed and the PC.
 * @author  Cooperative Robotics Lab, Tokyo Denki University
 * @date    2020/06/14
 */

#ifndef F7_UDP_DATASTRUCT_H
#define F7_UDP_DATASTRUCT_H

/* PC to mbed */
#pragma pack(push, 4)  // Unity側のPack = 4と一致させる
struct toMbed{
    int32_t vibration_intensity;    // int → int32_tで明示
    double Vibration[10];
    float ch1;
    float ch2;
    float ch3;
    float ch4;
    uint8_t servo1;  // bool → uint8_tに変更（Unity側のbyteと一致）
    uint8_t servo2;
    // padding (2 bytes) - 自動挿入される
    int32_t checkCount;
    int32_t returnCount;
};
#pragma pack(pop)

/* mbed to PC */
struct toPC{
    double SAVE_SMP = 0.01;
	int tim1_pulse = 0;
	int tim3_pulse = 0;
	int tim4_pulse = 0;
	int tim8_pulse = 0;
	float ch1 = 0.0;
	float ch2 = 0.0;
	float ch3 = 0.0;
	float ch4 = 0.0;
	int checkCount = 0;
	int returnCount = 0;
	int mbedCheck = 0;
};
#endif //F7_UDP_DATASTRUCT_H