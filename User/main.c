#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#include "key.h"
#include "oled.h"
#include "dijkstra.h"

static void InputTask(void *pvParameters);
static void AlgorithmTask(void *pvParameters);
static void DisplayTask(void *pvParameters);
static void Dijkstra_Callback(Node node_map[MAZE_HEIGHT][MAZE_WIDTH]);

typedef struct {
    uint8_t draw_map[MAZE_HEIGHT][MAZE_WIDTH];
} VisualData;

static SemaphoreHandle_t g_start_algorithm_semaphore = NULL;
static QueueHandle_t g_visual_queue = NULL;

static uint8_t g_maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 0, 1, 0, 0},
    {0, 0, 0, 1, 0, 1, 1, 0},
    {0, 1, 0, 1, 0, 0, 0, 0},
    {0, 1, 0, 1, 0, 1, 0, 0},
    {0, 1, 0, 0, 0, 1, 0, 0},
    {0, 1, 1, 1, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

int main(void)
{
    Key_Init();
    OLED_Init();
    OLED_Clear();

    g_start_algorithm_semaphore = xSemaphoreCreateBinary();
    g_visual_queue = xQueueCreate(5, sizeof(VisualData));

    if (g_start_algorithm_semaphore != NULL && g_visual_queue != NULL)
    {
        xTaskCreate(InputTask, "Input", configMINIMAL_STACK_SIZE, NULL, 2, NULL);
        xTaskCreate(AlgorithmTask, "Algorithm", configMINIMAL_STACK_SIZE * 4, NULL, 1, NULL);
        xTaskCreate(DisplayTask, "Display", configMINIMAL_STACK_SIZE * 2, NULL, 3, NULL);
        vTaskStartScheduler();
    }

    while (1) {
        /* Reached only if object/task creation or scheduler startup fails. */
    }
}

static void Dijkstra_Callback(Node node_map[MAZE_HEIGHT][MAZE_WIDTH])
{
    VisualData data;
    int y;
    int x;

    for (y = 0; y < MAZE_HEIGHT; y++) {
        for (x = 0; x < MAZE_WIDTH; x++) {
            if (g_maze[y][x] == WALL) {
                data.draw_map[y][x] = 1; /* Wall. */
            } else if (node_map[y][x].visited == 2) {
                data.draw_map[y][x] = 4; /* Final path. */
            } else if (node_map[y][x].visited == 4) {
                data.draw_map[y][x] = 2; /* Node currently being processed. */
            } else if (node_map[y][x].visited == 3 || node_map[y][x].visited == 1) {
                data.draw_map[y][x] = 3; /* Discovered or visited node. */
            } else {
                data.draw_map[y][x] = 0; /* Empty/unvisited cell. */
            }
        }
    }

    /* The callback runs in AlgorithmTask context, not in an interrupt. */
    xQueueSend(g_visual_queue, &data, portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(150));
}

static void InputTask(void *pvParameters)
{
    (void)pvParameters;

    for (;;) {
        if (Key_Scan() == KEY_PRESSED) {
            xSemaphoreGive(g_start_algorithm_semaphore);
            vTaskDelay(pdMS_TO_TICKS(500));
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

static void AlgorithmTask(void *pvParameters)
{
    Point start = {0, 0};
    Point end = {7, 7};
    Point path[MAZE_WIDTH * MAZE_HEIGHT];
    int path_len;

    (void)pvParameters;

    for (;;) {
        xSemaphoreTake(g_start_algorithm_semaphore, portMAX_DELAY);
        path_len = Dijkstra_Solve(g_maze, start, end, path, Dijkstra_Callback);
        (void)path_len;
    }
}

static void DisplayTask(void *pvParameters)
{
    VisualData data;
    int y;
    int x;
    uint8_t screen_cleared = 0;

    (void)pvParameters;

    OLED_ShowString(0, 0, "Dijkstra Demo", 8, 1);
    OLED_ShowString(0, 8, "Press KEY0...", 8, 1);
    OLED_Refresh_Gram();

    for (;;) {
        if (xQueueReceive(g_visual_queue, &data, portMAX_DELAY) == pdPASS) {
            if (!screen_cleared) {
                OLED_Clear();
                screen_cleared = 1;
            }

            for (y = 0; y < MAZE_HEIGHT; y++) {
                for (x = 0; x < MAZE_WIDTH; x++) {
                    uint8_t state = data.draw_map[y][x];
                    uint8_t start_x = (uint8_t)((x * 8) + 32);
                    uint8_t start_y = (uint8_t)(y * 8);
                    uint8_t end_x = (uint8_t)(start_x + 7);
                    uint8_t end_y = (uint8_t)(start_y + 7);

                    OLED_Fill(start_x, start_y, end_x, end_y, 0);

                    if (state == 1) {
                        OLED_Fill(start_x, start_y, end_x, end_y, 1);
                    } else if (state == 4) {
                        OLED_ShowChar(start_x + 1, start_y, '*', 8, 1);
                    } else if (state == 2) {
                        OLED_DrawRectangle(start_x, start_y, end_x, end_y);
                    } else if (state == 3) {
                        OLED_Fill(start_x + 3, start_y + 3,
                                  start_x + 4, start_y + 4, 1);
                    }
                }
            }
            OLED_Refresh_Gram();
        }
    }
}
