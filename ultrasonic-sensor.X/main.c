
#include <avr/io.h>
#include<avr/interrupt.h>

#include "lcd.h"

double value[20];
uint8_t count = 0;
uint16_t duty = 5;                             // Set duty cycle to only 1% so that pulse is 10 us
double dist;

int main(void) {
    LCDInit();
    CCP = 0xd8; // Unlock protected I/O registers - pg 41
    
    CLKCTRL.OSCHFCTRLA = 0x14;                 // 8 MHz clock
    while (CLKCTRL.MCLKSTATUS & 0b00000001) {
        
    }
    
    //PORTMUX.TCAROUTEA = 0x02;                  // Portmux TCA0 applied to PORTC
    
    TCA0.SINGLE.CTRLA = (0x01) << 3 | 0x01;    // Divide by 16 and enable peripheral.
    TCA0.SINGLE.CTRLB = 0x03;                  // Single-slope PWM
    TCA0.SINGLE.CTRLB |= 0x01 << 4;            // PA0 enabled as single-slope PWM
    TCA0.SINGLE.PER = 500-1;                     // Frequency set to 1kHz
    TCA0.SINGLE.CMP0 = duty;                    // Set to 1% duty cycle
    
    PORTA.DIRSET = 0x01;                       // PA0 set as output
    PORTC.DIRSET = 0x01;                       // PC0 set as output
    
    EVSYS.CHANNEL0 = 0x47;                     // PORTA Pin 2 = PA2
    EVSYS.USERTCB2CAPT = 0x01;                 // Choose Channel 0
    TCB2.INTCTRL = 0X01;                       // Capture interrupt enabled
    TCB2.EVCTRL = 0x01;                        // Enable input capture event
    TCB2.CTRLB = 0x04;                         // Input capture PW Measurement Mode
    //TCB2.CTRLB = 0x03;                         // Input capture Frequency Measurement Mode
    TCB2.CTRLA = 0x01;                         // No clock division and TCB enabled
    
    
    sei();                                     // Enable global interrupts
    
    
    while (1) {
        
    }
}

double distance(int cnt) {
    double time_us = cnt / 8;
    return 0.01715 * time_us;
}

double get_average(double arr[], int n) {
    double sum = 0;

    // Find the sum of all elements
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
  	
  	// Return the average
    return (double)sum / n;
}

ISR(TCB2_INT_vect)
{
    TCB2.INTFLAGS = 0x01;                      // Clear flag
    TCA0.SINGLE.CMP0 = duty;                   // Set to 5% duty cycle
    value[count] = distance(TCB2.CCMP);
    count++;
    
    char firstLine[] = "distance    cm";
    
    if(count >= 20)
        count = 0;
    
    dist = get_average(value, 20);
    
    updateDistance(dist, firstLine);
    
}

