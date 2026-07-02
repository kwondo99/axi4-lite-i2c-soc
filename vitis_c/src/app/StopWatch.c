/*
 * StopWatch.c
 *
 *  Created on: 2026. 6. 24.
 *      Author: kccistc
 */

#include "StopWatch.h"

stopWatch_e stopWatchState;
uint32_t stopWatchLed;
uint32_t stopWatchStateLed;
uint32_t counter;
uint32_t current_Time;
uint32_t fnd_msec;
uint32_t fnd_sec;
uint32_t fnd_min;
stopWatch_t stopWatchTimeData;
stopWatch_t stopWatchTimeData_prev;

uint8_t rx_data;

void StopWatch_Init()
{
	LED_Init();
	FND_Init();
	Button_Init();
	LCD_Init();

	stopWatchState = STOP;
	counter = 0;
	fnd_msec = 0;
	fnd_sec = 0;
	fnd_min = 0;
	stopWatchLed = 0x01;
	stopWatchStateLed = 0;
	rx_data = 0;

	stopWatchTimeData.hour = 0;
	stopWatchTimeData.min = 0;
	stopWatchTimeData.sec = 0;
	stopWatchTimeData.ms = 0;
	stopWatchTimeData_prev.hour = 0;
	stopWatchTimeData_prev.min = 0;
	stopWatchTimeData_prev.sec = 0;
	stopWatchTimeData_prev.ms = 0;
}

void StopWatch_ControlState()
{
	switch (stopWatchState) {
	case STOP :
		if (Button_GetState(&hbtnRunStop) == ACT_PUSHED){
			stopWatchState = RUN;
		}
		else if (Button_GetState(&hbtnClear) == ACT_PUSHED){
			stopWatchState = CLEAR;
		}
		else if (rx_data == 'r') {
			rx_data = 0;
			stopWatchState = RUN;
		}
		else if (rx_data == 'c'){
			rx_data = 0;
			stopWatchState = CLEAR;
		}
		break;
	case RUN :
		if (Button_GetState(&hbtnRunStop) == ACT_PUSHED){
			stopWatchState = STOP;
		}
		else if (rx_data == 'r') {
			rx_data = 0;
			stopWatchState = STOP;
		}

		break;
	case CLEAR :
		stopWatchState = STOP;
		counter = 0;
		StopWatch_ClearTime();
		// current_Time = 0;
		// fnd_msec = 0;
		// fnd_sec = 0;
		// fnd_min = 0;
		break;
	default :
		stopWatchState = STOP;
		break;
	}
}

void StopWatch_Excute()
{
	StopWatch_RunTime();
	StopWatch_ControlState();
	StopWatch_DispWatch();
	// FND_SetNum(current_Time);
}

void StopWatch_DispWatch()
{
	if (stopWatchTimeData.ms%10 < 5){
		FND_SetDP(FND_DIGIT_1, FND_DP_ON);
	}
	else {
		FND_SetDP(FND_DIGIT_1, FND_DP_OFF);
	}

	if (stopWatchTimeData.ms < 50){
		FND_SetDP(FND_DIGIT_3, FND_DP_ON);
	}
	else {
		FND_SetDP(FND_DIGIT_3, FND_DP_OFF);
	}
	FND_SetNum((stopWatchTimeData.min % 10 * 1000) + (stopWatchTimeData.sec * 10) + (stopWatchTimeData.ms/10%10));
	StopWatch_ControlLed();
	{
		static stopWatch_e prevState = 0xFF;
		static uint8_t prevMin = 0xFF;
		static uint8_t prevSec = 0xFF;
		char buf[10];
 
		if (stopWatchState != prevState) {
			prevState = stopWatchState;
			LCD_SetCursor(0, 0);
			if (stopWatchState == RUN) {
				LCD_Print("RUN ");   
			} else {
				buf[0] = 'S';
				buf[1] = 'T';
				buf[2] = 'O';
				buf[3] = 'P';
				buf[4] = '-';
			buf[5] = '0' + (stopWatchTimeData_prev.min / 10) % 10;
			buf[6] = '0' + (stopWatchTimeData_prev.min % 10);
			buf[7] = ':';
			buf[8] = '0' + (stopWatchTimeData_prev.sec / 10) % 10;
			buf[9] = '0' + (stopWatchTimeData_prev.sec % 10);
			buf[10] = 0;
				LCD_Print(buf);
			}
		}
 
		/* ��° ��: ��:�� (MM:SS) */
		if (stopWatchTimeData.min != prevMin || stopWatchTimeData.sec != prevSec) {
			prevMin = stopWatchTimeData.min;
			prevSec = stopWatchTimeData.sec;
 
			buf[0] = '0' + (stopWatchTimeData.min / 10) % 10;
			buf[1] = '0' + (stopWatchTimeData.min % 10);
			buf[2] = ':';
			buf[3] = '0' + (stopWatchTimeData.sec / 10) % 10;
			buf[4] = '0' + (stopWatchTimeData.sec % 10);
			buf[5] = 0;
 
			LCD_SetCursor(1, 0);
			LCD_Print(buf);
		}
	}
}

