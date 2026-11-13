
#define F_CPU 16000000UL

#include <xc.h>
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>
#include "uart.h"
#include <avr/interrupt.h>
#include <util/atomic.h>

#define ROTARY_A 0
#define ROTARY_B 1
#define SLIDER   2
#define DEBOUNCE_MS         30           // Debounce time in ms

// Slider powered at 3.3V, ADC reference at 5V
#define SLIDER_MAX 675

uint8_t volume_A = 0;
uint8_t volume_B = 0;

// Track play state
volatile uint8_t trackA_play = 0;
volatile uint8_t trackB_play = 0;
volatile uint16_t count = 0;    // ms
volatile uint16_t last_press_A = 0;
volatile uint16_t last_press_B = 0;

uint16_t time_A = 0;
uint16_t time_B = 0;
uint16_t time_slider = 0;

#define NUM_SAMPLES 25

uint16_t timestamps_A[NUM_SAMPLES];
uint16_t timestamps_B[NUM_SAMPLES];
uint16_t timestamps_slider[NUM_SAMPLES];

void button_init(void){

    // Configure PD2 (Track A) and PD3 (Track B) as inputs
    DDRD &= ~((1 << DDD2) | (1 << DDD3));
    PORTD |= (1 << PORTD2) | (1 << PORTD3);

    // Enable pin changeinterrupts
    PCMSK2 |= (1 << PCINT18) | (1 << PCINT19);
    PCICR  |= (1 << PCIE2);
}

void timer0_init(void){
    // Set Timer0 to CTC Mode (Mode 2) for 1ms ticks
    TCCR0A |= (1 << WGM01);
    TCCR0A &= ~(1 << WGM00);
    TCCR0B &= ~(1 << WGM02);

    // Reset counter
    TCNT0 = 0;

    // 1ms tick: (16MHz / 64) / 250 = 1000Hz
    OCR0A = 249;

    // Enable Timer0 Compare Match A interrupt
    TIMSK0 |= (1 << OCIE0A);

    // Start Timer0 divided by 64
    TCCR0B &= ~(1 << CS02);
    TCCR0B |= (1 << CS01) | (1 << CS00);
}

// Timer0 Compare Match A interrupt
ISR(TIMER0_COMPA_vect)
{
    count += 1;  // Increment ms counter
}

// Check for button presses
ISR(PCINT2_vect)
{
    // Track A button is pressed, PD2 low 
    if (!(PIND & (1 << PIND2)) && (count - last_press_A >= DEBOUNCE_MS)) {
        trackA_play ^= 1;   // Toggle play
        last_press_A = count;   // Reset debounce timer
    }

    // Track B button is pressed, PD3 low
    if (!(PIND & (1 << PIND3)) && (count - last_press_B >= DEBOUNCE_MS)) {
        trackB_play ^= 1;   
        last_press_B = count;
    }
}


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
//for verification
uint16_t get_time_ms(void)
{
    uint16_t time;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        time = count;
    }

    return time;
}
uint16_t ADC_read(uint8_t channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);

    // Record timestamp immediately before conversion
    uint16_t timestamp = get_time_ms();

    // Start conversion
    ADCSRA |= (1 << ADSC);

    // Wait until finished
    while (ADCSRA & (1 << ADSC));

    // Store timestamp for the corresponding channel
    if (channel == ROTARY_A)
        time_A = timestamp;

    else if (channel == ROTARY_B)
        time_B = timestamp;

    else if (channel == SLIDER)
        time_slider = timestamp;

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
    button_init();
    timer0_init();
    sei();  // Enable global interrupts

    printf("MiniMix Volume Control Started\r\n");
    uint16_t previous_A = 0;
    uint16_t previous_B = 0;
    uint16_t previous_slider = 0;
    while (1)
{
    // Collect 25 samples without UART printing
    for (uint8_t i = 0; i < NUM_SAMPLES; i++)
    {
        update_volumes();

        timestamps_A[i] = time_A;
        timestamps_B[i] = time_B;
        timestamps_slider[i] = time_slider;

        _delay_ms(40);
    }

    // Print results AFTER sampling is complete
    printf("\r\n--- ADC Sampling Verification ---\r\n");

    for (uint8_t i = 1; i < NUM_SAMPLES; i++)
    {
        uint16_t delta_A =
            (uint16_t)(timestamps_A[i] - timestamps_A[i - 1]);

        uint16_t delta_B =
            (uint16_t)(timestamps_B[i] - timestamps_B[i - 1]);

        uint16_t delta_slider =
            (uint16_t)(timestamps_slider[i] - timestamps_slider[i - 1]);

        printf("A: %u ms | B: %u ms | Slider: %u ms\r\n",
               (unsigned int)delta_A,
               (unsigned int)delta_B,
               (unsigned int)delta_slider);
    }

    // Wait before collecting another batch
    _delay_ms(1000);
}

    return 0;
}
