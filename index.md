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

### MVP Demo

LCD showing playback status, current track, and volume for each deck (SRS 05).

<iframe width="560" height="315" src="https://drive.google.com/file/d/1TA46Jdq0jjPkY8patkDRquIZ4qZ-6E6I/preview" title="MiniMix MVP Demo: LCD output" frameborder="0" allow="autoplay" allowfullscreen></iframe>

[Watch on Google Drive](https://drive.google.com/file/d/1TA46Jdq0jjPkY8patkDRquIZ4qZ-6E6I/view?usp=sharing)

### Sprint Review 1

Serial monitor output: each rotary potentiometer changes its deck's volume, the sliding potentiometer changes both, and the pushbuttons toggle play state between pause (0) and play (1).

<iframe width="560" height="315" src="https://drive.google.com/file/d/1R-LRVd2xwCVS156AuxXUSCnNqPwCXxBm/preview" title="Sprint 1: Serial monitor controls" frameborder="0" allow="autoplay" allowfullscreen></iframe>

[Watch on Google Drive](https://drive.google.com/file/d/1R-LRVd2xwCVS156AuxXUSCnNqPwCXxBm/view?usp=sharing)

### Sprint Review 2

The audio chain working.

<iframe width="560" height="315" src="https://drive.google.com/file/d/1p3w2G4brcnSmfvNz1_kMi0C0zU6KmUAq/preview" title="Sprint 2: Audio chain" frameborder="0" allow="autoplay" allowfullscreen></iframe>

[Watch on Google Drive](https://drive.google.com/file/d/1p3w2G4brcnSmfvNz1_kMi0C0zU6KmUAq/view?usp=sharing)

MPLAB verification.

<iframe width="560" height="315" src="https://drive.google.com/file/d/1KKppshyyz4hW-EUymDB7rnj3VKCJOLxQ/preview" title="Sprint 2: MPLAB verification" frameborder="0" allow="autoplay" allowfullscreen></iframe>

[Watch on Google Drive](https://drive.google.com/file/d/1KKppshyyz4hW-EUymDB7rnj3VKCJOLxQ/view?usp=sharing)

## Final Project Images

<div class="gallery">
  <img src="final_photos/final_1.png" alt="final 1">
  <img src="final_photos/final_2.png" alt="final 2">
  <img src="final_photos/final_3.png" alt="final 3">
</div>

## Progress Photos

<div class="gallery">
  <img src="progress_photos/progress_1.png" alt="progress 1">
  <img src="progress_photos/progress_2.png" alt="progress 2">
  <img src="progress_photos/progress_3.png" alt="progress 3">
  <img src="progress_photos/progress_4.png" alt="progress 4">
  <img src="progress_photos/progress_5.png" alt="progress 5">
  <img src="progress_photos/progress_6.png" alt="progress 6">
  <img class="fit" src="image/README/1792976655284.png" alt="Concept sketch, top">
  <img class="fit" src="image/README/summing_amp.jpeg" alt="Summing amplifier circuit">
  <img class="fit" src="image/README/1795645004957.png" alt="Final block diagram">
</div>

## Results

MiniMix is a compact two-deck DJ board built on the ATmega328PB. Each deck is a DFPlayer Mini MP3 module loaded with 5 songs. Pushbuttons start and stop each deck, two rotary potentiometers set each deck's volume, and a sliding potentiometer crossfades between the decks. Tilting the board with the IMU skips between songs: the X axis controls Deck A and the Y axis controls Deck B. An LCD shows the playback status, current track, and volume of each deck.

The two DFPlayer outputs are each passed through a low-pass RC filter, then mixed by a TLV2462CP op-amp summing amplifier (1.8x gain) and driven through a speaker amplifier into a 4 Ω, 3 W speaker. The firmware is bare-metal C: the buttons use interrupts with Timer2 debouncing, the potentiometers are read with the ADC, the DFPlayers are controlled over software UART, the IMU over I2C, and the LCD over SPI.

<!-- TODO: add notes on the final enclosure and final demo -->

## Specifications Results

### SRS

| ID     | Requirement                                                                                                                                                                      | Status        | Notes                                                                                                                |
| ------ | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------- | -------------------------------------------------------------------------------------------------------------------- |
| SRS 01 | The system shall independently start and stop two preloaded audio tracks using pushbuttons, responding within 100 milliseconds. Both tracks shall support simultaneous playback. | **Met** | Button readouts on the serial terminal confirmed start/stop on each deck.                                            |
| SRS 02 | The system shall read two rotary potentiometers through the ADC at least 20 times per second to control the volume of each track independently.                                  | **Met** | 25 readings were logged over USART and every interval was ≤ 50 ms (about 25 Hz).                                    |
| SRS 03 | The system shall read the linear potentiometer at least 20 times per second to adjust the relative volumes of the two tracks.                                                    | **Met** | Sampled in the same loop as SRS 02.                                                                                  |
| SRS 04 | The system shall read IMU data through I2C at least 10 times per second to switch songs on each DFPlayer module.                                                                 | **Met** | Time between IMU reads was logged over USART and was 50–51 ms every time (about 20 Hz).                              |
| SRS 05 | The system shall update its LCD at least 10 times per second to show playback status, song status, and volume levels.                                                            | **Met** |                                                                                                                      |
| SRS 06 | The system shall implement a 30-millisecond debounce interval to prevent unintended repeated button inputs.                                                                      | **Met** | Debounce is done in software by checking that presses are at least 30 ms apart, with no repeated or missed triggers. |

**Changes:** SRS 04 originally used the IMU to switch between normal, low-pass, and high-pass filtering. Each DFPlayer output already needed an RC filter for noise, and songs vary a lot in frequency content, so we changed the IMU to select songs instead. SRS 05 originally used an LED display. We switched to an LCD so we could show readable text about each track.

<div class="gallery two">
  <figure><img src="image/README/1795649147771.png" alt="SRS 02/03 ADC sampling intervals"><figcaption>SRS 02/03: ADC sampling intervals</figcaption></figure>
  <figure><img src="image/README/SRS-04_imu_rate.png" alt="SRS 04 IMU read intervals"><figcaption>SRS 04: IMU read intervals</figcaption></figure>
</div>

### HRS

| ID     | Requirement                                                                                                                                | Status                          | Notes                                                                                                                         |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------- | ----------------------------------------------------------------------------------------------------------------------------- |
| HRS 01 | The ATmega328PB shall operate at 16 MHz on a 5 V regulated rail, with a 3.3 V LDO supplying the low-voltage rails.                         | **Met**                   | Both rails were verified with a multimeter.                                                                                   |
| HRS 02 | A summing amplifier shall combine the analog audio outputs of both DFPlayer modules into a single audio path without clipping.             | **Met**                   | The oscilloscope shows both inputs and the mixed output. Gain was raised from unity to 1.8x because unity gain was too quiet. |
| HRS 03 | Active 2nd-order low-pass and high-pass filters with a 1 kHz cutoff and -12 dB/octave roll-off.                                            | **Changed but still met** | IMU feature changed from filtering to song selection.                                                                         |
| HRS 04 | The IMU shall communicate with the ATmega328PB over I2C at a minimum clock rate of 100 kHz.                                                | **Met**                   | The SCL clock measured 100.1 kHz on the oscilloscope.                                                                         |
| HRS 05 | The sliding potentiometer shall be powered from the 3.3 V line and the rotary potentiometers from the 5 V rail, connected to ADC channels. | **Met**                   | The references were verified with a multimeter.                                                                               |
| HRS 06 | The filtered output shall drive a speaker through an amplifier with at least 1.0 W RMS output.                                             | **Met**                   | Loudness verified by ear.                                                                                                     |
| HRS 07 | A custom enclosure shall house all system components.                                                                                      | **Met**                   | We used a laser-cut enclosure instead of a 3D-printed one for speed.                                                          |

<div class="gallery two">
  <figure><img src="image/README/1795649779803.jpg" alt="5V rail"><figcaption>HRS 01: 5 V rail</figcaption></figure>
  <figure><img src="image/README/1795649790892.jpg" alt="3.3V rail"><figcaption>HRS 01: 3.3 V rail</figcaption></figure>
  <figure><img src="image/README/1795649930053.png" alt="Summing amp scope capture"><figcaption>HRS 02: Summing amplifier</figcaption></figure>
  <figure><img src="image/README/1795649693095.png" alt="I2C clock"><figcaption>HRS 04: I2C clock</figcaption></figure>
</div>

## Conclusion

<!-- TODO: each team member writes a short reflection -->

**Aditri:** I'm really happy with how MiniMix came together and how much I learned throughout the process. The way we structured the project and set goals for each sprint made the workload manageable and kept us on track. One of the biggest challenges was integrating the IMU, since it was a very finicky sensor and took some troubleshooting to get working reliably. We also made changes to some of our original features along the way, which taught me the importance of being flexible during the design process and understanding the components we were working with. If we had more time, I would have liked to add more DJ effects, such as scratching and beat looping, and build a more complete prototype. Overall, I think this project was a great way to wrap up the class and put everything we learned into practice.

**Charlotte:** We are super proud with the project and we did a great job with time management. Even though there was not a lot of times were all 3 of us were free, we made it work by working in pairs and picking up where each other left off. Using github as source control also helped a lot with keeping track of progress. By the MVP deadline, we had finished all the functionality, and the last week was pretty chill. Processing the audio and putting it through the summing amplifier and unity gain circuit was definitely the hardest part, and if time permitted, I think we would improve the project with better speakers and assembly as well as other functionality like filters or effects.

**Alekha:**  This project was a really exciting opportunity to put together what we’ve been learning all semester and I’m really proud of how our team worked to create MiniMix and our final project. It was really exciting to work with new components and sound modulation as that was an aspect we didn’t touch upon too much in our labs, and I really enjoyed the planning portion of the project. I would say the most difficult aspect was integrating all the components onto a singular ATmega328PB and figuring out the noise and amplification for the songs, as we ended up using some passive RC filters we hadn’t originally planned for, and an audio amplifier which none of us had used before. We were able to collaborate really well as a team and accommodate schedules while also making sure everyone got to contribute equally. Overall this was an extremely exciting project and a great way to end the class!
