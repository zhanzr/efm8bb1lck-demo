//-----------------------------------------------------------------------------
// blinky.c  -  EFM8BB1 LCK (EFM8BB10F8G)  -  LED Blinky
// Toolchain: SDCC 4.6.0  (command-line build via build.bat)
//
// P1.4 = LED0 (active low), blinks at ~5 Hz using a Timer2 interrupt.
// SYSCLK = 24.5 MHz HFOSC / 8 = 3.0625 MHz (default after reset).
//
// NOTE: SDCC's crt0 startup does not know about SiLabs_Startup(), so the
// watchdog (enabled by default after reset) is disabled at the top of main()
// instead. Keil runs that step in SiLabs_Startup() before C startup.
//-----------------------------------------------------------------------------
#include <SI_EFM8BB1_Register_Enums.h>

#define SYSCLK       24500000 / 8     // SYSCLK = 24.5 MHz HFOSC / 8

SI_SBIT(LED, SFR_P1, 4);              // P1.4 = LED0 on the EFM8BB1 LCK board

void Port_Init(void);
void Timer2_Init(int counts);

//-----------------------------------------------------------------------------
// main()
//-----------------------------------------------------------------------------
void main(void)
{
   WDTCN = 0xDE;                      // watchdog is enabled by default after
   WDTCN = 0xAD;                      // reset; disable it before anything else

   Port_Init();
   Timer2_Init(SYSCLK / 12 / 10);     // Timer2 interrupts at ~10 Hz

   IE_EA = 1;                         // enable global interrupts
   LED = 0;                           // LED on (active low)

   while (1) {}
}

//-----------------------------------------------------------------------------
// Port_Init()  -  configure crossbar and LED pin
//-----------------------------------------------------------------------------
void Port_Init(void)
{
   P1MDOUT |= 0x10;                   // P1.4 = push-pull output
   XBR2 = 0x40;                       // enable crossbar, weak pull-ups
}

//-----------------------------------------------------------------------------
// Timer2_Init()  -  16-bit auto-reload, SYSCLK/12 timebase
//-----------------------------------------------------------------------------
void Timer2_Init(int counts)
{
   TMR2CN0 = 0x00;                    // stop Timer2, clear flags, SYSCLK/12
   CKCON0 &= ~0x60;                   // Timer2 uses SYSCLK/12

   TMR2RL = -counts;                  // reload value
   TMR2 = 0xFFFF;                     // force reload on start
   IE_ET2 = 1;                        // enable Timer2 interrupt
   TMR2CN0_TR2 = 1;                   // start Timer2
}

//-----------------------------------------------------------------------------
// Timer2 ISR  -  toggle LED
//-----------------------------------------------------------------------------
SI_INTERRUPT(TIMER2_ISR, TIMER2_IRQn)
{
   TMR2CN0_TF2H = 0;                  // clear interrupt flag
   LED = !LED;
}
