---
layout: default
title: MiniMix
---
# MiniMix: A Mini DJ Board

**ESE 5190 Final Project — University of Pennsylvania, Fall 2026**

**Team 9: MiniMix**

| Team Member     | Email                         |
| --------------- | ----------------------------- |
| Aditri Schar    | aditri@engineering.upenn.edu  |
| Charlotte Lew   | clew27@engineering.upenn.edu  |
| Alekha Malhotra | alekham@engineering.upenn.edu |

---

## Video

<iframe width="315" height="560" src="https://www.youtube.com/embed/0vrucU2CdEU" title="MiniMix Final Demo" frameborder="0" allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" allowfullscreen></iframe>

[Watch on YouTube](https://youtube.com/shorts/0vrucU2CdEU)

## Final Project Images

|                                      |                                      |                                      |
| ------------------------------------ | ------------------------------------ | ------------------------------------ |
| ![final 1](final_photos/final_1.png) | ![final 2](final_photos/final_2.png) | ![final 3](final_photos/final_3.png) |

## Progress Photos

|                                                        |                                                         |                                                        |
| ------------------------------------------------------ | ------------------------------------------------------- | ------------------------------------------------------ |
| ![progress 1](progress_photos/progress_1.png)          | ![progress 2](progress_photos/progress_2.png)           | ![progress 3](progress_photos/progress_3.png)          |
| ![progress 4](progress_photos/progress_4.png)          | ![progress 5](progress_photos/progress_5.png)           | ![progress 6](progress_photos/progress_6.png)          |
| ![Concept sketch, top](image/README/1792976655284.png) | ![Concept sketch, side](image/README/1792976681390.png) | ![Final block diagram](image/README/1795645004957.png) |

## Results

MiniMix is a compact two-deck DJ board built on the ATmega328PB. Each deck is a DFPlayer Mini MP3 module loaded with 5 songs. Pushbuttons start and stop each deck, two rotary potentiometers set each deck's volume, and a sliding potentiometer crossfades between the decks. Tilting the board with the IMU skips between songs: the X axis controls Deck A and the Y axis controls Deck B. An LCD shows the playback status, current track, and volume of each deck.

The two DFPlayer outputs are each passed through a low-pass RC filter, then mixed by a TLV2462CP op-amp summing amplifier (1.8x gain) and driven through a speaker amplifier into a 4 Ω, 3 W speaker. The firmware is bare-metal C: the buttons use interrupts with Timer2 debouncing, the potentiometers are read with the ADC, the DFPlayers are controlled over software UART, the IMU over I2C, and the LCD over SPI.

<!-- TODO: add notes on the final enclosure and final demo -->

## Specifications Results

### SRS

**SRS 01 —** The system shall independently start and stop two preloaded audio tracks using pushbuttons, responding within 100 milliseconds. Both tracks shall support simultaneous playback. **Met.** Button readouts on the serial terminal confirmed start/stop on each deck.

**SRS 02 —** The system shall read two rotary potentiometers through the ADC at least 20 times per second to control the volume of each track independently. **Met.** 25 readings were logged over USART and every interval was ≤ 50 ms (about 25 Hz).

**SRS 03 —** The system shall read the linear potentiometer at least 20 times per second to adjust the relative volumes of the two tracks. **Met.** It is sampled in the same loop as SRS 02.

**SRS 04 —** The system shall read IMU data through I2C at least 10 times per second to switch songs on each DFPlayer module. **Met.**

**SRS 05 —** The system shall update its LCD at least 10 times per second to show playback status, song status, and volume levels. **Met.**

**SRS 06 —** The system shall implement a 30-millisecond debounce interval to prevent unintended repeated button inputs. **Met.** The debounce is done in software by checking that presses are at least 30 ms apart, with no repeated or missed triggers.

**Changes:** SRS 04 originally used the IMU to switch between normal, low-pass, and high-pass filtering. Each DFPlayer output already needed an RC filter for noise, and songs vary a lot in frequency content, so we changed the IMU to select songs instead. SRS 05 originally used an LED display. We switched to an LCD so we could show readable text about each track.

![SRS 02/03 ADC sampling intervals](image/README/1795649147771.png)

### HRS

**HRS 01 —** The ATmega328PB shall operate at 16 MHz on a 5 V regulated rail, with a 3.3 V LDO supplying the low-voltage rails. **Met.** Both rails were verified with a multimeter.

**HRS 02 —** A summing amplifier shall combine the analog audio outputs of both DFPlayer modules into a single audio path without clipping. **Met.** The oscilloscope shows both inputs and the mixed output. The gain was raised from unity to 1.8x because unity gain was too quiet.

**HRS 03 —** Active 2nd-order low-pass and high-pass filters with a 1 kHz cutoff and -12 dB/octave roll-off. **Dropped** when the IMU feature changed from filtering to song selection.

**HRS 04 —** The IMU shall communicate with the ATmega328PB over I2C at a minimum clock rate of 100 kHz. **Met.** The SCL clock measured 100.1 kHz on the oscilloscope.

**HRS 05 —** The sliding potentiometer shall be powered from the 3.3 V line and the rotary potentiometers from the 5 V rail, connected to ADC channels. **Met.** The references were verified with a multimeter.

**HRS 06 —** The filtered output shall drive a speaker through an amplifier with at least 1.0 W RMS output.  Loudness verified by ear.

**HRS 07 —** A custom enclosure shall house all system components.  We used a laser-cut enclosure instead of a 3D-printed one for speed.

| HRS 01: 5 V rail                           | HRS 01: 3.3 V rail                           |
| ------------------------------------------ | -------------------------------------------- |
| ![5V rail](image/README/1795649779803.jpg) | ![3.3V rail](image/README/1795649790892.jpg) |

| HRS 02: Summing amplifier                      | HRS 04: I2C clock                            |
| ---------------------------------------------- | -------------------------------------------- |
| ![Summing amp](image/README/1795649930053.png) | ![I2C clock](image/README/1795649693095.png) |

## Conclusion

<!-- TODO: each team member writes a short reflection -->

**Aditri:** _Reflection coming soon._

**Charlotte:** We are super proud with the project and we did a great job with time management. Even though there was not a lot of times were all 3 of us were free, we made it work by working in pairs and picking up where each other left off. Using github as source control also helped a lot with keeping track of progress. By the MVP deadline, we had finished all the functionality, and the last week was pretty chill. Processing the audio and putting it through the summing amplifier and unity gain circuit was definitely the hardest part, and if time permitted, I think we would improve the project with better speakers and assembly as well as other functionality like filters or effects.

**Alekha:** _Reflection coming soon._
