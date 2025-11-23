/*
 * input_reading.c
 *
 *  Created on: Nov 20, 2025
 *      Author: tuhoang
 */
#include "input_reading.h"

// Số lượng nút trong mạch
#define NO_OF_BUTTONS 3

// Đọc trạng thái nút nhấn hiện tại (ổn định sau debounce)
static GPIO_PinState buttonBuffer[NO_OF_BUTTONS];

// Dùng để lọc nhiễu (debounce)
static GPIO_PinState debounceButtonBuffer1[NO_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer2[NO_OF_BUTTONS];

// Cờ cho biết nút nào vừa được nhấn
static uint8_t flagForButtonPressed[NO_OF_BUTTONS];

// Hàm đọc chân GPIO tương ứng từng nút
static GPIO_PinState read_button_pin(int index) {
    switch (index) {
        case 0: return HAL_GPIO_ReadPin(BUTTON_1_GPIO_Port, BUTTON_1_Pin);
        case 1: return HAL_GPIO_ReadPin(BUTTON_2_GPIO_Port, BUTTON_2_Pin);
        case 2: return HAL_GPIO_ReadPin(BUTTON_3_GPIO_Port, BUTTON_3_Pin);
        default: return GPIO_PIN_RESET;
    }
}

void button_init(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
        GPIO_PinState stable = read_button_pin(i);
        buttonBuffer[i] = stable;
        debounceButtonBuffer1[i] = stable;
        debounceButtonBuffer2[i] = stable;
        flagForButtonPressed[i] = 0;
    }
}

// Hàm đọc trạng thái nút, gọi mỗi 10ms (ví dụ trong timer interrupt)
void button_reading(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
        // Dịch chuyển giá trị đọc
        debounceButtonBuffer1[i] = debounceButtonBuffer2[i];
        debounceButtonBuffer2[i] = read_button_pin(i);

        // Nếu 2 lần đọc giống nhau => tín hiệu ổn định (đã hết dội)
        if (debounceButtonBuffer1[i] == debounceButtonBuffer2[i]) {
            if (buttonBuffer[i] != debounceButtonBuffer2[i]) {
                buttonBuffer[i] = debounceButtonBuffer2[i];

                // Nếu phát hiện từ "thả ra" -> "nhấn xuống"
                if (buttonBuffer[i] == GPIO_PIN_SET) {
                    flagForButtonPressed[i] = 1;
                }
            }
        }
    }
}

// Hàm kiểm tra nút nào vừa được nhấn (1 lần duy nhất)
uint8_t is_button_pressed(int index) {
    if (index >= NO_OF_BUTTONS) return 0;
    if (flagForButtonPressed[index]) {
        flagForButtonPressed[index] = 0;
        return 1;
    }
    return 0;
}
