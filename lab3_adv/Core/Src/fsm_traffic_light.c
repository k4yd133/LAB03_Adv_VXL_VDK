/*
 * fsm_traffic_light.c
 *
 * Created on: Nov 20, 2025
 * Author: tuhoang
 */
#include "fsm_traffic_light.h"
#include "stdio.h"
#include "string.h"
#include "global.h"
#include "input_reading.h"
#include "display7seg.h"

extern UART_HandleTypeDef huart2;

static int suggested_time = 0;
static int changed_red_green = 0;

static enum Mode current_mode = MODE_1_NORMAL;

int red_time = INIT_RED_TIME;
int amber_time = INIT_AMBER_TIME;
int green_time = INIT_GREEN_TIME;

int counter_main = 0;
int counter_sub = 0;
int state_main = 0; // 0=RED,1=GREEN,2=AMBER
int state_sub = 2; // 0=RED,1=GREEN,2=AMBER (ngược pha)

void Print_Current_Mode_Info(void);

void UART_SendString(char *str) {
    // Chỉ gửi khi có dữ liệu và trong thời gian ngắn (timeout 100ms)
    HAL_UART_Transmit(&huart2, (uint8_t*)str, strlen(str), 100);
}


void setTrafficLights(int r_main, int a_main, int g_main, int r_sub, int a_sub, int g_sub){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, r_main);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, a_main);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, g_main);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, r_sub);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, a_sub);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, g_sub);
}

//------------------------------------------------

enum Mode getCurrentMode(void) {
    return current_mode;
}

int getCounterMain(void) {
    return counter_main;
}

#define GREEN_AMBER_DIFF 3

static enum Mode previous_mode = MODE_1_NORMAL;

void fsm_mode_confirm_fix(void) {
    // Button 1: Đồng ý với gợi ý (ACCEPT)
    if (is_button_pressed(0)) {
        if (changed_red_green == 1) { // Đang chỉnh RED, Sửa GREEN = RED_new - AMBER_old
            //green_time = (suggested_time > amber_time) ? (suggested_time - amber_time) : 1;
        	if (previous_mode == MODE_3_AMBER) {
        		int green_new = amber_time + GREEN_AMBER_DIFF;
        		green_time = green_new;
        	}

            red_time = suggested_time; // RED giữ nguyên giá trị người dùng nhập (suggested_time = giá trị nhập)

        } else if (changed_red_green == 2) { // Đang chỉnh AMBER/GREEN, Sửa RED = GREEN_new + AMBER_new
        	green_time = (suggested_time > amber_time) ? (suggested_time - amber_time) : 1;
            red_time = suggested_time; // RED được đặt bằng GREEN_new + AMBER_new
        }
        current_mode = MODE_1_NORMAL;
        Print_Current_Mode_Info();
    }

    // Button 3: Không đồng ý, tiếp tục với thời gian lệch (IGNORE)
    if (is_button_pressed(2)) {
        current_mode = MODE_1_NORMAL;
        Print_Current_Mode_Info();
    }
}

