
#include <stdint.h>
#include "xil_printf.h"
#include "common/delay/delay.h"
#include "driver/LED/LED.h"
#include "driver/FND/FND.h"
#include "driver/Button/Button.h"
#include "app/StopWatch.h"
#include "common/Interrupt/Interrupt.h"
#include "HAL/TMR/TMR.h"
#include "driver/Button/Button.h"

int main()
{
	TMR_SetPSC(TMR0, 100);
	TMR_SetARR(TMR0, 1000);
	TMR_StartInterrupt(TMR0);
	TMR_StartTimer(TMR0);

	StopWatch_Init();
	SetupInterruptSystem();

	uint32_t prevTime = 0;


	while (1)
	{
		StopWatch_Excute();

		/*************** polling service routine ************/
		// FND_Excute();
		// incTick();
		// delay_ms(1);
	}
	return 0;
}
