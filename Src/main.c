#include <stdint.h>
#include <stm32f446xx.h>
#include <stdio.h>
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"
#include "FreeRTOS.h"
#include "task.h"

/* Déclarations des handles de tâches */

TaskHandle_t task1_Handle = NULL;
TaskHandle_t task2_Handle = NULL;
traceString uart2Event ;
uint8_t nombre ;

/* Prototypes des fonctions */

void vTask1(void *pvParameters);
void vTask2(void *pvParameters);
void task1_Handler(void const * argument);
void task2_Handler(void const * argument);



int main(void)
{
	FPU_Init();
	GPIO_Init();
	USART2_Init();
//	SYSTICK_Init();
	TIM2TICK_Init();
	nombre= 0 ;
	vTraceEnable(TRC_START);

	uart2Event = xTraceRegisterString("UART2");

	xTaskCreate(vTask1,"Task1",256,NULL,2,&task1_Handle);
	xTaskCreate(vTask2,"Task2",256,NULL,2,&task2_Handle);

	  /* Démarrage du scheduler FreeRTOS */
	vTaskStartScheduler();

	while(1){

	}
}


void vTask1(void *pvParameters){
	task1_Handler(NULL);
/*
	for (;;) {

		GPIOA->ODR ^= 1<<5;
		//vTaskDelay(10);
		//TIM2TICK_Delay(10);
		task1_Handler();

	}
*/
}


void vTask2(void *pvParameters){

	task2_Handler(NULL);
/*
	for (;;) {

	//	vTracePrint(uart2Event, "Start UART Transmit");
		printf("Hello\r\n");
		vTracePrintF(uart2Event, "i = %d",nombre++);
		//vTaskDelay(10);
		task2_Handler();
		//TIM2TICK_Delay(10);

	}
*/
}

void task1_Handler(void const *argument)
{
	for (;;) {
		printf("Hello from Task1\r\n");
		TIM2TICK_Delay(10);
	}
}

void task2_Handler(void const *argument)
{
	for (;;) {
		printf("Hello from Task2\r\n");
		TIM2TICK_Delay(10);
	}
}
