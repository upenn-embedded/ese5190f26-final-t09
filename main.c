#define F_CPU 16000000UL

#include <xc.h>
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>
#include "uart.h"
#include <avr/interrupt.h>
#include "i2c.h"
#include "imu.h"
#include "display.h"

#define ROTARY_A 1
#define ROTARY_B 0
#define SLIDER   2
#define DEBOUNCE_MS         30           // Debounce time in ms

// Slider powered at 3.3V, ADC reference at 5V
#define SLIDER_MAX 675

// DFPlayer software-serial TX pins (PB3 is used by the LCD now)
#define DFA_BIT   PORTD7
#define DFB_BIT   PORTD4

// tracks on each sd card
#define NUM_TRACKS_A  5
#define NUM_TRACKS_B  5

// tilt thresholds (raw accel, 1g ~ 16384)
#define TILT_ON            7000
#define TILT_OFF           3000
#define TILT_HOLD_SAMPLES  3

// flip these if directions are backwards
#define TILT_X_SIGN   1
#define TILT_Y_SIGN   1
#define TILT_SWAP_XY  0

uint8_t volume_A = 0;
uint8_t volume_B = 0;

// Track play state
volatile uint8_t trackA_play = 0;
volatile uint8_t trackB_play = 0;
volatile uint16_t count = 0;    // ms
volatile uint16_t last_press_A = 0;
volatile uint16_t last_press_B = 0;

void button_init(void){

    // Configure PD3 (Track A) and PD2 (Track B) as inputs
    DDRD &= ~((1 << DDD2) | (1 << DDD3));
    PORTD |= (1 << PORTD2) | (1 << PORTD3);

    // Enable pin change interrupts
    PCMSK2 |= (1 << PCINT18) | (1 << PCINT19);
    PCICR  |= (1 << PCIE2);
}

// timer0 is used by the LCD backlight, so the ms tick is on timer2
void timer2_init(void){
    // Set Timer2 to CTC Mode for 1ms ticks
    TCCR2A = (1 << WGM21);
    TCCR2B = 0;

    // Reset counter
    TCNT2 = 0;

    // 1ms tick: (16MHz / 64) / 250 = 1000Hz
    OCR2A = 249;

    // Enable Timer2 Compare Match A interrupt
    TIMSK2 |= (1 << OCIE2A);

    // Start Timer2 divided by 64
    TCCR2B |= (1 << CS22);
}

// Timer2 Compare Match A interrupt
ISR(TIMER2_COMPA_vect)
{
    count += 1;  // Increment ms counter
}

// Check for button presses
ISR(PCINT2_vect)
{
    static uint8_t prev_A = 1;
    static uint8_t prev_B = 1;
    uint8_t now_A = (PIND & (1 << PIND3)) ? 1 : 0;
    uint8_t now_B = (PIND & (1 << PIND2)) ? 1 : 0;

    // Track A button changed, PD3
    if (now_A != prev_A) {
        if (now_A == 0 && (count - last_press_A >= DEBOUNCE_MS)) {
            trackA_play ^= 1;   // Toggle play
        }
        last_press_A = count;   // Reset debounce timer on any edge
        prev_A = now_A;
    }

    // Track B button changed, PD2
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

    if (slider > SLIDER_MAX) slider = SLIDER_MAX;

    // slider left = all A, right = all B
    uint32_t fadeA = SLIDER_MAX - slider;
    uint32_t fadeB = slider;

    volume_A = (uint32_t)rotaryA * 30 * fadeA / (1023UL * SLIDER_MAX);
    volume_B = (uint32_t)rotaryB * 30 * fadeB / (1023UL * SLIDER_MAX);

    printf("Slider ADC: %u\r\n", (unsigned int)slider);
}


// ---------------- DFPlayer A + B: software serial TX ----------------
void soft_tx_init(void)
{
    DDRD  |= (1 << DFA_BIT) | (1 << DFB_BIT);   // output
    PORTD |= (1 << DFA_BIT) | (1 << DFB_BIT);   // UART idles high
}

