#include "Led.h"

static const u16 Led_Table[T_NUM] = {LED_T1, LED_T2, LED_T3};

static const eOnOffStat Led_Select[][T_NUM] = {\
	{eOffStat, eOffStat, eOffStat},
	{eOnStat, eOnStat, eOffStat},
	{eOnStat, eOnStat, eOffStat},
	{eOnStat, eOffStat, eOnStat},
	{eOnStat, eOffStat, eOnStat},
	{eOffStat, eOnStat, eOnStat},
	{eOffStat, eOnStat, eOnStat},
};

static const ePinLevel PinLevel[][T_NUM] = {\
	{eNone, eNone, eNone},
	{eHIGH, eLOW, eNone},
	{eLOW, eHIGH, eNone},
	{eHIGH, eNone, eLOW},
	{eLOW, eNone, eHIGH},
	{eNone, eLOW, eHIGH},	
};
	
static u8 LEDStatus = 0;

static const u16 StaticLEDIOs[] = {TIME_LED1_IO, TIME_LED2_IO, TIME_LED3_IO, TIME_LED4_IO};
static volatile u16 LEDStateINT = 0;

static void LED_Clock(void)
{
	RCC_APB_Peripheral_Clock_Enable(RCC_APB_PERIPH_IOPA);
}

void LedInit(void)
{
    u8 i = 0;
	
	LED_Clock();
	
    for(i = 0; i < ARRAY_SIZE(StaticLEDIOs); i++)
    {
       GpioInit(GPIOA, StaticLEDIOs[i],GPIO_MODE_INPUT, GPIO_NO_PULL, 0xFF);  
    }
}

static void LedGpioSet(GPIO_Module* GPIOx, u16 Pin, u32 Mode,u8 OnOff)
{
	GpioInit(GPIOx, Pin, Mode, GPIO_NO_PULL, 0xFF);
		
    if(OnOff > 0)
    {
        GPIOx->PBSC = Pin;
    }
    else
    {
        GPIOx->PBC = Pin;
    }
}

static void LED_On(eLEDIndex Idx, u8 OnOff) 
{
	int i = 0;
	const eOnOffStat* pSta = NULL;
	const ePinLevel* pLevel = NULL;
	
	pSta   = Led_Select[Idx];
	pLevel = PinLevel[Idx];
	
	for(i = 0; i < T_NUM;i++)
	{
		GpioInit(T1_GPIO_PORT,Led_Table[i],(T_MODE(pSta[i])), GPIO_NO_PULL, 0xFF);
		
		if(pLevel[i] != eNone)
		{
			if(eOffStat == OnOff)
			{
				GpioSet(T1_GPIO_PORT,Led_Table[i], eLOW);
			}
			else
			{
				GpioSet(T1_GPIO_PORT,Led_Table[i], pLevel[i]);
			}	
		}
	}		
	
}

static void OnOffLED(eLEDIndex LedIndex, u8 OnOff)
{
   u8 i = 0;

		for ( i = 0; i < ARRAY_SIZE(Led_Table); i++)
		{
			if((BIT(i) & LedIndex) != 0)
			{
				LED_On(LedIndex, OnOff);
			}
		}			
}


void LED_AllOn(void)
{
	int i = 0;
	
	for(i = 1; i < (ARRAY_SIZE(Led_Table)*2 + 1); i++)
	{
		SysOnOffLED(i,eOnStat);
		Delay_ms(1);
	}
}

void LED_AllOff(void)
{
	u8 i = 0;
	
	for(i = 1; i < (ARRAY_SIZE(Led_Table)*2 + 1); i++)
	{
		SysOnOffLED(i,eOffStat);
	}	
}
	
void SysOnOffLED(eLEDIndex eIndex, u8 OnOff)
{
   OnOffLED(eIndex, OnOff);
}
