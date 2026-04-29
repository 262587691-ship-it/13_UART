/*
 * main.c
 * 功能：ADC采样LCD显示程序
 * 功能描述：
 * - 初始化LCD显示屏
 * - 初始化ADC单次采样模式
 * - 实时在LCD上显示ADC采样值和对应的电压值
 * - ADC配置：通道6，20kHz采样率，12位分辨率
 * - LCD显示：1行显示ADC原始值，2行显示计算的电压值
 */

#include <stdio.h>                  // 标准输入输出库
#include "freertos/FreeRTOS.h"      // FreeRTOS操作系统库
#include "freertos/task.h"          // FreeRTOS任务库
#include "driver/gpio.h"            // GPIO驱动库
#include "../components/MYUART/myuart.h"  // UART头文件
#include "driver/uart.h"              // UART驱动库

/**
 * @brief 应用程序主函数
 * 
 * 程序流程：
 * 1. 初始化LCD显示屏
 * 2. 初始化ADC单次采样模式 
 * 3. 显示标签文本
 * 4. 无限循环更新显示ADC采样值和电压值
 * 
 * @return 无
 */
void app_main(void)
{  
    int uart_len = 0;
    uint8_t uart_buf[1024];

    // 初始化UART
    uart_init();

    // 无限循环，持续刷新显示
    while(1)
    {
        uart_len = uart_read_bytes(UART_NUM_1, uart_buf, 1024, 100);
        if(uart_len > 0)
        {
            uart_write_bytes(UART_NUM_1, uart_buf, uart_len);
            uart_flush(UART_NUM_1);
        }
        // 延时500ms，空闲等待
        vTaskDelay(5 / portTICK_PERIOD_MS);
    }
}