// 9600 baud 8N1, bit time = 104 us
static void soft_tx_byte(uint8_t pin, uint8_t b)
{
    uint8_t sreg = SREG;
    cli();                         // keep bit timing clean (~1 ms per byte)

    PORTD &= ~(1 << pin);          // start bit
    _delay_us(104);

    for (uint8_t i = 0; i < 8; i++) {   // data bits, LSB first
        if (b & 0x01) PORTD |=  (1 << pin);
        else          PORTD &= ~(1 << pin);
        _delay_us(104);
        b >>= 1;
    }

    PORTD |= (1 << pin);           // stop bit
    _delay_us(104);

    SREG = sreg;                   // re-enable interrupts between bytes
}

void soft_tx_send_A(uint8_t b) { soft_tx_byte(DFA_BIT, b); }
void soft_tx_send_B(uint8_t b) { soft_tx_byte(DFB_BIT, b); }

// ---------------- DFPlayer protocol (shared) ----------------
typedef void (*tx_fn)(uint8_t);

// Send one DFPlayer command over the given transmitter
void df_cmd(tx_fn send, uint8_t cmd, uint16_t param)
{
    uint8_t hi = param >> 8;
    uint8_t lo = param & 0xFF;
    uint16_t sum = -(0xFF + 0x06 + cmd + 0x00 + hi + lo);

    uint8_t frame[10] = {0x7E, 0xFF, 0x06, cmd, 0x00, hi, lo,
                         sum >> 8, sum & 0xFF, 0xEF};

    for (uint8_t i = 0; i < 10; i++)
        send(frame[i]);
}

// Per-player state
typedef struct {
    tx_fn    send;
    uint8_t  started;
    uint8_t  last_play;
    uint8_t  last_volume;
    char     name;
    uint16_t track;
    uint16_t num_tracks;
    volatile uint8_t *play_flag;
} dfplayer_t;

void df_startup(dfplayer_t *p)
{
    df_cmd(p->send, 0x06, 0);   // volume 0
    _delay_ms(50);
    df_cmd(p->send, 0x16, 0);   // stop anything playing
    _delay_ms(50);
    df_cmd(p->send, 0x06, 5);   // volume 5
    _delay_ms(100);
}

// play current track and set play flag so button stays in sync
void df_play_current(dfplayer_t *p)
{
    df_cmd(p->send, 0x12, p->track);
    p->started   = 1;
    p->last_play = 1;
    *p->play_flag = 1;
    printf("[TILT %c] playing track %u\r\n", p->name, (unsigned int)p->track);
}

void df_next(dfplayer_t *p)
{
    p->track = (p->track >= p->num_tracks) ? 1 : p->track + 1;
    df_play_current(p);
}

void df_prev(dfplayer_t *p)
{
    p->track = (p->track <= 1) ? p->num_tracks : p->track - 1;
    df_play_current(p);
}

// Button state -> play / pause / resume, volume sent only on change
void df_update(dfplayer_t *p, uint8_t play, uint8_t volume)
{
    if (play != p->last_play) {
        if (play && !p->started) {
            df_cmd(p->send, 0x12, p->track);   // play /mp3/000N.mp3
            p->started = 1;
        } else if (play) {
            df_cmd(p->send, 0x0D, 0);   // resume
        } else {
            df_cmd(p->send, 0x0E, 0);   // pause
        }
        p->last_play = play;
    }

    if (volume != p->last_volume) {
        df_cmd(p->send, 0x06, volume);
        printf("[POT %c] sent volume %u\r\n", p->name, (unsigned int)volume);  // DEBUG
        p->last_volume = volume;
    }
}

typedef enum { TILT_NONE, TILT_RIGHT, TILT_LEFT, TILT_UP, TILT_DOWN } tilt_t;

static int32_t iabs32(int32_t v) { return v < 0 ? -v : v; }

