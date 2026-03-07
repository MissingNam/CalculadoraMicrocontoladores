/*
 * GccLibrary2.c
 *
 * Created: 4/3/2026 12:43:21
 * Author : jhare
 */ 

#include <avr/io.h>
#include <util/delay.h>
#include "KeyBoardPoll.h"

char PressedKey(void)
{
	char key = 0;
	
	PORTD = 0b11110111;
	_delay_ms(10);
	if(!(PIND & (1<<PIND7)))key = '1';
	if(!(PIND & (1<<PIND6)))key = '4';
	if(!(PIND & (1<<PIND5)))key = '7';
	if(!(PIND & (1<<PIND4)))key = '*';
	
	if(key!=0) {
		PORTD = 0b11110000;
		return key;
	}
	
	PORTD = 0b11111011;
	_delay_ms(10);
	if(!(PIND & (1<<PIND7)))key = '2';
	if(!(PIND & (1<<PIND6)))key = '5';
	if(!(PIND & (1<<PIND5)))key = '8';
	if(!(PIND & (1<<PIND4)))key = '0';
	
	if(key!=0) {
		PORTD = 0b11110000;
		return key;
	}
	
	PORTD = 0b11111101;
	_delay_ms(10);
	if(!(PIND & (1<<PIND7)))key = '3';
	if(!(PIND & (1<<PIND6)))key = '6';
	if(!(PIND & (1<<PIND5)))key = '9';
	if(!(PIND & (1<<PIND4)))key = '#';
	
	if(key!=0) {
		PORTD = 0b11110000;
		return key;
	}
	
	PORTD = 0b11111110;
	_delay_ms(10);
	if(!(PIND & (1<<PIND7)))key = 'A';
	if(!(PIND & (1<<PIND6)))key = 'B';
	if(!(PIND & (1<<PIND5)))key = 'C';
	if(!(PIND & (1<<PIND4)))key = 'D';
	
	PORTD = 0b11110000;
	return key;
}