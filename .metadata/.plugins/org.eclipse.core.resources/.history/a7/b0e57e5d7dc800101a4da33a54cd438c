/*
 * display7seg.c
 *
 *  Created on: Nov 20, 2025
 *      Author: tuhoang
 */
#include "display7seg.h"
#include "main.h"
#include "global.h"
#include "fsm_traffic_light.h"

int led_buffer_normal[4] = {0,0,0,0};
int led_buffer_setting[4] = {0,0,0,0};

uint8_t seg_code[10][7] = {
    {0,0,0,0,0,0,1}, // 0
    {1,0,0,1,1,1,1}, // 1
    {0,0,1,0,0,1,0}, // 2
    {0,0,0,0,1,1,0}, // 3
    {1,0,0,1,1,0,0}, // 4
    {0,1,0,0,1,0,0}, // 5
    {0,1,0,0,0,0,0}, // 6
    {0,0,0,1,1,1,1}, // 7
    {0,0,0,0,0,0,0}, // 8
    {0,0,0,0,1,0,0}  // 9
};

void display7SEG(int num) {
    if (num > 9 || num < 0) return; // only 0-9

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, seg_code[num][0]);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, seg_code[num][1]);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, seg_code[num][2]);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, seg_code[num][3]);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, seg_code[num][4]);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, seg_code[num][5]);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, seg_code[num][6]);
}

void updateBufferNormal(int timeMain, int timeSub) {
    led_buffer_normal[0] = timeMain/10;
    led_buffer_normal[1] = timeMain % 10;
    led_buffer_normal[2] = timeSub/10;
    led_buffer_normal[3] = timeSub % 10;
}

void updateBufferSetting(int mode, int value) {
    led_buffer_setting[0] = 0;
    led_buffer_setting[1] = mode;
    led_buffer_setting[2] = value / 10;
    led_buffer_setting[3] = value % 10;
}

// Helper: disable tất cả digit
static void disableAllDigits(void) {
    HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, EN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, EN3_Pin, GPIO_PIN_SET);
}

// Helper: enable 1 digit theo index (0..3)
static void enableDigit(int index) {
    switch(index) {
        case 0: HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_RESET); break;
        case 1: HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_RESET); break;
        case 2: HAL_GPIO_WritePin(GPIOA, EN2_Pin, GPIO_PIN_RESET); break;
        case 3: HAL_GPIO_WritePin(GPIOA, EN3_Pin, GPIO_PIN_RESET); break;
        default: break;
    }
}

void update7SEG(int index, int isNormalMode){
    if (index < 0 || index > 3) return;

    // 1) Tắt hết digit để tránh ghosting
    disableAllDigits();

    int num;
        if (isNormalMode)
            num = led_buffer_normal[index];
        else
            num = led_buffer_setting[index];

        if (num >= 0 && num <= 9)
            display7SEG(num);
        else
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 |
                              GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6,
                              GPIO_PIN_SET); // tắt hết segment

        enableDigit(index);
}

void SCH_Task_7SEG_Scan(void) {
    static int led_index = 0; // LED hiện tại (0–3)

    int isNormal = (getCurrentMode() == MODE_1_NORMAL);

    // Chuyển sang digit tiếp theo và hiển thị
    update7SEG(led_index, isNormal);

    led_index++;
    if (led_index >= 4) led_index = 0;
}
