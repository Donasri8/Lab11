#include "uart_ee627.h"
#include "tm4c123gh6pm.h"

void UART_setup(void)
{
    // Enable UART1 and GPIOC clocks
    SYSCTL_RCGCUART_R |= (1 << 1);   // UART1 clock enable
    SYSCTL_RCGCGPIO_R |= (1 << 2);   // Port C clock enable
    while((SYSCTL_PRUART_R & (1 << 1)) == 0);
    while((SYSCTL_PRGPIO_R & (1 << 2)) == 0);

    UART1_CTL_R &= ~(1 << 0); // Disable UART1

    // 9600 baud for 16 MHz clock
    UART1_IBRD_R = 104;
    UART1_FBRD_R = 11;
    UART1_LCRH_R = (0x3 << 5); // 8-bit, no parity, 1 stop bit
    UART1_CTL_R = (1 << 0) | (1 << 8) | (1 << 9); // Enable UART1, TXE, RXE

    GPIO_PORTC_AFSEL_R |= (1 << 4) | (1 << 5);  // PC4, PC5 alternate function
    GPIO_PORTC_PCTL_R &= ~0x00FF0000;           // Clear PCTL bits for PC4,5
    GPIO_PORTC_PCTL_R |=  (0x00220000);         // Set PC4,5 to UART1 RX,TX
    GPIO_PORTC_DEN_R |= (1 << 4) | (1 << 5);    // Enable digital
}

void UART_send(uint8_t data)
{
    while((UART1_FR_R & (1 << 5)) != 0); // Wait while TXFF=1
    UART1_DR_R = data;
}
