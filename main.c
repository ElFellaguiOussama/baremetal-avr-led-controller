#include <avr/io.h>
#include <avr/interrupt.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

int map(int x , int x0 , int x1 , int y0 , int y1){
    return y0 + ((x - x0) * (y1 - y0)) / (x1 - x0);
}
int constrain(int x , int min , int max){
    if(x>=max){ return max;}
    if(x<=min){ return min;}
    return x;
}

volatile uint8_t adc_reading;
volatile int adc_value;
char buffer[50] = "ADC VALUE : ";
char* p = buffer ;
ISR(USART_UDRE_vect){
    if(*p != '\0'){
        UDR0 = *p++;
    }
    else{
        UCSR0B &= ~(1<<5);
        p = buffer;
    }
}

ISR(ADC_vect){
    strcpy(buffer , "ADC VALUE : ");    
    adc_reading = ADCH ;
    adc_value = map(adc_reading , 0,255,0,100);
    itoa(adc_value , buffer + strlen("ADC VALUE : ") , 10);
    strcat(buffer , "%\r\n");
    UCSR0B |= (1<<5);
}




int main(){
    DDRD |= (1<<1); //OUTPUT TX
    DDRD |= (1<<6);
    UCSR0B |= (1<<3) | (1<<5); //interrupt enable
    UCSR0C = 0x00;
    UCSR0C |= (1<<1) | (1<<2); // 8 BIT 
    // BAUD RATE 9600
    int baud_value = 103;
    UBRR0H = (baud_value >> 8);
    UBRR0L = (baud_value & 0xFF);
    // ADC SETUP

    ADMUX = 0x00;
    ADMUX |= (1<<6);
    ADMUX |= (1<<0) | (1<<2) | (1<<5); //A5 + LEFT ADJUST
    ADCSRA |= (1<<7) | (1<<6) | (1<<5) | (1<<3) | (1<<2) | (1<<1) | (1<<0); // ENABLE INTERRUPTS AND PRESCALER 128
    ADCSRB = 0x00 ; 

    // PWM SETUP
    TCCR0A = 0x00;
    TCCR0A |= (1<<0) | (1<<1) | (1<<7);
    TCCR0B |= (1<<0) | (1<<1);


    sei();

    while(1){
        int constrained_adc = constrain(adc_value , 20 , 47);
        uint8_t brightness_led = map(constrained_adc , 20 , 47 , 255 , 0 );
        brightness_led = constrain(brightness_led , 0 , 255);
        OCR0A = brightness_led;

    }

    return 0;
}