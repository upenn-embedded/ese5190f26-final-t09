/*
 * LCD_GFX.c
 *
 * Created: 9/20/2021 6:54:25 PM
 *  Author: You
 */ 

#include "LCD_GFX.h"
#include "ST7735.h"
#include <stdlib.h>

static short min(short x0, short y0) {
    if (x0 > y0) {
        return y0;
    } else{
        return x0;
    }
}

static short max(short x0, short y0) {
    if (x0 > y0) {
        return x0;
    } else{
        return y0;
    }
}

/******************************************************************************
* Global Functions
******************************************************************************/

/**************************************************************************//**
* @fn			uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
* @brief		Convert RGB888 value to RGB565 16-bit color data
* @note
*****************************************************************************/
uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
{
	return ((((31*(red+4))/255)<<11) | (((63*(green+2))/255)<<5) | ((31*(blue+4))/255));
}

/**************************************************************************//**
* @fn			void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color)
* @brief		Draw a single pixel of 16-bit rgb565 color to the x & y coordinate
* @note
*****************************************************************************/
void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color) {
	LCD_setAddr(x,y,x,y);
	SPI_ControllerTx_16bit(color);
}

/**************************************************************************//**
* @fn			void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor)
* @brief		Draw a character starting at the point with foreground and background colors
* @note
*****************************************************************************/
void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor){
	uint16_t row = character - 0x20;		//Determine row of ASCII table starting at space
	int i, j;
	if ((LCD_WIDTH-x>7)&&(LCD_HEIGHT-y>7)){
		for(i=0;i<5;i++){
			uint8_t pixels = ASCII[row][i]; //Go through the list of pixels
			for(j=0;j<8;j++){
				if ((pixels>>j)&1==1){
					LCD_drawPixel(x+i,y+j,fColor);
				}
				else {
					LCD_drawPixel(x+i,y+j,bColor);
				}
			}
		}
	}
}


/******************************************************************************
* LAB 4 TO DO. COMPLETE THE FUNCTIONS BELOW.
* You are free to create and add any additional files, libraries, and/or
*  helper function. All code must be authentically yours.
******************************************************************************/

/**************************************************************************//**
* @fn			void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
* @brief		Draw a colored circle of set radius at coordinates
* @note
*****************************************************************************/
void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
{
	short dx = radius;
    short dy = 0;
    
    while(dy <= radius) {
        while (((long)dx*dx + (long)dy*dy) > (long)radius*radius) {
            dx--;
        }
        short left= x0 - dx;
        short right = x0 + dx;
        short bottomY = y0+dy;
        short topY = y0 - dy;
        
        left = max(left, 0);
        right = min(LCD_WIDTH - 1, right);
        if (right >= 0 && left <= LCD_WIDTH - 1) {
            if (bottomY < LCD_HEIGHT) {
                LCD_drawBlock(left, bottomY, right, bottomY, color);
            }
            if (topY >= 0) {
                LCD_drawBlock(left, topY, right, topY, color);
            }
        }
        dy++;
    }
    
}

/**************************************************************************//**
* @fn			void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
* @brief		Draw a line from and to a point with a color
* @note
*****************************************************************************/
void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
{
	// Fill this out
    //horizontal or vertical
    if (x0 == x1 || y0 == y1) {
        if ((x0 < 0 && x1 < 0) || (x0 > LCD_WIDTH - 1 && x1 > LCD_WIDTH - 1) ||
            (y0 < 0 && y1 < 0) || (y0 > LCD_HEIGHT - 1 && y1 > LCD_HEIGHT - 1)) {
            return;
        }
        x0 = max(0, x0);
        x0 = min(x0, LCD_WIDTH - 1);
        y0 = max(0, y0);
        y0 = min(y0, LCD_HEIGHT - 1);
        x1 = max(0, x1);
        x1 = min(x1, LCD_WIDTH - 1);
        y1 = max(0, y1);
        y1 = min(y1, LCD_HEIGHT - 1);
        LCD_drawBlock((uint8_t)x0, (uint8_t)y0, (uint8_t)x1, (uint8_t)y1, c);  
        return;
    }
    
    //Bresenham
    short DX = abs(x1 - x0);
    short DY = abs(y1 - y0);
    
    short error = 0;
    
    short sx = -1;
    short sy = -1;
    
    if (x1 > x0) {
        sx = 1;
    }
    if (y1 > y0) {
        sy = 1;
    }
    
    short currX = x0;
    short currY = y0;
    if (DX > DY) {
        while (1) {
            if (currX >= 0 && currX <= LCD_WIDTH - 1 && currY >= 0 && currY <= LCD_HEIGHT - 1) {
                LCD_drawPixel(currX, currY, c);
            }
            if (currX == x1 && currY == y1) {
                return;
            }
            error += DY;
            if (2 * error >= DX) {
                currY += sy;
                error -= DX;
            }
            currX += sx;
        }
    } else {
        //y is major axis
        while (1) {
            if (currX >= 0 && currX <= LCD_WIDTH - 1 && currY >= 0 && currY <= LCD_HEIGHT - 1) {
                LCD_drawPixel(currX, currY, c);
            }
            if (currX == x1 && currY == y1) {
                return;
            }
            error += DX;
            if (2 * error >= DY) {
                currX += sx;
                error -= DY;
            }
            currY += sy;
        }
    }
    return;
}

/**************************************************************************//**
* @fn			void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
* @brief		Draw a colored block at coordinates
* @note
*****************************************************************************/
void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
{
    //not using draw pixel -  take too long
    uint8_t x0temp = min(x0, x1);
    x1 = max(x0, x1);
    x0 = x0temp;
    
    uint8_t y0temp = min(y0, y1);
    y1 = max(y0, y1);
    y0 = y0temp;
    
    if (x0 > LCD_WIDTH - 1 || y0 > LCD_HEIGHT - 1) {
        return;
    }
    
    if (x1 >= LCD_WIDTH){
        x1 = LCD_WIDTH - 1;
    }
    if (y1 >= LCD_HEIGHT){
        y1 = LCD_HEIGHT - 1;
    }
    
    LCD_setAddr(x0, y0, x1, y1);
    clear(LCD_PORT, LCD_TFT_CS);   // select the LCD, CS active low select, LCD listens when low
    set(LCD_PORT, LCD_DC);         // low = command byte. high = data byte
    
    for (int x = x0; x <= x1; x++) {
        for (int y = y0; y <= y1; y++) {
            SPI_ControllerTx_16bit_stream(color);
        }
    }
    set(LCD_PORT, LCD_TFT_CS);     // deselect
}

/**************************************************************************//**
* @fn			void LCD_setScreen(uint16_t color)
* @brief		Draw the entire screen to a color
* @note
*****************************************************************************/
void LCD_setScreen(uint16_t color) 
{
	LCD_drawBlock(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1, color);
}

/**************************************************************************//**
* @fn			void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
* @brief		Draw a string starting at the point with foreground and background colors
* @note
*****************************************************************************/
void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
{
    if (y > LCD_HEIGHT - 8) {
            return;
    }
    char *pointer = str;
    uint8_t drawX = x;
    uint8_t drawY = y;
	while (*pointer != '\0') {
        if (drawX > LCD_WIDTH - 8) {
            drawX = 5;
            drawY = drawY + 9;
        }
        if (drawY > LCD_HEIGHT - 8) {
            return;
        }
        LCD_drawChar(drawX, drawY, (uint16_t)*pointer, fg, bg);
        drawX = drawX + 6;
        pointer++;
    }
}