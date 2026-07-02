/*
 * LCD.h
 *
 *  I2C(PCF8574) 4-bit HD44780 LCD driver
 */

#ifndef SRC_DRIVER_LCD_LCD_H_
#define SRC_DRIVER_LCD_LCD_H_

#include <stdint.h>
#include "xparameters.h"

#define I2C_LCD_BASE   XPAR_I2C_LCD_0_S00_AXI_BASEADDR

/* register offsets */
#define LCD_REG_CMD    0x00   /* write: bit[7:0]=data, bit[8]=rs -> cmd_start */
#define LCD_REG_STAT   0x04   /* read : bit[0]=busy */

void LCD_Init(void);
void LCD_Cmd(uint8_t cmd);
void LCD_Data(uint8_t data);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Clear(void);
void LCD_Print(const char *s);
void LCD_PrintAt(uint8_t row, uint8_t col, const char *s);

#endif /* SRC_DRIVER_LCD_LCD_H_ */
