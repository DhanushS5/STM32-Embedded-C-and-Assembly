#include <stdint.h>
#define RCC_AHB1ENR (*(volatile uint32_t*)0x40023830)
#define RCC_APB1ENR (*(volatile uint32_t*)0x40023840)
#define GPIOA_MODER (*(volatile uint32_t*)0x40020000)
#define USART_CR1 (*(volatile uint32_t*)0x4000440c)
#define USART_CR2 (*(volatile uint32_t*)0x40004410)
#define USART_CR3 (*(volatile uint32_t*)0x40004414)
#define USART_BRR (*(volatile uint32_t*)0x40004408)
#define USART_DR (*(volatile uint32_t*)0x40004404)
#define USART_SR (*(volatile uint32_t*)0x40004400)
#define GPIOA_AFRL (*(volatile uint32_t*)0x40020020)
#define GPIOA_ODR (*(volatile uint32_t*)0x40020014)


int main(void)

{

//GPIO clock enable
RCC_AHB1ENR |=(1U << 0);

//USART2 clock enable
RCC_APB1ENR |=(1U << 17);

//PA2 config

GPIOA_MODER &=~(3U << 4);

GPIOA_MODER |=(2U << 4);

//PA3
GPIOA_MODER &=~(3U << 6);

GPIOA_MODER |=(2U << 6);

////PA5
//
//GPIOA_MODER &=~(3U << 10);
//GPIOA_MODER |=(1U << 10);


//AFRL->> SELECT THE ALTERNATE FUNCTION

GPIOA_AFRL &=~(15U << 8);
GPIOA_AFRL |=(7U << 8);


GPIOA_AFRL &=~(15U <<12);
GPIOA_AFRL |=(7U << 12);

//CR1 UE SET 1

USART_CR1 |=(1U << 13);


// M BT CLEAR 0 START BIT

USART_CR1 &= ~(1U << 12);

//STOP BIT 0

USART_CR2 &=~(3U << 12);

//BRR
USART_BRR =0X008b;

//TE ENABLE
USART_CR1 |=(1U<<3);

//RE ENABLE
//USART_CR1 |=(1U <<2);

uint32_t count = 0 ;
while(count ==0){

//	while((USART_SR & (1U << 5))==0){
//				//WAIT UNTIL RXE TO 1
//			}
//
//
//	uint8_t data=USART_DR;







	//TXE  wait until 1
while((USART_SR & (1U << 7))==0)
{

}

USART_DR='A';
count =1;



//USART_DR=data;


//TC wait until complete

while ((USART_SR & (1U << 6)) == 0)
{

}


}
}
