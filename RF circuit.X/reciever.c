#include <avr/io.h>
#include<avr/interrupt.h>

int main(void) {
    PORTD.DIRSET = 0x1F;      // Sets Ports PD 1, 2, 3, 4 as output
    PORTA.DIRCLR = 0x1E;      // Sets Ports PD 0, 1, 2, 3 as input
    
    while(1) {
        if(PORTA.IN & 0b00000010)
            PORTD.OUT = 0b00000010;
        else if(PORTA.IN & 0b00000100)
            PORTD.OUT = 0b00000100;
        else if(PORTA.IN & 0b00001000)
            PORTD.OUT = 0b00001000;
        else if(PORTA.IN & 0b00010000)
            PORTD.OUT = 0b00010000;
        else
            PORTD.OUT = 0x00;
    }
}
