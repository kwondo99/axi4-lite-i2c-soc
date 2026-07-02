/*
 * LCD.c
 *
 *  I2C(PCF8574) 4-bit HD44780 LCD driver
 *  - reg0에 {rs, data} write 시 HW가 cmd_start 펄스를 만들어
 *    한 글자(니블4개)를 I2C로 전송한다.
 *  - reg1 bit0(busy) 폴링으로 핸드셰이크한다.
 */

#include "LCD.h"
#include "xil_io.h"
#include "../../common/delay/delay.h"

/* busy(=1)가 풀릴 때까지 대기 */
static void LCD_WaitIdle(void)
{
    while (Xil_In32(I2C_LCD_BASE + LCD_REG_STAT) & 0x1) {
        ; /* busy */
    }
}

/* 1바이트 전송 (rs=0:명령, rs=1:데이터) */
static void LCD_Send(uint8_t data, uint8_t rs)
{
    uint32_t val = ((uint32_t)(rs & 0x1) << 8) | (uint32_t)data;

    LCD_WaitIdle();
    Xil_Out32(I2C_LCD_BASE + LCD_REG_CMD, val);  /* 쓰는 순간 cmd_start */
    LCD_WaitIdle();
}

void LCD_Cmd(uint8_t cmd)
{
    LCD_Send(cmd, 0);
}

void LCD_Data(uint8_t data)
{
    LCD_Send(data, 1);
}

void LCD_Clear(void)
{
    LCD_Cmd(0x01);     /* clear display */
    delay_ms(2);       /* >1.5ms */
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? 0x00 : 0x40;
    LCD_Cmd(0x80 | (addr + col));
}

void LCD_Print(const char *s)
{
    while (*s) {
        LCD_Data((uint8_t)*s++);
    }
}

void LCD_PrintAt(uint8_t row, uint8_t col, const char *s)
{
    LCD_SetCursor(row, col);
    LCD_Print(s);
}

void LCD_Init(void)
{
    delay_ms(50);      /* 전원 안정화(>40ms) */

    /* HD44780 4-bit 모드 진입 시퀀스 */
    LCD_Cmd(0x33);
    LCD_Cmd(0x32);
    LCD_Cmd(0x28);     /* 4-bit, 2 line, 5x8 */
    LCD_Cmd(0x0C);     /* display ON, cursor OFF */
    LCD_Cmd(0x06);     /* entry mode: auto increment */
    LCD_Clear();
}
