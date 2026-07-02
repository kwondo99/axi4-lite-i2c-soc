/*
 * interrupt.c
 *
 *  Created on: 2026. 6. 26.
 *      Author: kccistc
 */

#include "interrupt.h"
#include "../delay/delay.h"
#include "../../driver/FND/FND.h"
#include "../../driver/LED/LED.h"

XIntc IntrController;
extern uint8_t rx_data;

void TMR_ISR(void *CallbackRef)
{
		FND_Excute();
		incTick();
}


int SetupInterruptSystem()
{
    int status;

    // 蹂�寃쎌뾾�쓬. 1. Interrupt contoller intialize
    status = XIntc_Initialize(&IntrController, INTC_DEV_ID);
    if (status != XST_SUCCESS) {
        return XST_FAILURE;
    }

    // 2-1. Function TMR_ISR assign to Intc
    status = XIntc_Connect(&IntrController, TMR_VEC_ID, (XInterruptHandler)TMR_ISR, (void *)0);
    if (status != XST_SUCCESS) {
        return XST_FAILURE;
    }


    // 蹂�寃쎌뾾�쓬. 3. Start Interrupt Controller (Hardware Mode)
    status = XIntc_Start(&IntrController, XIN_REAL_MODE);
    if (status != XST_SUCCESS) {
        return XST_FAILURE;
    }

    // 4. enable Interrupt Channel
    XIntc_Enable(&IntrController, TMR_VEC_ID);

    // 5. 蹂�寃쎌뾾�쓬. Microblaze Exception init and enable
    Xil_ExceptionInit();
    Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT, (Xil_ExceptionHandler)XIntc_InterruptHandler, &IntrController);
    Xil_ExceptionEnable();

    return XST_SUCCESS;
}