void fsm_for_mode_processing(void){
	static enum Mode last_mode = MODE_1_NORMAL;
	uint8_t mode_changed = 0;
	//uint8_t value_changed = 0;

	if (current_mode == MODE_5_CONFIRM_FIX) {
	        fsm_mode_confirm_fix();
	        mode_changed = (current_mode != last_mode); // Kiểm tra nếu fsm_mode_confirm_fix đã thoát
	        last_mode = current_mode;
	        return;
	}

	if(is_button_pressed(0)){ // Button1 = PB7
		current_mode++;
		if(current_mode > MODE_4_GREEN) current_mode = MODE_1_NORMAL;
		mode_changed = 1;
	}

	/*if (current_mode != last_mode) {
			last_mode = current_mode;
	}

	switch(current_mode){
	case MODE_1_NORMAL:
		break;

	case MODE_2_RED:
		if(is_button_pressed(1)) red_time++;
		if(red_time > 99) red_time = 1;
		if(is_button_pressed(2)) current_mode = MODE_1_NORMAL;
		break;

	case MODE_3_AMBER:
		if(is_button_pressed(1)) amber_time++;
		if(amber_time > 99) amber_time = 1;
		if(is_button_pressed(2)) current_mode = MODE_1_NORMAL;
		break;

	case MODE_4_GREEN:
		if(is_button_pressed(1)) green_time++;
		if(green_time > 99) green_time = 1;
		if(is_button_pressed(2)) current_mode = MODE_1_NORMAL;
		break;
	}
}*/
	switch(current_mode){
			case MODE_1_NORMAL:
				break;

			case MODE_2_RED:
				if(is_button_pressed(1)) { // Button 2 (INC)
					red_time++;
					if(red_time > 99) red_time = 1;
					//value_changed = 1;
				}
				if(is_button_pressed(2)) { // Button 3 (SAVE & EXIT)
	                // KIỂM TRA MODE 2: RED (Gốc) vs (GREEN + AMBER)
	                if (red_time != green_time + amber_time) {
	                    suggested_time = red_time; // RED_new là giá trị gốc
	                    changed_red_green = 2; // Sửa GREEN/AMBER
	                    previous_mode = MODE_2_RED;
	                    current_mode = MODE_5_CONFIRM_FIX;
	                    mode_changed = 1;
	                } else {
	                    current_mode = MODE_1_NORMAL;
	                    mode_changed = 1;
	                }
				}
				break;

			case MODE_3_AMBER:
				if(is_button_pressed(1)) { // Button 2 (INC)
					amber_time++;
					if(amber_time > 99) amber_time = 1;
					//value_changed = 1;
				}
				if(is_button_pressed(2)) { // Button 3 (SAVE & EXIT)
	                // KIỂM TRA MODE 3: AMBER (Gốc) vs (RED)
	                if (red_time != green_time + amber_time) {
	                    /*suggested_time = green_time + amber_time; // GREEN_old + AMBER_new
	                    changed_red_green = 2; // Sửa RED
	                    current_mode = MODE_5_CONFIRM_FIX;
	                    mode_changed = 1;*/
	                	int green_new = amber_time + GREEN_AMBER_DIFF;
	                	suggested_time = green_new + amber_time;
	                	changed_red_green = 1;
	                	previous_mode = MODE_3_AMBER;
	                	current_mode = MODE_5_CONFIRM_FIX;
	                	mode_changed = 1;
	                } else {
	                    current_mode = MODE_1_NORMAL;
	                    mode_changed = 1;
	                }
				}
				break;

			case MODE_4_GREEN:
				if(is_button_pressed(1)) { // Button 2 (INC)
					green_time++;
					if(green_time > 99) green_time = 1;
					//value_changed = 1;
				}
				if(is_button_pressed(2)) { // Button 3 (SAVE & EXIT)
	                // KIỂM TRA MODE 4: GREEN (Gốc) vs (RED)
	                if (red_time != green_time + amber_time) {
	                    suggested_time = green_time + amber_time; // GREEN_new + AMBER_old
	                    changed_red_green = 1; // Sửa RED
	                    previous_mode = MODE_4_GREEN;
	                    current_mode = MODE_5_CONFIRM_FIX;
	                    mode_changed = 1;
	                } else {
	                	current_mode = MODE_1_NORMAL;
	                	mode_changed = 1;
					}
				}
				break;

			case MODE_5_CONFIRM_FIX:
				break;
			}

	    // --- 3. Kích hoạt In UART khi có Sự kiện ---
	    if (mode_changed) {
	        Print_Current_Mode_Info();
	    }

	    // In lần đầu tiên khi khởi động
	    /*if (current_mode == MODE_1_NORMAL && last_mode != MODE_1_NORMAL) {
	        Print_Current_Mode_Info();
	    } else if (current_mode == MODE_1_NORMAL && last_mode == MODE_1_NORMAL) {
	        // Xử lý in lần đầu tiên trong main
	    }*/

		if (current_mode != last_mode) {
				last_mode = current_mode;
		}
}

