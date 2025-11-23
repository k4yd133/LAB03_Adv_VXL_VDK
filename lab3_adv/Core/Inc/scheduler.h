/*
 * scheduler.h
 *
 *  Created on: Nov 20, 2025
 *      Author: tuhoang
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include "main.h"

typedef struct {
    void (*pTask)(void);    // Pointer
    uint32_t Period;        // period .0 cho one-shot
    uint32_t RunAtTick;     // Abs time to run(g_CurrentTick + Delay)
    uint32_t TaskID;        // ID của tác vụ
} sTask;

#define SCH_MAX_TASKS   10  // Heap max size
#define NO_TASK         0
#define NO_TASK_ID      0

//Heap array
extern sTask SCH_tasks_G[SCH_MAX_TASKS];
extern volatile uint32_t g_CurrentTick;  // global tick

void SCH_Init(void);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);

void HeapifyUp(uint32_t index);
void HeapifyDown(uint32_t index);
void SwapTask(uint32_t index1, uint32_t index2);

#endif /* INC_SCHEDULER_H_ */
