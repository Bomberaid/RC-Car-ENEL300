
#include <avr/io.h>
#include<avr/interrupt.h>

uint16_t duty_left = 500;                             // Set duty cycle to a percentage of the period (250 = 50%)
uint16_t duty_right = 500;

int main(void) {
    CCP = 0xd8; // Unlock protected I/O registers - pg 41
    
    CLKCTRL.OSCHFCTRLA = 0x14;                 // 8 MHz clock
    while (CLKCTRL.MCLKSTATUS & 0b00000001) {
        
    }
    
    //PORTMUX.TCAROUTEA = 0x02;                  // Portmux TCA0 applied to PORTC
    
    TCA0.SINGLE.CTRLA = (0x01) << 3 | 0x01;    // Divide by 16 and enable peripheral.
    TCA0.SINGLE.CTRLB = 0b00110011;            // Single-slope PWM, PA0 and PA1 enabled as single-slope PWM.
    //TCA0.SINGLE.CTRLB |= 0x01 << 4;            // PA0 and PA1 enabled as single-slope PWM
    TCA0.SINGLE.PER = 500-1;                   // Frequency set to 1kHz
    TCA0.SINGLE.CMP0 = duty_left;                   // Set to 1% duty cycle
    TCA0.SINGLE.CMP1 = duty_right;
    
    PORTA.DIRSET = 0x03;                       // PA0 & 1 set as output
    
    PORTD.DIRSET = 0b11110000;
    PORTA.DIRCLR = 0b01111000;
    
    while (1) {
        if (PORTA.IN & 0b00001000)
            PORTD.OUT = 0b10100000;
        else if (PORTA.IN & 0b00010000)
            PORTD.OUT = 0b01010000;
        else if (PORTA.IN & 0b00100000)
            PORTD.OUT = 0b10000000;
        else if (PORTA.IN & 0b01000000)
            PORTD.OUT = 0b00100000;
        else {
            PORTD.OUT = 0b00000000;
        }
        
//        if (PORTA.IN & 0b00001000)
//            PORTD.OUT = 0b10100000;
//        else if (PORTA.IN & 0b00010000)
//            PORTD.OUT = 0b01010000;
//        else if ((PORTA.IN & 0b00100000))
//        {
////            duty_right *= 0.50;
////            duty_left *= 0.00;
//            PORTD.OUT = 0b01100000;
//        }
//        else {
//            PORTD.OUT = 0b00000000;
////            duty_left = 300;
////            duty_right = 300;
//        }
        
//        if (PORTA.IN & 0b00010000)
//            duty_left += 500 * 0.20;
//        else if (PORTA.IN & 0b00000001)
//            duty_right += 500 * 0.20;
//        else {
//            duty_left = 500 * 0.75;
//            duty_right = 500 * 0.75;
//        }   
//        
//        if (PORTA.IN & 0b00000100)
//            PORTD.OUT = 0b10100000;
//        else if (PORTA.IN & 0b00001000)
//            PORTD.OUT = 0b01010000;
//        else
//            PORTD.OUT = 0b00000000;
            
    }
}