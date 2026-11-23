#include "display.h"
#include <stdio.h>
#include <string.h>
#include "ST7735.h"
#include "LCD_GFX.h"

#define C_BLACK   rgb565(0, 0, 0)
#define C_WHITE   rgb565(255, 255, 255)
#define C_PURPLE  rgb565(170, 70, 255)
#define C_YELLOW  rgb565(255, 220, 0)
#define C_GRAY    rgb565(60, 60, 60)

#define HALF_W     80          // each deck gets half the screen
#define VOL_MAX    20

// layout (y values)
#define TITLE_Y    4
#define ICON_Y     18
#define ICON_W     22
#define ICON_H     26
#define SONG_Y     52
#define VOL_TEXT_Y 70
#define BAR_Y      84
#define BAR_H      18
#define BAR_X      8           // offset from left edge of the half
#define BAR_W      64

// what's on screen right now, -1 = force redraw
typedef struct {
    int8_t  play;
    int8_t  vol;
    int16_t track;
} shown_t;

static shown_t shown[2];

static uint16_t deck_color(uint8_t deck) {
    return deck == 0 ? C_PURPLE : C_YELLOW;
}

// center text inside one half
static void draw_centered(uint8_t x0, uint8_t y, char *s, uint16_t fg) {
    uint8_t w = 6 * strlen(s) - 1;
    LCD_drawString(x0 + (HALF_W - w) / 2, y, s, fg, C_BLACK);
}

static void clear_row(uint8_t x0, uint8_t y) {
    LCD_drawBlock(x0 + 1, y, x0 + HALF_W - 2, y + 7, C_BLACK);
}

// play = triangle, paused = two bars
static void draw_icon(uint8_t x0, uint8_t play, uint16_t col) {
    uint8_t ix = x0 + (HALF_W - ICON_W) / 2;
    uint8_t mid = ICON_Y + ICON_H / 2;

    LCD_drawBlock(ix, ICON_Y, ix + ICON_W - 1, ICON_Y + ICON_H - 1, C_BLACK);

    if (!play) {
        for (uint8_t i = 0; i < ICON_W; i++) {
            uint8_t h = (uint16_t)(ICON_H / 2) * (ICON_W - i) / ICON_W;
            LCD_drawBlock(ix + i, mid - h, ix + i, mid + h, col);
        }
    } else {
        LCD_drawBlock(ix + 2,  ICON_Y, ix + 8,  ICON_Y + ICON_H - 1, col);
        LCD_drawBlock(ix + 13, ICON_Y, ix + 19, ICON_Y + ICON_H - 1, col);
    }
}

static void draw_song(uint8_t x0, uint16_t track, uint16_t num_tracks) {
    char buf[16];
    sprintf(buf, "SONG %u/%u", track, num_tracks);
    clear_row(x0, SONG_Y);
    draw_centered(x0, SONG_Y, buf, C_WHITE);
}

// colored part = volume, gray part = rest of the bar
static void draw_volume(uint8_t x0, uint8_t vol, uint16_t col) {
    char buf[10];
    if (vol > VOL_MAX) vol = VOL_MAX;

    sprintf(buf, "VOL %u", vol);
    clear_row(x0, VOL_TEXT_Y);
    draw_centered(x0, VOL_TEXT_Y, buf, C_WHITE);

    uint8_t bx = x0 + BAR_X;
    uint8_t fill = (uint16_t)vol * BAR_W / VOL_MAX;
    if (fill > 0)
        LCD_drawBlock(bx, BAR_Y, bx + fill - 1, BAR_Y + BAR_H - 1, col);
    if (fill < BAR_W)
        LCD_drawBlock(bx + fill, BAR_Y, bx + BAR_W - 1, BAR_Y + BAR_H - 1, C_GRAY);
}

void display_init(void) {
    lcd_init();
    LCD_setScreen(C_BLACK);

    LCD_drawBlock(79, 0, 80, LCD_HEIGHT - 1, C_GRAY);    // divider
    draw_centered(0,      TITLE_Y, "DECK A", C_PURPLE);
    draw_centered(HALF_W, TITLE_Y, "DECK B", C_YELLOW);

    for (uint8_t d = 0; d < 2; d++) {
        shown[d].play  = -1;
        shown[d].vol   = -1;
        shown[d].track = -1;
    }
}

// only redraws the parts that changed
void display_deck(uint8_t deck, uint8_t play, uint8_t volume,
                  uint16_t track, uint16_t num_tracks) {
    uint8_t x0 = deck * HALF_W;
    uint16_t col = deck_color(deck);
    shown_t *s = &shown[deck];

    if (s->play != (int8_t)play) {
        draw_icon(x0, play, col);
        s->play = play;
    }
    if (s->track != (int16_t)track) {
        draw_song(x0, track, num_tracks);
        s->track = track;
    }
    if (s->vol != (int8_t)volume) {
        draw_volume(x0, volume, col);
        s->vol = volume;
    }
}