#ifndef _LED_H__
#define _LED_H__

#include "Common.h"


/** Define the GPIO port to which the LED is connected **/
#define T1_GPIO_PORT    GPIOA			          
#define T1_GPIO_CLK 	RCC_APB_PERIPH_IOPA		
#define T1_GPIO_PIN	    GPIO_PIN_14		

#define T2_GPIO_PORT    GPIOA			          
#define T2_GPIO_CLK 	RCC_APB_PERIPH_IOPA		
#define T2_GPIO_PIN	    GPIO_PIN_3	

#define T3_GPIO_PORT    GPIOA			          
#define T3_GPIO_CLK 	RCC_APB_PERIPH_IOPA		
#define T3_GPIO_PIN	    GPIO_PIN_4	

#define T4_GPIO_PORT    GPIOA			          
#define T4_GPIO_CLK 	RCC_APB_PERIPH_IOPA		
#define T4_GPIO_PIN	    GPIO_PIN_15	


/** Define LED's Interface-specific macro definition**/
#define LED_T1              T1_GPIO_PIN
#define LED_T2              T2_GPIO_PIN
#define LED_T3              T3_GPIO_PIN

#define T_NUM								3 
#define T_MODE(X)						{X?(GPIO_MODE_OUT_PP):(GPIO_MODE_INPUT);}

/**Interface Index**/
typedef enum _eLEDIndex
{
	eLED1 = BIT(0),
	eLED2 = BIT(1),
	eLED3 = BIT(2),
	eLED4 = BIT(3),
    eLED5 = BIT(4),
    eLED6 = BIT(5),
	eLED7 = BIT(6),
	eLED8 = BIT(7),
	eLEDMax = eLED6,
	eLEDAll = eLED1|eLED2|eLED3|eLED4|eLED5|eLED6,
	eLEDTIM = eLED1|eLED2|eLED3|eLED4|eLED5|eLED6,
}eLEDIndex;

/**建议切灯过程进行10us - 1ms的时间**/
void LedInit(void);
void LED_AllOff(void);
void LED_AllOn(void);
void SysOnOffLED(eLEDIndex eIndex, u8 OnOff);

#endif