/*
 * interrupt.h
 *
 *  Created on: 2026. 6. 26.
 *      Author: kccistc
 */

#ifndef SRC_COMMON_INTERRUPT_INTERRUPT_H_
#define SRC_COMMON_INTERRUPT_INTERRUPT_H_

#include <stdint.h>
#include "xparameters.h"
#include "xintc.h"
#include "xil_exception.h"

#define INTC_DEV_ID     XPAR_INTC_0_DEVICE_ID
// #define TMR_DEV_ID      XPAR_TIMER_0_DEVICE_ID
// #define UART_DEV_ID     XPAR_UART_0_DEVICE_ID 

#define TMR_VEC_ID      XPAR_INTC_0_TIMER_0_VEC_ID

void TMR_ISR(void *CallbackRef);
int SetupInterruptSystem();

#endif /* SRC_COMMON_INTERRUPT_INTERRUPT_H_ */
