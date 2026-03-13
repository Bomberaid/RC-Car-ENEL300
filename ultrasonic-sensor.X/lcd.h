/* 
 * File:   lcd.h
 * Author: avink
 *
 * Created on April 22, 2025, 10:44 PM
 */

#ifndef LCD_H
#define	LCD_H

#ifdef	__cplusplus
extern "C" {
#endif

void LCDInit(void);
void updateDistance(float value, char line[]);
void updateMetal(int status);
void displayOnFirstLine(char str[]);
void displayOnSecondLine(char str[]);


#ifdef	__cplusplus
}
#endif

#endif	/* LCD_H */

