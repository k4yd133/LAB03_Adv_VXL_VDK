/*
 * fsm_traffic_light.h
 *
 *  Created on: Nov 20, 2025
 *      Author: tuhoang
 */

#ifndef INC_FSM_TRAFFIC_LIGHT_H_
#define INC_FSM_TRAFFIC_LIGHT_H_

#include "main.h"
#include "input_reading.h"
#include "display7seg.h"

#define INIT_RED_TIME     5
#define INIT_AMBER_TIME   2
#define INIT_GREEN_TIME   3

enum LightState {
    MAIN_RED = 0,
    MAIN_YELLOW = 1,
    MAIN_GREEN = 2,
    MAIN_YELLOW_AFTER_GREEN = 3
};

enum Mode {
    MODE_1_NORMAL = 1,
    MODE_2_RED,
    MODE_3_AMBER,
    MODE_4_GREEN,
	MODE_5_CONFIRM_FIX = 5
};

void fsm_mode_confirm_fix(void);

enum Mode getCurrentMode(void);
int getCounterMain(void);

extern int red_time;
extern int amber_time;
extern int green_time;

void UART_SendString(char *str);
void Print_Current_Mode_Info(void);

// Các hàm tác vụ mới:
void SCH_Task_ButtonReading(void);
void SCH_Task_FSMProcessing(void);
void SCH_Task_1s_Update(void);
void SCH_Task_Blink500ms(void);

void fsm_for_mode_processing(void);
void fsm_for_traffic_light(void);

#endif /* INC_FSM_TRAFFIC_LIGHT_H_ */
