//-----------------------------------------------------------------------------
// crc_bench.c - EFM8BB1 LCK (EFM8BB10F8G) - benchmark hardware CRC0 vs
// software CRC-16/CCITT (SDCC 4.6.0)
//
// Compares the on-chip CRC0 unit against a software bitwise implementation of
// the same CRC-16/CCITT (polynomial 0x1021, init 0x0000, MSB-first).
//
// LED feedback (LED0 = P1.4, active low):
//   hardware CRC computing  => LED ON
//   software CRC computing  => LED OFF
//   hardware is faster      => blink LED at 4 Hz for 10 s
//   otherwise               => blink LED at 1 Hz for 10 s
//   CRC mismatch detected   => LED solid ON (error)
//   ... then the benchmark loops again.
//-----------------------------------------------------------------------------
#include <SI_EFM8BB1_Register_Enums.h>

#define SYSCLK            24500000 / 8   // SYSCLK = 24.5 MHz HFOSC / 8
#define SYSCLK_DIV12      (SYSCLK / 12)  // Timer2 timebase

#define LED_ON            0
#define LED_OFF           1

#define BENCH_ITERS       16            // CRC passes per timed run

// 128 bytes of test data, resident in flash
const uint8_t __code test_data[128] = {
   0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,
   0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1A,0x1B,0x1C,0x1D,0x1E,0x1F,
   0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2A,0x2B,0x2C,0x2D,0x2E,0x2F,
   0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x3A,0x3B,0x3C,0x3D,0x3E,0x3F,
   0x40,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4A,0x4B,0x4C,0x4D,0x4E,0x4F,
   0x50,0x51,0x52,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x5A,0x5B,0x5C,0x5D,0x5E,0x5F,
   0x60,0x61,0x62,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x6A,0x6B,0x6C,0x6D,0x6E,0x6F,
   0x70,0x71,0x72,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7A,0x7B,0x7C,0x7D,0x7E,0x7F
};

SI_SBIT(LED, SFR_P1, 4);              // P1.4 = LED0 on the EFM8BB1 LCK

// Blink tick = 125 ms (8 ticks per second)
#define BLINK_TICKS_10S  80

static volatile uint16_t blink_ticks;
static volatile uint8_t  blink_div;   // ticks per LED toggle
static volatile uint8_t  blink_sub;

//-----------------------------------------------------------------------------
// Software CRC-16/CCITT (poly 0x1021, init 0x0000, MSB-first)
//-----------------------------------------------------------------------------
uint16_t crc16_software(const uint8_t __code *data, uint16_t len)
{
   uint16_t crc = 0x0000;
   uint16_t i;

   for (i = 0; i < len; i++)
   {
      uint8_t j;
      crc ^= (uint16_t)data[i] << 8;
      for (j = 0; j < 8; j++)
      {
         if (crc & 0x8000)
            crc = (crc << 1) ^ 0x1021;
         else
            crc <<= 1;
      }
   }
   return crc;
}

//-----------------------------------------------------------------------------
// Hardware CRC-16 via the on-chip CRC0 engine
//-----------------------------------------------------------------------------
uint16_t crc16_hardware(const uint8_t __code *data, uint16_t len)
{
   uint16_t i;
   uint8_t lo;
   uint8_t hi;

   // Initialize the CRC result to 0x0000 (CRCVAL = 0)
   CRC0CN0 |= CRC0CN0_CRCINIT__INIT;

   for (i = 0; i < len; i++)
   {
      CRC0IN = data[i];
   }

   // Read the 16-bit result (CRC0DAT toggles between low/high byte)
   CRC0CN0 &= ~CRC0CN0_CRCPNT__BMASK;
   lo = CRC0DAT;
   hi = CRC0DAT;

   return (uint16_t)((uint16_t)hi << 8) | lo;
}

//-----------------------------------------------------------------------------
// Timer2 as a free-running counter (SYSCLK/12) for benchmarking
//-----------------------------------------------------------------------------
void timer2_free_run(void)
{
   TMR2CN0 = 0x00;                    // stop, clear flags, 16-bit, SYSCLK/12
   CKCON0 &= ~0x60;                   // T2XCLK = 0 -> SYSCLK/12
   TMR2RL = 0x0000;                   // reload to 0 -> free-run 0..0xFFFF
   TMR2 = 0x0000;
   TMR2CN0_TR2 = 1;                   // run
}

//-----------------------------------------------------------------------------
// Blink LED at freq_hz (1 or 4) for duration_s, using a 125 ms Timer2 ISR
//-----------------------------------------------------------------------------
SI_INTERRUPT(TIMER2_ISR, TIMER2_IRQn)
{
   TMR2CN0_TF2H = 0;                  // clear overflow flag

   blink_ticks++;
   if (++blink_sub >= blink_div)
   {
      blink_sub = 0;
      LED = !LED;
   }
}

void blink_led(uint8_t freq_hz, uint16_t duration_s)
{
   uint16_t counts = SYSCLK_DIV12 / 8;   // 125 ms at SYSCLK/12

   blink_div = (freq_hz == 4) ? 1 : 4;
   blink_ticks = 0;
   blink_sub = 0;

   TMR2CN0 = 0x00;                    // stop, SYSCLK/12, 16-bit
   CKCON0 &= ~0x60;
   TMR2RL = -counts;                  // 125 ms auto-reload
   TMR2 = 0xFFFF;                     // force reload on start
   IE_ET2 = 1;                        // enable Timer2 interrupt
   TMR2CN0_TR2 = 1;                   // run
   IE_EA = 1;

   while (blink_ticks < duration_s * 8) {}   // 8 ticks per second

   IE_ET2 = 0;
   TMR2CN0_TR2 = 0;
}

//-----------------------------------------------------------------------------
// main()
//-----------------------------------------------------------------------------
void main(void)
{
   WDTCN = 0xDE;                      // watchdog is enabled by default after
   WDTCN = 0xAD;                      // reset; disable it before anything else

   P1MDOUT |= 0x10;                   // P1.4 = push-pull output
   XBR2 = 0x40;                       // enable crossbar, weak pull-ups

   // Sanity check: the software CRC must equal the hardware CRC.
   if (crc16_hardware(test_data, sizeof(test_data)) !=
       crc16_software(test_data, sizeof(test_data)))
   {
      LED = LED_ON;                   // error: solid LED
      while (1) {}
   }

   while (1)
   {
      uint16_t t0;
      uint16_t hw_ticks;
      uint16_t sw_ticks;
      uint16_t i;

      timer2_free_run();

      // --- hardware CRC benchmark (LED ON) ---
      IE_EA = 0;
      LED = LED_ON;
      t0 = TMR2;
      for (i = 0; i < BENCH_ITERS; i++)
      {
         crc16_hardware(test_data, sizeof(test_data));
      }
      hw_ticks = TMR2 - t0;

      // --- software CRC benchmark (LED OFF) ---
      LED = LED_OFF;
      t0 = TMR2;
      for (i = 0; i < BENCH_ITERS; i++)
      {
         crc16_software(test_data, sizeof(test_data));
      }
      sw_ticks = TMR2 - t0;
      IE_EA = 1;

      // Report the winner: hardware is faster => 4 Hz, otherwise 1 Hz
      if (hw_ticks < sw_ticks)
         blink_led(4, 10);
      else
         blink_led(1, 10);
   }
}
