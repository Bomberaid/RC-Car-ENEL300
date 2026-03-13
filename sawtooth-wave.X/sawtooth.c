/*
 * File:   sawtooth-wave.c
 * Author: alvin
 *
 * Created on March 11, 2025, 2:30 PM
 */


#include <avr/io.h>

unsigned short nSmp = 20; 
unsigned short wave[20];//{ 127, 166, 202, 230, 248, 255, 248, 230, 202, 166, 127, 88, 52, 24, 6, 0, 6, 24, 52, 88 };

int main(void) {

    // -- Clock Configuration --
    
    // Set internal clock frequency to 16 MHz.
    CCP = 0xd8;
    CLKCTRL.OSCHFCTRLA = 0b00011100;
    while( CLKCTRL.MCLKSTATUS & 0b00000001 ){
        ;
    }
    TCA0.SINGLE.CTRLA = 0b00001001;

    // -- DAC Configuration --
    
    // Set PD6 to be the DAC output and enable the DAC.
    DAC0.CTRLA = 0b01000001;
    
    // Configure to use VDD as the reference level.
    VREF.DAC0REF = 0b10000101;
    
    TCA0.SINGLE.PER = 0xffff;

    for (int i = 0; i < nSmp; i++) {
        wave[i] = 13 * i;
    }
    
    unsigned int delay = 300;
    unsigned short n = 0;
    while (1) {
        DAC0.DATAH = wave[n];
        n = (n+1) % nSmp;
        while( TCA0.SINGLE.CNT <= delay);
        TCA0.SINGLE.CNT = 0;
    }
}


