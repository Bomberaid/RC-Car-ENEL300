#define F_CPU 8000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define DISPLAY_ADDR 0x27

void I2CWrite(uint8_t addr, uint8_t data) {
    TWI0.MADDR = addr << 1;
    while (!(TWI0.MSTATUS & TWI_WIF_bm));
    TWI0.MDATA = data;
    while (!(TWI0.MSTATUS & TWI_WIF_bm));
    TWI0.MCTRLB = TWI_MCMD_STOP_gc;
    _delay_ms(1);
}

void LCDWrite(uint8_t nibble, uint8_t rs, uint8_t rw, uint8_t backlight) {
    uint8_t d = (nibble << 4) | (backlight << 3) | (rw << 1) | rs;
    I2CWrite(DISPLAY_ADDR, d);
    I2CWrite(DISPLAY_ADDR, d | 0x04);
    I2CWrite(DISPLAY_ADDR, d & ~0x04);
}

static inline void LCDCommand(uint8_t cmd) {
    LCDWrite(cmd >> 4, 0, 0, 1);
    LCDWrite(cmd & 0x0F, 0, 0, 1);
}

static inline void LCDData(uint8_t dat) {
    LCDWrite(dat >> 4, 1, 0, 1);
    LCDWrite(dat & 0x0F, 1, 0, 1);
}

void LCDInit(void) {
    // PA2=SDA, PA3=SCL as inputs with pull?ups
    PORTA.DIRCLR    = PIN2_bm | PIN3_bm;
    PORTA.PIN2CTRL |= PORT_PULLUPEN_bm;
    PORTA.PIN3CTRL |= PORT_PULLUPEN_bm;

    // Select 16 MHz internal oscillator
    CCP = CCP_IOREG_gc;
    CLKCTRL.OSCHFCTRLA = CLKCTRL_FRQSEL_16M_gc;
    while (!(CLKCTRL.MCLKSTATUS & CLKCTRL_OSCHFS_bm));

    // TWI0 @ 100 kHz ? just ENABLE it, no MASTER bit
    TWI0.MBAUD  = 67;
    TWI0.MCTRLA = TWI_ENABLE_bm;
    TWI0.MSTATUS = TWI_BUSSTATE_IDLE_gc;

    // Init LCD (per SPLC780D datasheet)
    _delay_ms(50);
    LCDWrite(0x03, 0, 0, 1); _delay_ms(5);
    LCDWrite(0x03, 0, 0, 1); _delay_ms(5);
    LCDWrite(0x03, 0, 0, 1); _delay_ms(5);
    LCDWrite(0x02, 0, 0, 1); _delay_ms(1);

    LCDCommand(0x28);   // 4?bit, 2?line
    LCDCommand(0x0C);   // display on, cursor off
    LCDCommand(0x06);   // inc cursor
    LCDCommand(0x01);   // clear
    _delay_ms(2);
}

void LCDSetCursor(uint8_t col, uint8_t row) {
    static const uint8_t off[2] = { 0x00, 0x40 };
    LCDCommand(0x80 | (col + off[row&1]));
}

void LCDPrint(const char *s) {
    while (*s) LCDData(*s++);
}

void displayOnFirstLine(char str[]) {
    LCDSetCursor(0,0);
    LCDPrint(str);
}

void displayOnSecondLine(char str[]) {
    LCDSetCursor(0,1);
    LCDPrint(str);
}

void updateDistance(float value, char line[]) {
    char disChar [7];
    sprintf(disChar, "%.1f", value);
      
    for (int i = 9; i < 14; i++) {
        line [i] = disChar[i-9];
    }
    displayOnFirstLine(line);
}

void updateMetal(int status) {
    if (status == 0) {
        displayOnSecondLine("Metal Stat: OFF ");
    }
    else {
        displayOnSecondLine("Metal Stat: ON");
    }
}

//int main(void) {
//    LCDInit();
//    char firstLine[] = "hello";
//    char secondLine[] = "world";
//    displayOnFirstLine(firstLine);
//    displayOnSecondLine(secondLine);
////    double distanceValue = 100.0;
////    bool metalStatus = false;
//  
////    while (1) {
////        distanceValue += 1;
////        updateDistance(distanceValue, firstLine);
////        updateMetal(metalStatus);
////    }
//    
//    while (1) {
//        ;
//    }
//  
//    return 0;
//}