void Print_Current_Mode_Info(void) {
    char str[150];

    // HƯỚNG DẪN CHUNG
    UART_SendString("\r\n========================================\r\n");
    UART_SendString("=> How To Use Traffic Light FSM <=\r\n");
    UART_SendString("Buttons: [Btn 1: MODE], [Btn 2: ++TimeValue], [Btn 3: SAVE/EXIT]\r\n");
    UART_SendString("----------------------------------------\r\n");

    switch(getCurrentMode()) {
        case MODE_1_NORMAL:
            // In thông tin chung và trạng thái đầu tiên
            sprintf(str, "[MODE 1]: NORMAL OPERATION\r\n");
            UART_SendString(str);
            sprintf(str, "Current Cycle Times: RED=%ds, AMBER=%ds, GREEN=%ds\r\n",
                    red_time, amber_time, green_time);
            UART_SendString(str);
            sprintf(str, "Press Btn 1 to enter SETTING MODE.\r\n");
            UART_SendString(str);
            break;

        case MODE_2_RED:
            sprintf(str, "[MODE 2]: SET RED TIME (Btn 2 Time++ / Btn 3 Save)\r\n");
            UART_SendString(str);
            sprintf(str, "-> Current RED time: %d seconds (Max 99)\r\n", red_time);
            UART_SendString(str);
            break;

        case MODE_3_AMBER:
            sprintf(str, "[MODE 3]: SET AMBER TIME (Btn 2 Time++ / Btn 3 Save)\r\n");
            UART_SendString(str);
            sprintf(str, "-> Current AMBER time: %d seconds (Max 99)\r\n", amber_time);
            UART_SendString(str);
            break;

        case MODE_4_GREEN:
            sprintf(str, "[MODE 4]: SET GREEN TIME (Btn 2 Time++ / Btn 3 Save)\r\n");
            UART_SendString(str);
            sprintf(str, "-> Current GREEN time: %d seconds (Max 99)\r\n", green_time);
            UART_SendString(str);
            break;
        case MODE_5_CONFIRM_FIX: // <-- CASE MỚI CHO CẢNH BÁO
        	UART_SendString("\r\n!!! WARNING: CYCLE IMBALANCE DETECTED !!!\r\n");
        	sprintf(str, "RED (%ds) != GREEN (%ds) + AMBER (%ds)\r\n", red_time, green_time, amber_time);
        	UART_SendString(str);

        	UART_SendString("----------------------------------------\r\n");
        	// Gợi ý cho người dùng:
        	if (changed_red_green == 1) { // Gợi ý chỉnh GREEN (Nếu chỉnh RED)
        		//int green_suggested = (suggested_time > amber_time) ? (suggested_time - amber_time) : 1;
        		//sprintf(str, "SUGGESTION: Set GREEN time to %ds (Should be RED - AMBER).\r\n", green_suggested);
        		sprintf(str, "SUGGESTION: Set RED time to %ds.\r\n", suggested_time);

        		if (current_mode == MODE_3_AMBER) {
        			int green_suggested = amber_time + GREEN_AMBER_DIFF;
        			sprintf(str, "This will set GREEN time to %ds to maintain balance.\r\n", green_suggested);
        			UART_SendString(str);
        		}
        	} else { // Gợi ý chỉnh RED (Nếu chỉnh GREEN/AMBER)
        		//sprintf(str, "SUGGESTION: Set RED time to %ds (Should be GREEN + AMBER).\r\n", suggested_time);
        		int green_suggested = (suggested_time > amber_time) ? (suggested_time - amber_time) : 1;
        		sprintf(str, "SUGGESTION: Set GREEN time to %ds.\r\n", green_suggested);
        	}
        	UART_SendString(str);
        	UART_SendString("Action:\r\n");
        	UART_SendString(" - [Btn 1]: ACCEPT suggestion and set cycle to balanced time.\r\n");
        	UART_SendString(" - [Btn 3]: IGNORE warning and continue to MODE 1 with current times.\r\n");
        	UART_SendString("----------------------------------------\r\n");
        	break;
    }
    UART_SendString("========================================\r\n");
}

