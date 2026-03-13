/*
 * CalculadoraBasica.c
 */ 

#define F_CPU 16000000L
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "KeyBoardLib/KeyBoardPoll.h"
#include "LEDLib/LCD.h"
#include "PinLib//GPIO.h"

// Declaraciones
void executeAction(char pressedKey);
void switchNumbers();
void clearAll();

// Globales
bool clearScreen = false;
bool pressFlag = false;
char pressedKey = 0;

char charNumberA[16] = {0};
char charNumberB[16] = {0};
	
float numberA = 0;
float numberB = 0;
float answer = 0;
	
char operation = 0;
int lastCheck = 0;

/* false = Numero A
 * true = Numero B
 */
bool currentNumberFlag = false;

int main(void){
	// Preparar puertos
	DDRD |= 0b00001111;
	DDRD &= 0b00001111;
	PORTD |= 0b11110000;
	PORTD &= 0b11110000;
	pinMode('B', 0, OUTPUT);
	
	// Preparar interrupcion
	PCICR |= 0b00000100;
	PCMSK2 |= 0b11110000;
	sei();
	
	// Preparar pantalla
	setPinStatus('B', 0, LOW);
	_delay_ms(20);
	setPinStatus('B', 0, HIGH);
	_delay_ms(20);
	
	lcd_init();
	lcd_goto_xy (0,0);
	
	// Ciclo principal
	while (1){
		// Detectar bandera
		if(pressFlag){
			// Detectar boton presionado
			pressedKey = PressedKey();
			
			// Realizar acciones
			if (pressedKey != 0){
				executeAction(pressedKey);
			}
			
			// Reset
			_delay_ms(10);
			pressFlag = false;
		}
	}
}

// Ejecutar accion en funcion del boton presionado
void executeAction(char pressedKey){
	// Limpiar pantalla
	if(clearScreen){
		lcd_clear();
		lcd_goto_xy(0, 0);
		_delay_ms(20);
		clearScreen = false;
	}
	
	// Ejecutar accion
	switch(pressedKey){
		case 'A': // Suma
			operation = '+';
			switchNumbers();
			
			lcd_goto_xy(1, 15);
			lcd_write_character(operation);
			break;
			
		case 'B': // Resta
			operation = '-';
			switchNumbers();
			
			lcd_goto_xy(1, 15);
			lcd_write_character(operation);
			break;
			
		case 'C': // Multiplicacion
			operation = '*';
			switchNumbers();
			
			lcd_goto_xy(1, 15);
			lcd_write_character(operation);
			break;
			
		case 'D': // Division
			operation = '/';
			switchNumbers();
			
			lcd_goto_xy(1, 15);
			lcd_write_character(operation);
			break;
			
		case '*': // Limpiar pantalla y memoria
			lcd_clear();
			clearAll();
			break;
			
		case '#': // Realizar operacion
			// Terminar proceso si no hay numeros
			if((charNumberA[0] == 0) || (charNumberB[0] == 0)){
				clearAll();
				lcd_clear();
				lcd_goto_xy(0, 0);
				_delay_ms(20);
				lcd_write_word("Error");
				clearScreen = true;
				return;
			}
		
			// Pasar de CHAR a FLOAT
			numberA = atof(charNumberA);
			numberB = atof(charNumberB);
		
			// Elegir operacion
			switch(operation){
				case '+':
					answer = numberA + numberB;
					break;
					
				case '-':
					answer = numberA - numberB;
					break;
				
				case '*':
					answer = numberA * numberB;
					break;
				
				case '/':
					if(numberB != 0){
						answer = numberA / numberB;
					}else{
						clearAll();
						lcd_clear();
						lcd_goto_xy(0, 0);
						_delay_ms(20);
						lcd_write_word("Indeterminado");
						clearScreen = true;
						return;
					}
					break;
				
				default:
					break;
			}
			
			// Formatear respuesta (Se modifico ToolChain AVR/GNU Linker para FLOATS)
			char charAns[32];
			int generatedChars = sprintf(charAns, "%.2f", answer);
			
			// Realizar accion si no se superan los 16 digitos
			lcd_clear();
			lcd_goto_xy(0, 0);
			if(generatedChars > 16){
				clearAll();
				_delay_ms(20);
				lcd_write_word("Fuera de rango");
				clearScreen = true;
			}else{
				_delay_ms(20);
				lcd_write_word(charAns);
				
				// Preparar variables
				clearAll();
				numberA = answer;
				snprintf(charNumberA, sizeof(charNumberA), "%.15s", charAns);
				currentNumberFlag = true;
			}
			break;
			
		default:
			// Escribir primer numero en pantalla
			if((currentNumberFlag) && (lastCheck < 5)){
				charNumberB[lastCheck] = pressedKey;
				lastCheck++;
				charNumberB[lastCheck] = '\0';
				
				lcd_goto_xy(1, 0);
				lcd_write_word(charNumberB);
				
			// Escribir segundo numero en pantalla
			}else if((currentNumberFlag == false) && (lastCheck < 5)){
				charNumberA[lastCheck] = pressedKey;
				lastCheck++;
				charNumberA[lastCheck] = '\0';
				
				lcd_goto_xy(0, 0);
				lcd_write_word(charNumberA);
			}
			break;
	}
}

// Intercambiar guardado de numeros
void switchNumbers(){
	// Limpiar control de arreglo
	lastCheck = 0;
	
	// Intercambiar numero a guardar
	if(currentNumberFlag == false){
		currentNumberFlag = true;
	}
}

// Realizar interrupcion
ISR(PCINT2_vect){
	if(!pressFlag){
		pressFlag = true;
	}
}

// Limpiar variables
void clearAll(){
	for(int i = 0; i < 15; i++){
		charNumberA[i] = 0;
		charNumberB[i] = 0;
	}
	
	numberA = 0;
	numberB = 0;
	currentNumberFlag = false;
	lastCheck = 0;
	operation = 0;
	pressedKey = 0;
}