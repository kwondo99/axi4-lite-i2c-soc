/*
 * StopWatch.h
 *
 *  Created on: 2026. 6. 24.
 *      Author: kccistc
 */

#ifndef SRC_APP_STOPWATCH_H_
#define SRC_APP_STOPWATCH_H_

#include "../driver/LED/LED.h"
#include "../driver/Button/Button.h"
#include "../driver/FND/FND.h"
#include "../common/delay/delay.h"
#include "../driver/LCD/LCD.h"

typedef enum {
    STOP = 0,
    RUN,
    CLEAR
}stopWatch_e;

#define STOP_STATE_LED 5
#define RUN_STATE_LED 7

typedef struct {
	uint8_t hour;
	uint8_t min;
	uint8_t sec;
	uint8_t ms;
} stopWatch_t;

void StopWatch_Init();
void StopWatch_ControlState();
void StopWatch_Excute();
void StopWatch_RunTime();
void StopWatch_ClearTime();
void StopWatch_IncTime();
void StopWatch_ControlLed();
void StopWatch_RunLed();
void StopWatch_StopLed();
void StopWatch_ClearLed();
void StopWatch_DispWatch();

#endif /* SRC_APP_STOPWATCH_H_ */