// fires once per tilt, has to go back to flat before next one
tilt_t detect_tilt(int32_t raw_x, int32_t raw_y)
{
    static uint8_t armed = 1;
    static tilt_t  candidate = TILT_NONE;
    static uint8_t hold = 0;

#if TILT_SWAP_XY
    int32_t x = TILT_X_SIGN * raw_y;
    int32_t y = TILT_Y_SIGN * raw_x;
#else
    int32_t x = TILT_X_SIGN * raw_x;
    int32_t y = TILT_Y_SIGN * raw_y;
#endif

    // wait until back near flat
    if (!armed) {
        if (iabs32(x) < TILT_OFF && iabs32(y) < TILT_OFF) armed = 1;
        hold = 0;
        return TILT_NONE;
    }

    // pick whichever axis is tilted more
    tilt_t t = TILT_NONE;
    if (iabs32(x) >= iabs32(y)) {
        if      (x >  TILT_ON) t = TILT_RIGHT;
        else if (x < -TILT_ON) t = TILT_LEFT;
    } else {
        if      (y >  TILT_ON) t = TILT_UP;
        else if (y < -TILT_ON) t = TILT_DOWN;
    }

    if (t == TILT_NONE) { hold = 0; candidate = TILT_NONE; return TILT_NONE; }

    // needs a few reads in a row so bumps dont count
    if (t == candidate) hold++;
    else { candidate = t; hold = 1; }

    if (hold >= TILT_HOLD_SAMPLES) {
        armed = 0;
        hold = 0;
        candidate = TILT_NONE;
        return t;
    }
    return TILT_NONE;
}


int main(void)
{
    uart_init();
    soft_tx_init();   // DFPlayer A + B
    ADC_init();
    button_init();
    timer2_init();
    sei();  // Enable global interrupts
    i2c_init(F_CPU, 100000UL);  // Initialize I2C at 100kHz

    int imu_status = IMU_init(0x6B); // Initialize IMU
    if (imu_status == 0){
        printf("IMU initialized\r\n");
    }
    else {
        printf("IMU initialization failed:  %d\r\n", imu_status);
    }


    dfplayer_t dfA = { .send = soft_tx_send_A,.started = 0, .last_play = 0,
                       .last_volume = 255, .name = 'A',
                       .track = 1, .num_tracks = NUM_TRACKS_A,
                       .play_flag = &trackA_play };            // PD3 + pot A
    dfplayer_t dfB = { .send = soft_tx_send_B,.started = 0, .last_play = 0,
                       .last_volume = 255, .name = 'B',
                       .track = 1, .num_tracks = NUM_TRACKS_B,
                       .play_flag = &trackB_play };            // PD2 + pot B

    _delay_ms(1000);    // let both DFPlayers boot
    df_startup(&dfA);
    df_startup(&dfB);

    display_init();

    printf("MiniMix Volume Control Started\r\n");
    IMU_Data_t imu_data;
    while (1)
    {
        update_volumes();

        df_update(&dfA, trackA_play, volume_A);
        df_update(&dfB, trackB_play, volume_B);

        display_deck(0, trackA_play, volume_A, dfA.track, dfA.num_tracks);
        display_deck(1, trackB_play, volume_B, dfB.track, dfB.num_tracks);

        printf("Play A: %u (Vol: %u) | Play B: %u (Vol: %u)\r\n",
               (unsigned int)trackA_play,
               (unsigned int)volume_A,
               (unsigned int)trackB_play,
               (unsigned int)volume_B);
        if (imu_status == 0)
        {
            int read_status = IMU_getAll(&imu_data);

            if (read_status == 0)
            {
                printf("IMU X: %d | Y: %d | Z: %d\r\n",
                       (int)imu_data.acc_x,
                       (int)imu_data.acc_y,
                       (int)imu_data.acc_z);

                // right/left = A, up/down = B
                switch (detect_tilt((int32_t)imu_data.acc_x,
                                    (int32_t)imu_data.acc_y)) {
                    case TILT_RIGHT: df_next(&dfA); break;
                    case TILT_LEFT:  df_prev(&dfA); break;
                    case TILT_UP:    df_next(&dfB); break;
                    case TILT_DOWN:  df_prev(&dfB); break;
                    default: break;
                }
            }
            else
            {
                printf("IMU read failed: %d\r\n", read_status);
            }
        }
        else
        {
            printf("IMU not initialized: %d\r\n", imu_status);
        }
        _delay_ms(30);
    }

    return 0;
}