/*
 * CalculadoraBasica.c
 *
 * Created: 4/3/2026 02:09:52
 * Author : jhare
 */ 

#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include <stdlib.h>
#include "KeyBoardLib/KeyBoardPoll.h"
#include "LEDLib/LCD.h"

char numAStr[6] = {0};
char numBStr[6] = {0};
char opt = 0;

int numA = 0;
int numB = 0;

int lastCheck = 0;

int currentNumFlag = 0; // 0 = numA, 1 = numB

char pressed_key = 0;


int resultado = 0;

int main(void)
{
    
    
    DDRD |= 0b00001111; // D0-D3: Outputs 
	DDRD &= 0b00001111; // D4-D7: Inputs
    PORTD |= 0b11110000; // D4-D7 Enable Pull-ups 
	PORTD |= 0b00001111; // D0-D3 Outputs high
	
    lcd_init();
    lcd_goto_xy (0,0);
    
    
    
    while (1)
    {
	    pressed_key = PressedKey();
	    
	    if (pressed_key != 0)
	    {
		    lcd_write_character (pressed_key);
			 _delay_ms(10);
			 
			 registerWrited(pressed_key);
			 
	    }
    }
}


void registerWrited(int pressed_key)
{
	switch(pressed_key){
		case 'A':
			opt = '+';
			interchangeNumbers();
			break;
		
		case 'B':
			opt = '-';
			interchangeNumbers();
			break;
		
		case 'C':
			opt = 'x';
			interchangeNumbers();
			break;
		case 'D':
			opt = '/';
			interchangeNumbers();
			break;
		
		case '*':
			numA = 0;
			numB = 0;
			for(int i=0;i<6;i++){
				numAStr[i] = 0;
				numBStr[i] = 0;
			}
			currentNumFlag = 0;
			lastCheck = 0;
			opt = 0;
			pressed_key = 0;
			lcd_clear();
			break;
		case '#':
			interchangeNumbers();
			switch(opt){
				case '+':
					resultado = numA + numB;
					break;
				
				case '-':
					resultado = numA - numB;
					break;
				
				case 'x':
					resultado = numA * numB;
					break;
				
				case '/':
					if(numB != 0)
						resultado = numA / numB;
					else
						lcd_write_word("Error");
						lastCheck = 0;
						numA = 0;
						numB = 0;
						for(int i=0;i<6;i++){
							numAStr[i] = 0;
							numBStr[i] = 0;
						}
						currentNumFlag = 0;
						opt = 0;
						return;
					break;
			}
			char str[16] = {0};
			 sprintf(str, "%d", resultado);
			 str[15] = '\0';
			 lcd_write_word(str);
			 
			 lastCheck = 0;
			 numA = 0;
			 numB = 0;
			 for(int i=0;i<6;i++){
				 numAStr[i] = 0;
				 numBStr[i] = 0;
			 }
			 currentNumFlag = 0;
			 opt = 0; 
			 break;
			 
			 
		default:
			if(currentNumFlag == 0 && lastCheck < 5)
			{
				numAStr[lastCheck] = pressed_key;
				lastCheck ++;
				numAStr[lastCheck] = '\0';
				
			} else if (currentNumFlag == 1 && lastCheck < 5){
				numBStr[lastCheck] = pressed_key;
				lastCheck ++;
				numBStr[lastCheck] = '\0';
			}
		
		
		
		
	}
}

void interchangeNumbers(void)
{
	lastCheck = 0;
	if(currentNumFlag == 0)
	{
		
		numA = atoi(numAStr);
		currentNumFlag = 1;
	} else {
		
		numB = atoi(numBStr);
		currentNumFlag = 0;
	}
}
