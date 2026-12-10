#include <stdint.h>
#define rcc (*(volatile uint32_t*)0x40023830)
#define gpio_modera (*(volatile uint32_t*)0x40020000)
#define gpio_moderb (*(volatile uint32_t*)0x40020400)
#define gpio_odra (*(volatile uint32_t*)0x40020014)
#define gpio_odrb (*(volatile uint32_t*)0x40020414)
static void delay(volatile uint32_t n)
{
  while(n != 0U)
  {
	  n--;
  }
}
int main(void)
{
	rcc |= (1U << 0);
	rcc |= (1U << 1);
	gpio_modera &= ~(3U << 10);
	gpio_modera |= (1U << 10);
	gpio_moderb &= ~(3U << 10);
	gpio_moderb |= (1U << 10);
	while(1)
	   {
		   gpio_odra |= (1U << 5);
		   delay(1000000);
		   gpio_odra &= ~(1U << 5);
		   gpio_odrb |= (1U << 5);
		   delay(1000000);
		   gpio_odrb &= ~(1U << 5);
		   delay(1000000);
	   }
}

