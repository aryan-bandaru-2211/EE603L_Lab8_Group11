#include "tm4c123gh6pm.h"
#include "stdint.h"
#define SWITCH_MASK 0x11
#define RED_LED (1<<1)
#define BLUE_LED (1<<2)
#define GREEN_LED (1<<3)
#define SW2 (1<<4)
#define SW1 (1<<0)

void portf_init();
void timer_init();
int duty_cycle = 80;


int main()
{
    portf_init();
    timer_init();
    while(1)
    {

    }


    return 0;
}

void Timer1ISRHandler(void)
{
    GPIO_PORTF_DATA_R ^= RED_LED;
    TIMER1_ICR_R |= 1<<0; //Clear Interrupt
}

void PortFHandler()
{
    if(GPIO_PORTF_MIS_R & SW1)
    {
        duty_cycle +=16;
        if(duty_cycle >16*20)
        {
            duty_cycle = 16*20;
        }

        GPIO_PORTF_ICR_R  = SW1;
    }
    if(GPIO_PORTF_MIS_R & SW2)
    {
        duty_cycle-=16;
        if(duty_cycle<0)
        {
            duty_cycle=0;
        }
        GPIO_PORTF_ICR_R  = SW2;

    }
    TIMER1_TAMATCHR_R = duty_cycle-1;

}

void portf_init()
{
    SYSCTL_RCGC2_R |= 0x00000020;//Enable GPIO

   GPIO_PORTF_LOCK_R = 0x4C4F434B;
   GPIO_PORTF_CR_R = 0x1F;

   GPIO_PORTF_DEN_R |= 0x1F;
   GPIO_PORTF_DIR_R |= 0x0E;

   GPIO_PORTF_PUR_R = 0x11;

   GPIO_PORTF_DATA_R = 0x00;

   GPIO_PORTF_IM_R |= 0;//Mask all interrupts

   GPIO_PORTF_AFSEL_R |= (1 << 2);
   GPIO_PORTF_PCTL_R &= ~0x00000F00;   // 2) Clear PCTL bits for PF2
   GPIO_PORTF_PCTL_R |= 0x00000700;    //    Set PCTL to 7 for T1CCP0
   //Enabling and setting interrupt level as 7
   GPIO_PORTF_IS_R &= ~SWITCH_MASK;
   GPIO_PORTF_IBE_R &= ~SWITCH_MASK;
   GPIO_PORTF_IEV_R &= ~SWITCH_MASK;

   NVIC_PRI7_R = (NVIC_PRI7_R &  0xFF0FFFFF) ;

   NVIC_EN0_R |= (1<< 30);

   GPIO_PORTF_ICR_R = SWITCH_MASK;
   GPIO_PORTF_IM_R |= SWITCH_MASK;

   //Enabling Interrupt


}

void timer_init()
{
        //GPTMCTL 0 << 0 (0 for disable) TIMER1_ICR_R
        // GPTMCFG 0x4003.1000  0x0 TIMER1_CFG_R
        // GPTMATMR 0x2 1<<4 MATCHR  TIMER1_TAMR_R
        // GPTMTAILR 500* 16000 TIMER1_TAILR_R
        // GPTMIMR 1<<0 TIMER1_IMR_R
        // GPTMICR 0x000000 TIMER1_ICR_R
        // GMTPMCTL 1<<0

        SYSCTL_RCGCTIMER_R |= (1<<1);
        TIMER1_CTL_R &= ~(1<<0); //Disable timer
        TIMER1_CFG_R = 0x04; //Set as pwm
        TIMER1_TAMR_R = (1<<3) | (0x2) |(1<<9); //COnfig PWM and enable interrupt
        TIMER1_CTL_R &= ~(1<<14);
        //TIMER1_CTL_R |= (1<<3) | (1<<2);

        TIMER1_ICR_R |= 1<<0; //Clear Interrupt


        NVIC_PRI5_R = (NVIC_PRI5_R &  0xFFFF0FFF)|(3<<13) ;

        NVIC_EN0_R |= (1<< 21);

        TIMER1_TAILR_R = 320-1; // 8MHz --> 50kHz

        TIMER1_TAMATCHR_R = 16*10-1; //50% duty cycle
        TIMER1_IMR_R |= 1<<1; //Enable

        TIMER1_CTL_R |= 1<<0;

}
