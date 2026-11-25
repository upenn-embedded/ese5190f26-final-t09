#ifndef MIXER_DISPLAY_H
#define MIXER_DISPLAY_H

#include <stdint.h>

// deck 0 = A (left), deck 1 = B (right)
void display_init(void);
void display_deck(uint8_t deck, uint8_t play, uint8_t volume,
                  uint16_t track, uint16_t num_tracks);

#endif
