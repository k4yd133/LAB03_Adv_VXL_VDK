/*
 * display7seg.h
 *
 *  Created on: Nov 20, 2025
 *      Author: tuhoang
 */

#ifndef INC_DISPLAY7SEG_H_
#define INC_DISPLAY7SEG_H_

#include "main.h"

extern int led_buffer[4];
void update7SEG(int index, int isNormalMode);
void updateBufferNormal(int timeMain, int timeSub);
void updateBufferSetting(int mode, int value);
void display7SEG(int num);
void scan7SEG(int index, int isNormalMode);

void SCH_Task_7SEG_Scan(void);

#endif /* INC_DISPLAY7SEG_H_ */