//-----------------------------------------------

// --- TÁC VỤ 1: Đọc Nút nhấn (10ms) ---
void SCH_Task_ButtonReading(void) {
    button_reading();
}

// --- TÁC VỤ 2: Xử lý Chế độ (10ms) ---
void SCH_Task_FSMProcessing(void) {
    fsm_for_mode_processing(); // Gọi hàm xử lý chế độ
}

// --- TÁC VỤ 3: Xử lý Đếm ngược 1 Giây (1000ms) ---
void SCH_Task_1s_Update(void) {
    if (current_mode == MODE_1_NORMAL) {
        // Thực hiện logic đếm 1 giây và chuyển pha
        counter_main--;
        counter_sub--;

        if (counter_main <= 0) {
            switch(state_main) {
                case 0: state_main = 1; counter_main = green_time; break; // đỏ→xanh
                case 1: state_main = 2; counter_main = amber_time; break; // xanh→vàng
                case 2: state_main = 0; counter_main = red_time; break; 	 // vàng→đỏ
            }
        }

        if (counter_sub <= 0) {
            switch(state_sub) {
                case 0: state_sub = 1; counter_sub = green_time; break;
                case 1: state_sub = 2; counter_sub = amber_time; break;
                case 2: state_sub = 0; counter_sub = red_time; break;
            }
        }
        // Luôn cập nhật bộ đệm 7 đoạn trong chế độ NORMAL
        updateBufferNormal(counter_main, counter_sub);
    }
}

// --- TÁC VỤ 4: Nhấp nháy (500ms) ---
void SCH_Task_Blink500ms(void) {
    if (current_mode != MODE_1_NORMAL) {
    	extern int blink;
    	blink = !blink;
    } else {
    	extern int blink;
    	blink = 1; // Đảm bảo blink=1 khi ở chế độ Normal để đèn luôn bật
    }
}


void fsm_for_traffic_light(void){
    static int initialized = 0;

    switch(current_mode){
        case MODE_1_NORMAL:
            if (!initialized) {
                state_main = 0; // main bắt đầu RED
                state_sub = 1;  // sub bắt đầu GREEN
                counter_main = red_time;
                counter_sub = green_time;
                initialized = 1;
                updateBufferNormal(counter_main, counter_sub);
            }

            // Điều khiển đèn dựa trên trạng thái (luôn bật)
            setTrafficLights(
                state_main == 0, state_main == 2, state_main == 1,
                state_sub == 0,  state_sub == 2,  state_sub == 1
            );
            break;

        case MODE_2_RED:
            counter_main = red_time; // Cập nhật counter_main cho hiển thị
            extern int blink;
            setTrafficLights(blink,0,0,blink,0,0);
            updateBufferSetting(2, red_time);
            initialized = 0;
            break;

        case MODE_3_AMBER:
            counter_main = amber_time; // Cập nhật counter_main cho hiển thị
            extern int blink;
            setTrafficLights(0,blink,0,0,blink,0);
            updateBufferSetting(3, amber_time);
            initialized = 0;
            break;

        case MODE_4_GREEN:
            counter_main = green_time; // Cập nhật counter_main cho hiển thị
            extern int blink;
            setTrafficLights(0,0,blink,0,0,blink);
            updateBufferSetting(4, green_time);
            initialized = 0;
            break;

        case MODE_5_CONFIRM_FIX:
                    // Đèn vẫn nhấp nháy, không cần làm gì thêm ở đây
            break;
    }
}
