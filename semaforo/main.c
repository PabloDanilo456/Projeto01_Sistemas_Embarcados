/*
 * semaforo.c
 *
 * Created: 22/01/2026 16:35:30
 * Author : pablo Danilo
 */ 

#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>

volatile uint16_t contador_ms = 0;

/* Interrupção externa do botão (INT0) */
ISR(INT0_vect)
{
	// Só inicia o ciclo se estiver no verde
	if (contador_ms == 0)
	{
		contador_ms = 1; // inicia o ciclo
	}
}

/* Interrupção do Timer0 (1 ms) */
ISR(TIMER0_COMPA_vect)
{
	// VERDE eterno (esperando botão)
	if (contador_ms == 0)
	{
		PORTB &= ~((1 << PB4) | (1 << PB5)); // desliga amarelo e vermelho
		PORTB |=  (1 << PB3);               // liga verde
		return;
	}

	contador_ms++;

	// AMARELO por 1 segundo
	if (contador_ms <= 1000)
	{
		PORTB &= ~((1 << PB3) | (1 << PB5));
		PORTB |=  (1 << PB4);
	}
	// VERMELHO por 5 segundos
	else if (contador_ms <= 6000)
	{
		PORTB &= ~((1 << PB3) | (1 << PB4));
		PORTB |=  (1 << PB5);
	}
	// Fim do ciclo ? volta ao verde
	else
	{
		contador_ms = 0;
	}
}

int main(void)
{
	// LEDs como saída
	DDRB |= (1 << PB3) | (1 << PB4) | (1 << PB5);
	PORTB &= ~((1 << PB3) | (1 << PB4) | (1 << PB5));

	// Botão em PD2 (INT0)
	DDRD &= ~(1 << PD2);
	PORTD |=  (1 << PD2); // pull-up interno

	// Timer0 em modo CTC (1 ms)
	TCCR0A = 0b00000010;
	TCCR0B = 0b00000011;
	OCR0A  = 249;
	TIMSK0 = 0b00000010;

	// INT0 na borda de descida
	EICRA = 0b00000010;
	EIMSK = 0b00000001;

	sei();

	while (1)
	{
		// tudo acontece nas interrupções
	}
}
