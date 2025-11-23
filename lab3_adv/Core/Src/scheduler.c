/*
 * scheduler.c
 *
 *  Created on: Oct 26, 2025
 *      Author: tuhoang
 */
#include "scheduler.h"
#include "global.h"

// --- Biến Toàn Cục Heap ---
sTask SCH_tasks_G[SCH_MAX_TASKS];
volatile uint32_t g_CurrentTick = 0; // Global Tick
volatile uint32_t g_HeapSize = 0;    // Heap size
uint32_t g_NextTaskID = 1;           // ID cho tác vụ mới

// --- Hàm Hỗ trợ So sánh (Priority Comparator) ---
// Trả về 1 nếu Task A ưu tiên hơn Task B (nên ở vị trí cao hơn trong Heap)
static uint8_t is_task_higher_priority(const sTask* taskA, const sTask* taskB) {
    // 1. Ưu tiên chính: Deadline (RunAtTick nhỏ hơn)
    if (taskA->RunAtTick < taskB->RunAtTick) {
        return 1;
    }
    // 2. Ưu tiên phụ (Tie-breaker): TaskID (ID nhỏ hơn = FIFO)
    if (taskA->RunAtTick == taskB->RunAtTick) {
        return (taskA->TaskID < taskB->TaskID);
    }
    // 3. Task B ưu tiên hơn
    return 0;
}

// --- Hàm Heap Cơ bản ---
void SwapTask(uint32_t index1, uint32_t index2) {
    sTask temp = SCH_tasks_G[index1];
    SCH_tasks_G[index1] = SCH_tasks_G[index2];
    SCH_tasks_G[index2] = temp;
}

void HeapifyUp(uint32_t index) {
    uint32_t parent = (index - 1) / 2;
    while (index != 0 && is_task_higher_priority(&SCH_tasks_G[index], &SCH_tasks_G[parent])) {
            SwapTask(index, parent);
            index = parent;
            parent = (index - 1) / 2;
    }
}

void HeapifyDown(uint32_t index) {
    uint32_t left = 2 * index + 1;
    uint32_t right = 2 * index + 2;
    uint32_t smallest = index;

    // So sánh với con trái
        if (left < g_HeapSize && is_task_higher_priority(&SCH_tasks_G[left], &SCH_tasks_G[smallest])) {
            smallest = left;
        }
        // So sánh với con phải
        if (right < g_HeapSize && is_task_higher_priority(&SCH_tasks_G[right], &SCH_tasks_G[smallest])) {
            smallest = right;
        }

    if (smallest != index) {
        SwapTask(index, smallest);
        HeapifyDown(smallest);
    }
}

void SCH_Init(void) {
    // Dọn dẹp Heap
    g_HeapSize = 0;
    g_CurrentTick = 0;
    g_NextTaskID = 1;
}

void SCH_Update(void) {
	g_CurrentTick += SCHEDULER_TICK_MS;
}

uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) {
    if (g_HeapSize >= SCH_MAX_TASKS) {
        return NO_TASK_ID; // Heap đầy
    }

    uint32_t newIndex = g_HeapSize;
    uint32_t ms_delay = DELAY * SCHEDULER_TICK_MS;

    // 1. (Deadline) calculate
    SCH_tasks_G[newIndex].RunAtTick = g_CurrentTick + ms_delay;

    // 2. fill in in4
    SCH_tasks_G[newIndex].pTask = pFunction;
    SCH_tasks_G[newIndex].Period = PERIOD;
    SCH_tasks_G[newIndex].TaskID = g_NextTaskID++;

    // 3. add to Heap và rearrange (O(log n))
    g_HeapSize++;
    HeapifyUp(newIndex);

    return SCH_tasks_G[newIndex].TaskID;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    uint32_t Index = 0;

    while (Index < g_HeapSize && SCH_tasks_G[Index].TaskID != taskID) {
        Index++;
    }

    if (Index == g_HeapSize) {
        return RETURN_ERROR; // Không tìm thấy
    }

    // Xóa + Đổi chỗ với phần tử cuối và giảm kích thước Heap
    g_HeapSize--;
    if (Index < g_HeapSize) {
        // Thay thế bằng phần tử cuối
        SCH_tasks_G[Index] = SCH_tasks_G[g_HeapSize];

        // Sắp xếp lại Heap
        // Ta cần kiểm tra: vị trí mới có ưu tiên cao hơn cha nó không?
        uint32_t parent = (Index - 1) / 2;
        if (Index != 0 && is_task_higher_priority(&SCH_tasks_G[Index], &SCH_tasks_G[parent])) {
            HeapifyUp(Index);
        } else {
            HeapifyDown(Index);
        }
    }

    // Reset phần tử cuối cùng
    SCH_tasks_G[g_HeapSize].pTask = NULL;

    return RETURN_NORMAL;
}

void SCH_Dispatch_Tasks(void) {
    sTask taskToRun;

    // Vòng lặp kiểm tra Root Heap (Tác vụ gần nhất)
    while (g_HeapSize > 0 && SCH_tasks_G[0].RunAtTick <= g_CurrentTick) {

        // 1. Trích xuất tác vụ gốc (O(1))
        taskToRun = SCH_tasks_G[0];

        // 2. Chạy tác vụ
        (*taskToRun.pTask)();

        // Đặt lại gốc Heap (Phần tử cuối lên gốc) và sắp xếp lại (O(log n))
        SCH_tasks_G[0] = SCH_tasks_G[g_HeapSize - 1];
        g_HeapSize--;
        if (g_HeapSize > 0) {
            HeapifyDown(0);
        }

        // 4. Lập lịch lại nếu là tác vụ định kỳ
        if (taskToRun.Period > 0) {
        	uint32_t ms_period = taskToRun.Period * SCHEDULER_TICK_MS;

            // Chống "Task Drift" (Lỗi trôi dạt) bằng cách cộng Period vào Deadline cũ
            taskToRun.RunAtTick += ms_period;

            // Thêm lại vào Heap (O(log n))
            SCH_tasks_G[g_HeapSize] = taskToRun;
            g_HeapSize++;
            HeapifyUp(g_HeapSize - 1);
        }
        // Nếu Period = 0, tác vụ đã bị xóa khỏi Heap và không được thêm lại.
    }
}
