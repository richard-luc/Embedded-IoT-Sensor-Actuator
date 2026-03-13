#include "stm32f10x.h"
#include "systick.h"

static volatile SysTick_t systemTickCounter = 0;

void SysTick_Init(void)
{

	/* SystemFrequency / 1000    generate one interrupt every 1 ms
	* SystemFrequency / 100000  generate one interrupt every 10 us
	* SystemFrequency / 1000000 generate one interrupt every 1 us
	*/

	//  if (SysTick_Config(SystemFrequency / 1000)) // ST3.0.0 library version
	if (SysTick_Config(SystemCoreClock / 1000)) // ST3.5.0 library version
	{
		/* Capture error */
		while (1);
	}

	// Disable the SysTick timer
	// SysTick->CTRL &= ~ SysTick_CTRL_ENABLE_Msk;
}

void IncSysTickCounter(void)
{
	systemTickCounter ++;
}

SysTick_t GetSystemTick(void)
{
	return systemTickCounter;
}

void Delay_ms(unsigned int ms)
{
	SysTick_t t = GetSystemTick();
	t += ms;
	while(GetSystemTick() < t){
		SCB->SCR &= (uint32_t)~((uint32_t)SCB_SCR_SLEEPONEXIT); // Reset SLEEPONEXIT
        SCB->SCR &= (uint32_t)~((uint32_t)SCB_SCR_SLEEPDEEP);   // Clear SLEEPDEEP bit
        __WFI();                                                // Request Wait For Interrupt
	}
}

/*
 * Microsecond delay
 */
void Delay_us(unsigned int us)
{
	uint32_t val, last;
	int32_t tmp = us*(SystemCoreClock/1000000);

	last = SysTick->VAL;
	while(tmp > 0) {
		val = SysTick->VAL;
		if(val <= last)
			tmp -= last - val;
		else
			tmp -= last + SysTick->LOAD - val;
		last = val;
	}
}
