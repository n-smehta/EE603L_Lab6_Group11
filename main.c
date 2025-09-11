#include "tm4c123gh6pm.h"
#include <stdint.h>

#define RED  (1 << 1)
#define BLUE (1 << 2)
#define GREEN (1 << 3)

#define SW1 (1 << 4)
#define SW2 (1 << 0)

#define ENABLE  (1 << 0)
#define INTEN   (1 << 1)
#define CLK_SRC (1 << 2)

#define STCTRL_R     (*((volatile uint32_t *)0xE000E010))
#define STRELOAD_R   (*((volatile uint32_t *)0xE000E014))
#define STRCURRENT_R (*((volatile uint32_t *)0xE000E018))

#define MASK_BIT (0x11)

void PORTF_init(void);

int main(void)
{
    PORTF_init();

    STCTRL_R |= (CLK_SRC | INTEN | ENABLE);
    STRELOAD_R = 16000000 - 1;

    while(1);
	return 0;
}

void PORTF_init(void)
{
    /* System Clock to GPIOF */
    SYSCTL_RCGC2_R |= (1 << 5);

    /* Locking & Commit */
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= 0x1F;

    /* Digital Enable & Direction I/O */
    GPIO_PORTF_DEN_R |= 0x1F;
    GPIO_PORTF_DIR_R = 0x0E;

    GPIO_PORTF_PUR_R = 0x11;

    GPIO_PORTF_DATA_R = 0x00;

    /* Interrupt Setting */
    GPIO_PORTF_IM_R &= ~MASK_BIT;
    GPIO_PORTF_IS_R &= ~MASK_BIT;

    GPIO_PORTF_IBE_R &= ~MASK_BIT;
    GPIO_PORTF_IEV_R &= ~MASK_BIT;

    GPIO_PORTF_ICR_R |= MASK_BIT;
    GPIO_PORTF_IM_R |= MASK_BIT;

    /* Enabling & Priority Setting */
    NVIC_EN0_R  |= (1 << 30);
    NVIC_PRI7_R = (NVIC_PRI7_R | 0xFF0FFFFF);


}

void Systick_Handler(void)
{
    GPIO_PORTF_DATA_R ^= GREEN;
}

void GPIOF_Handler(void)
{
    if (GPIO_PORTF_MIS_R & SW1)
    {
        GPIO_PORTF_DATA_R ^= RED;
        GPIO_PORTF_ICR_R |= SW1;
    }
    if (GPIO_PORTF_MIS_R & SW2)
    {
        GPIO_PORTF_DATA_R ^= BLUE;
        GPIO_PORTF_ICR_R |= SW2;
    }
}