void StopWatch_ClearTime()
{
	stopWatchTimeData_prev.min = stopWatchTimeData.min;
	stopWatchTimeData_prev.sec = stopWatchTimeData.sec;
	stopWatchTimeData.hour = 0;
	stopWatchTimeData.min = 0;
	stopWatchTimeData.sec = 0;
	stopWatchTimeData.ms = 0;
}

void StopWatch_IncTime()
{
	if (stopWatchTimeData.ms == 99){
		stopWatchTimeData.ms = 0;
	}
	else {
		stopWatchTimeData.ms++;
		return;
	}

	if (stopWatchTimeData.sec == 59){
		stopWatchTimeData.sec = 0;
	}
	else {
		stopWatchTimeData.sec++;
		return;
	}

	if (stopWatchTimeData.min == 59){
		stopWatchTimeData.min = 0;
	}
	else {
		stopWatchTimeData.min++;
		return;
	}

	if (stopWatchTimeData.hour == 23){
		stopWatchTimeData.min = 0;
	}
	else {
		stopWatchTimeData.hour++;
		return;
	}

}

void StopWatch_RunTime()
{
	static uint32_t prevTime = 0;
	uint32_t curTime = millis();

	if (curTime - prevTime < 10) return ;
	prevTime = curTime;

	if (stopWatchState == RUN) {
		counter++;
		StopWatch_IncTime();
		if (counter % 10 == 0) {fnd_sec++;
		if (fnd_sec % 60 == 0) fnd_min++;
		}
		current_Time = (fnd_min % 10 * 1000) + (fnd_sec % 60 * 10) + (counter % 10);
	}
}

void StopWatch_ControlLed()
{

	switch (stopWatchState) {
	case STOP :
		StopWatch_StopLed();
		break;
	case RUN :
		StopWatch_RunLed();
		break;
	case CLEAR :
		StopWatch_ClearLed();
		break;
	default :
		break;
	}
} 

void StopWatch_RunLed()
{
	static uint32_t prevTime = 0;
	uint32_t curTime = millis();

	stopWatchStateLed &= ~(1 << STOP_STATE_LED);
	stopWatchStateLed |= (1 << RUN_STATE_LED);
	LED_WritePort8(LED_HI_GPIO, stopWatchStateLed);

	if (curTime - prevTime < 100) return ;
	prevTime = curTime;

	stopWatchLed = (stopWatchLed << 1) | (stopWatchLed >> 7);
	LED_WritePort8(LED_LOW_GPIO, stopWatchLed);
}

void StopWatch_StopLed()
{
	stopWatchStateLed |= (1 << STOP_STATE_LED);
	stopWatchStateLed &= ~(1 << RUN_STATE_LED);
	LED_WritePort8(LED_HI_GPIO, stopWatchStateLed);

}

void StopWatch_ClearLed()
{
	stopWatchLed = 0x01;
	LED_WritePort8(LED_LOW_GPIO, stopWatchLed);
}
