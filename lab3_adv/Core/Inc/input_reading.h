/*
 * input_reading.h
 *
 *  Created on: Nov 20, 2025
 *      Author: tuhoang
 */
#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

#include "main.h"

void button_reading(void); // Ham doc va loc nhieu
uint8_t is_button_pressed(int index); // check event + xoa co
void button_init(void); // Khoi dong bo dem init

#endif /* INC_INPUT_READING_H_ */
