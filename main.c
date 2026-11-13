
#define F_CPU 16000000UL

#include <xc.h>
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>
#include "uart.h"

#define ROTARY_A 0
#define ROTARY_B 1
#define SLIDER   2

// Slider powered at 3.3V, ADC reference at 5V
#define SLIDER_MAX 675

uint8_t volume_A = 0;
uint8_t volume_B = 0;

// Initialize ADC
void ADC_init(void)
{
    // AVCC = 5V reference
    ADMUX = (1 << REFS0);

    // Enable ADC, prescaler 128
    ADCSRA = (1 << ADEN) |
             (1 << ADPS2) |
             (1 << ADPS1) |
             (1 << ADPS0);

    // PC0, PC1, PC2 as inputs
    DDRC &= ~((1 << DDC0) |
              (1 << DDC1) |
              (1 << DDC2));

    // Disable pull-ups
    PORTC &= ~((1 << PORTC0) |
               (1 << PORTC1) |
               (1 << PORTC2));
}

// Read ADC channel
uint16_t ADC_read(uint8_t channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);

    // Start conversion
    ADCSRA |= (1 << ADSC);

    // Wait until finished
    while (ADCSRA & (1 << ADSC));

    return ADC;
}

// Calculate track volumes
void update_volumes(void)
{
    uint16_t rotaryA = ADC_read(ROTARY_A);
    uint16_t rotaryB = ADC_read(ROTARY_B);
    uint16_t slider = ADC_read(SLIDER);

    if (slider > SLIDER_MAX)
        slider = SLIDER_MAX;

    // Rotary potentiometer volume: 0 to 30
    uint8_t base_A = (uint32_t)rotaryA * 30 / 1023;
    uint8_t base_B = (uint32_t)rotaryB * 30 / 1023;

    // Crossfade between tracks
    volume_A = (uint32_t)base_A *
               (SLIDER_MAX - slider) / SLIDER_MAX;

    volume_B = (uint32_t)base_B *
               slider / SLIDER_MAX;
}

int main(void)
{
    uart_init();
    ADC_init();

    printf("MiniMix Volume Control Started\r\n");

    while (1)
    {
        update_volumes();

        printf("Track A: %u | Track B: %u\r\n",
               (unsigned int)volume_A,
               (unsigned int)volume_B);

        _delay_ms(40);
    }
}
