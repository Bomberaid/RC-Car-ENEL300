#include <avr/io.h>
#include <avr/interrupt.h>
//#include "lcd.h"

double metal_value[100];
uint8_t metal_count = 100;
//double ultrasonic_value[20];
//uint8_t ultrasonic_count = 20;
//uint16_t duty = 5;                                    // Set duty cycle to only 1% so that pulse is 10 us
//double dist;
double frequency;

uint16_t duty_left = 500;                             // Set duty cycle to a percentage of the period (250 = 50%)
uint16_t duty_right = 500;

int main(void) {
    //LCDInit();
//    char firstLine[] = "distance    cm";
//    char secondLine[] = "world";
//    displayOnFirstLine(firstLine);
//    displayOnSecondLine(secondLine);
    CCP = 0xd8; // Unlock protected I/O registers - pg 41
    
    CLKCTRL.OSCHFCTRLA = 0x14;                 // 8 MHz clock
    while (CLKCTRL.MCLKSTATUS & 0b00000001) {
        
    }
    
    //PORTMUX.TCAROUTEA = 0x02;                  // Portmux TCA0 applied to PORTC
    
    TCA0.SINGLE.CTRLA = (0x01) << 3 | 0x01;    // Divide by 16 and enable peripheral.
    TCA0.SINGLE.CTRLB = 0b00110011;            // Single-slope PWM, PA0, PA1, and PA2 enabled as single-slope PWM.
    TCA0.SINGLE.PER = 500-1;                   // Frequency set to 1kHz
    TCA0.SINGLE.CMP0 = duty_left;              
    TCA0.SINGLE.CMP1 = duty_right;
    //TCA0.SINGLE.CMP2 = duty;                   // Set to 1% duty cycle (for ultrasonic sensor)
    
    PORTA.DIRSET = 0x07;                       // PA0 & 1 & 2 set as output
    
    PORTD.DIRSET = 0b11110000;
    PORTA.DIRCLR = 0b11111000;
    PORTC.DIRCLR = 0b00001111;
    
    // Metal Detector
    EVSYS.CHANNEL0 = 0x47;                     // PORTA Pin 7 = PA7
    EVSYS.USERTCB2CAPT = 0x01;                 // Choose Channel 0
    TCB2.INTCTRL = 0X01;                       // Capture interrupt enabled
    TCB2.EVCTRL = 0x01;                        // Enable input capture event
    TCB2.CTRLB = 0x04;                         // Input capture PW Measurement Mode
    TCB2.CTRLA = 0x01;                         // No clock division and TCB enabled
    
//    // Metal Detector
//    EVSYS.CHANNEL2 = 0x40;                     // PORTC Pin 0 = PA0
//    EVSYS.USERTCB0CAPT = 0x03;                 // Choose Channel 2
//    TCB0.INTCTRL = 0X01;                       // Capture interrupt enabled
//    TCB0.EVCTRL = 0x01;                        // Enable input capture event
//    TCB0.CTRLB = 0x03;                         // Input capture Frequency Measurement Mode
//    TCB0.CTRLA = 0x01;                         // No clock division and TCB enabled
    
    sei();                                     // Enable global interrupts
    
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
          
    }
}

double distance(int cnt) {
    double time_us = cnt / 8;
    return 0.01715 * time_us;
}

double calculate_frequency(int cnt) {
    double time = cnt / 8000000.00;
    double freq = 1.00 / time;
    return freq;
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

// Ultrasonic Interrupt
ISR(TCB2_INT_vect)
{
    TCB2.INTFLAGS = 0x01;                      // Clear flag
    //TCA0.SINGLE.CMP0 = duty;                   // Set to 5% duty cycle
//    ultrasonic_value[ultrasonic_count] = distance(TCB2.CCMP);
//    ultrasonic_count++;
//    
//    char firstLine[] = "distance    cm";
//            
//    if(ultrasonic_count >= 20)
//        ultrasonic_count = 0;
//    
//    dist = get_average(ultrasonic_value, 20);
//    
//    updateDistance(dist, firstLine);
    
    metal_value[metal_count] = calculate_frequency(TCB2.CCMP);                  // Read the CNT value
    metal_count++;
   
    
    if(metal_count >= 100)
    {
        metal_count = 0;
    }
    
    frequency = get_average(metal_value, 100);
    
    PORTD.DIRSET = 0b00000010;
    if (frequency > 36200) {
        PORTD.OUT = 0b00000010;
        //updateMetal(1);
    }
    else {
        PORTD.OUT = 0x0;
    }
}

// Metal Detector Interrupt
//ISR(TCB0_INT_vect)
//{
//    TCB0.INTFLAGS = 0x01;                      // Clear flag
//    //TCA0.SINGLE.CMP0 = duty;                   // Set to 5% duty cycle
//    metal_value[metal_count] = calculate_frequency(TCB0.CCMP);                  // Read the CNT value
//    metal_count++;
//   
//    
//    if(metal_count >= 20)
//    {
//        metal_count = 0;
//    }
//    
//    frequency = get_average(metal_value, 20);
//    
//    PORTD.DIRSET = 0b00000010;
//    if (frequency > 15250) {
//        PORTD.OUT = 0b00000010;
//        //updateMetal(1);
//    }
//    else {
//        PORTD.OUT = 0x0;
//    }
//}

