#include <stdint.h>
#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830U)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000U)
#define GPIOB_MODER (*(volatile uint32_t *)0x40020400U)
#define GPIOC_MODER (*(volatile uint32_t *)0x40020800U)
#define GPIOA_ODR   (*(volatile uint32_t *)0x40020014U)
#define GPIOB_ODR   (*(volatile uint32_t *)0x40020414U)
#define GPIOC_ODR   (*(volatile uint32_t *)0x40020814U)
#define GPIOC_PUPDR (*(volatile uint32_t *)0x4002080CU)
#define GPIOC_IDR   (*(volatile uint32_t *)0x40020810U)

int main(void)
{
	RCC_AHB1ENR |= (1U << 0);
	RCC_AHB1ENR |= (1U << 1);
	RCC_AHB1ENR |= (1U << 2);
	GPIOA_MODER &=~(3U << 10);
	GPIOA_MODER |= (1U << 10);
	GPIOB_MODER &=~(3U << 6);
	GPIOB_MODER |= (1U << 6);
	GPIOC_MODER &=~(3U << 14);
	GPIOC_MODER |= (1U << 14);
	GPIOC_PUPDR &=~(3U << 26);
	uint32_t count = 0;
	while(1)
	{
		if ((GPIOC_IDR & (1U << 13)) == 0U)
		{
			count++;
			while((GPIOC_IDR & (1U << 13)) == 0U);
			if(count > 4)
			{
				count = 1;
			}

		 if(count == 1)
		 {
			GPIOA_ODR |= (1U << 5);
		 }
		 else if(count == 2)
		 {
			 GPIOA_ODR &=~(1U << 5);
			GPIOB_ODR |= (1U << 3);
		 }
		 else if(count == 3)
		 {
			 GPIOB_ODR &=~(1U << 3);
		    GPIOC_ODR |= (1U << 7);
		 }

		 else if(count == 4)
		 {
			GPIOC_ODR &=~(1U << 7);
		 }

		}
	}
}
