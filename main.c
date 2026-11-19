#define F_CPU 16000000UL

#include <xc.h>
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>
#include "uart.h"
#include <avr/interrupt.h>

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
// Check for button presses
ISR(PCINT2_vect)
{
    static uint8_t prev_A = 1;
    static uint8_t prev_B = 1;
    uint8_t now_A = (PIND & (1 << PIND2)) ? 1 : 0;
    uint8_t now_B = (PIND & (1 << PIND3)) ? 1 : 0;

    // Track A button changed, PD2
    if (now_A != prev_A) {
        if (now_A == 0 && (count - last_press_A >= DEBOUNCE_MS)) {
            trackA_play ^= 1;   // Toggle play
        }
        last_press_A = count;   // Reset debounce timer on any edge
        prev_A = now_A;
    }

    // Track B button changed, PD3
    if (now_B != prev_B) {
        if (now_B == 0 && (count - last_press_B >= DEBOUNCE_MS)) {
            trackB_play ^= 1;
        }
        last_press_B = count;
        prev_B = now_B;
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


// NEW: DFPlayer on USART1 TX (PB3)
void uart1_init(void)
{
    UBRR1H = 0;
    UBRR1L = 103;                           // 9600 baud
    UCSR1B = (1 << TXEN1);
    UCSR1C = (1 << UCSZ11) | (1 << UCSZ10); // 8N1
}

// NEW
void uart1_send(uint8_t b)
{
    while (!(UCSR1A & (1 << UDRE1)));
    UDR1 = b;
}

// NEW: send one DFPlayer command
void df_cmd(uint8_t cmd, uint16_t param)
{
    uint8_t hi = param >> 8;
    uint8_t lo = param & 0xFF;
    uint16_t sum = -(0xFF + 0x06 + cmd + 0x00 + hi + lo);

    uint8_t frame[10] = {0x7E, 0xFF, 0x06, cmd, 0x00, hi, lo,
                         sum >> 8, sum & 0xFF, 0xEF};

    for (uint8_t i = 0; i < 10; i++)
        uart1_send(frame[i]);
}


int main(void)
{
    uart_init();
    uart1_init();   // NEW
    ADC_init();
    button_init();
    timer0_init();
    sei();  // Enable global interrupts

    // NEW: DFPlayer startup
    _delay_ms(1000);            // let DFPlayer boot
    df_cmd(0x06, 0);            // volume 0
    _delay_ms(50);
    df_cmd(0x16, 0);            // stop anything playing
    _delay_ms(50);
    df_cmd(0x06, 5);            // volume 5
    _delay_ms(100);

    // NEW: DFPlayer state
    uint8_t started = 0;
    uint8_t last_play = 0;
    uint8_t last_volume = 255;  // NEW: forces first volume send

    printf("MiniMix Volume Control Started\r\n");

    while (1)
    {
        update_volumes();

        // NEW: PD3 button toggles trackB_play -> play / pause / resume
        uint8_t play = trackB_play;
        if (play != last_play) {
            if (play && !started) {
                df_cmd(0x12, 1);    // play /mp3/0001.mp3
                started = 1;
            } else if (play) {
                df_cmd(0x0D, 0);    // resume
            } else {
                df_cmd(0x0E, 0);    // pause
            }
            last_play = play;
        }

        // NEW: pot B (with crossfader) sets DFPlayer volume, sent only on change
        if (volume_B != last_volume) {
            df_cmd(0x06, volume_B);
            printf("[POT] sent volume %u\r\n", (unsigned int)volume_B);  // DEBUG
            last_volume = volume_B;
        }

        printf("Track A: %u | Track B: %u\r\n",
               (unsigned int)volume_A,
               (unsigned int)volume_B);

        printf("Play A: %u (Vol: %u) | Play B: %u (Vol: %u)\r\n",
               (unsigned int)trackA_play,
               (unsigned int)volume_A,
               (unsigned int)trackB_play,
               (unsigned int)volume_B);

        _delay_ms(30);
    }

    return 0;
}