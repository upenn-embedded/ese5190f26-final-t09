# Final Project

**Team Number: 9**

**Team Name: MiniMix**

| Team Member Name | Email Address                                                                    |
| ---------------- | -------------------------------------------------------------------------------- |
| Aditri Schar     | [**aditri@engineering.upenn.edu**]                                         |
| Charlotte Lew    | [**clew27@engineering.upenn.edu**]                                         |
| Alekha Malhotra  | [**[alekham@engineering.upenn.edu](mailto:alekham@engineering.upenn.edu)**] |

**GitHub Repository URL: **[github.com/upenn-embedded/ese5190f26-final-t09](https://github.com/upenn-embedded/ese5190f26-final-t09.git)****

**GitHub Pages Website URL:** [musical-train-9eyjyzg.pages.github.io](https://musical-train-9eyjyzg.pages.github.io/)

## Final Project Proposal

### 1. Abstract

Our project aims to create a mini DJ board providing the ability to mix songs, transition and add audio effects on a smaller scale. At one time, the user is able to mix 2 preloaded songs, start and stop each with a button, and will use a potentiometer to control the volume of each, providing the feeling of a real DJ board knob. A slider will be integrated to allow for transitions between songs, and an IMU will provide DJs the ability to filter the song for only low/high freq. To keep track of their mix, an LED display board will reflect changes to through, transitions and sound effects visually.

**Requirements**:

* Interrupt - button
  Pushbutton inputs for immediate track start/stop (triggers)
* Timer - duty cycle for led brightness
  Debounce timing and LED display rates
* Signal conditioning: Op-amp summing amplifier and active RC High-pass/ Low-pass filter stages
* IMU - I2C
  Motion detection for audio filter path selection
* ADC - potentiometer
  Rotary and sliding potentiometer for volume control and crossfading

### 2. Motivation

Commercial DJ equipment is often bulky, expensive, and a steep learning curve for beginners looking for a simple portable device. While software-only DJ applications exist on laptops and mobile devices, they lack the satisfying feedback of physical knobs, sliders, and buttons.

This project addresses the limitations by creating an affordable, compact hardware DJ console. By pairing physical controls (knobs, crossfader buttons) with interactive motion gestures (via IMU) and immediate visual feedback on an LED. It  provides a fully interactive audio mixing experience in a self contained, low-cost hardware package.

### 3. System Block Diagram

![1792981474547](image/README/1792981474547.png)

### 4. Design Sketches

Top Down:

![1792976655284](image/README/1792976655284.png)

Side View:

![1792976681390](image/README/1792976681390.png)

### 5. Software Requirements Specification (SRS)

**5.1 Definitions, Abbreviations**

Here, you will define any special terms, acronyms, or abbreviations you plan to use for hardware

* ADC: Analog-to-Digital Converter
* DAC: Digital-to-Analog Converter
* IMU: Inertial Measurement Unit
* I2C: Inter-Integrated Circuit
* PWM: Pulse-Width Modulation
* UART: Universal Asynchronous Receiver/Transmitter
* Crossfading: Gradually transitioning between two audio tracks by decreasing the volume of one track while increasing the volume of the other.

**5.2 Functionality**

| ID     | Description                                                                                                                                                                                      |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| SRS-01 | Audio Playback: The system shall independently start and stop two preloaded audio tracks using pushbuttons, responding within 100 milliseconds. Both tracks shall support simultaneous playback. |
| SRS-02 | Volume Control: The system shall read two rotary potentiometers through the ADC at least 20 times per second to control the volume of each track independently.                                  |
| SRS-03 | Crossfading: The system shall read the linear potentiometer at least 20 times per second to adjust the relative volumes of the two tracks, enabling smooth transitions between songs.            |
| SRS-04 | Motion-Controlled Filtering: The system shall read IMU data through I2C at least 10 times per second to switch between normal, low-pass, and high-pass audio filtering modes.                    |
| SRS-05 | LED Feedback: The system shall update its LED display at least 10 times per second to indicate playback status, volume levels, and filtering modes.                                              |
| SRS-06 | Button Debouncing: The system shall implement a 30-millisecond debounce interval to prevent unintended repeated button inputs.                                                                   |

### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

Here, you will define any special terms, acronyms, or abbreviations you plan to use for hardware

**ABS filament - Acrylonitrile Butadiene Styrene filament**

**6.2 Functionality**

| ID     | Description                                                                                                                                                                       |
| ------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | ATMega328PB microcontroller shall operate at 16MHz powered on a 5V regulated power rail with a 3.3V LDO converter supplying low-voltage rails                                     |
| HRS-02 | Summing amplifier at unity gain shall combine analog audio outputs from two DFRobot DFR0299 MP3 modules into a single audio path without clipping                                 |
| HRS-03 | Active 2nd order low pass and high pass filter stages with cutoff frequency 1kHz and attenuation roll-off rate -12dB/octave                                                       |
| HRS-04 | IMU shall communicate with ATMega328PB via I2C at a minimum clock rate of 100KHz                                                                                                  |
| HRS-05 | Sliding potentiometer powered across 3.3V reference line and rotary potentiometer on 5V rail shall connect microcontroller to ADC channel to control crossfading and channel gain |
| HRS-06 | Final filtered output shall drive a speaker through and amplifier circuit delivering minimum power output of 1.0W RMS                                                             |
| HRS-07 | Custom 3D printed ABS plastic enclosure of minimum 2mm wall thickness shall house all system components                                                                           |

### 7. Bill of Materials (BOM)

[BOM](https://docs.google.com/spreadsheets/d/1csI7VY_IUhSl9WlaCtv5fx0PjhKj0Sj1aeoUUDmzsQE/edit?usp=sharing)

### 8. Final Demo Goals

For our final demonstration, we will place both wireless controllers next to a laptop running our DJ application.

We will demonstrate the following sequence:

1. Power on device and select songs
2. Press Button 1 to start Track A from the DFPlayer MP3 module using the play button on Deck A.
3. Press button 2 to start Track B independently using Deck B.
4. Rotate the potentiometers to adjust the relative volumes of the two tracks
5. Slide Linear Potentiometer left and right to demonstrate smooth transitions, a simple mix.
6. IMU filtering demonstration to show how movement can change the frequency filtering for each song
7. Trigger sound effects from each deck.
8. Show the LED displays updating during playback (track changes, current volume levels, triggers, filtering modes).
9. Push button to halt tracks, and bring back system to standby state

The demonstration will highlight the system's ability to handle simultaneous input from two independent wireless controllers.

### 9. Sprint Planning

| Milestone  | Functionality Achieved                                                                                                                                                    | Distribution of Work                                                                                                                                                                                                                          |
| ---------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Sprint #1  | ATMega328PB on breadboard, GPIO interrupt configurations for buttons, ADC reading of rotary and sliding potentiometer, UART communication test with both DFPlayer modules | -Implement GPIO interrupts and core state machines: Aditri<br />-Configures Dual hardware lines for track playback control on MP3 modules: Alekha<br />-Programs ADC channel for potentiometers, measures design sketch footprints: Charlotte |
| Sprint #2  | IMU integration via I2C; summing amplifier prototyping, high-pass/ low-pass filter circuit assembly on breadboard, CAD modeling                                           | -Integrates I2C communication for IMU to process gesture tilt angles: Charlotte<br />-Hardware build op amp summing amplifier, filter circuits: Aditri <br />- Design 3D CAD model for dj deck and component cutouts: Alekha                 |
| MVP Demo   | Functional prototyping playing tracks via DFPlayers, mixing gain via potentiometers and crossfaders sliders, display status on LED Matrix, and test in a 3D printed base  | - Merges control inputs and summing amplifier: Aditri<br />- Incorporate LED Matrix to reflect inputs: Alekha<br />- Hardware Prototype: Charlotte                                                                                            |
| Final Demo | Fully assembled mini DJ board in a 3D printed housing with custom knobs, verified motion controls, analog filters, visual feedback and full SRS/HRS compliance            | - Verify analog filters and and inputs: Alekha<br />- Completed 3D Printed/Laser Cut enclosure with hardware: Aditri<br />- Verify output LED and Speaker: Charlotte                                                                          |

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress

Progress created:

This week our progress involved completing SRS-02, 03, and 06 and HRS-05 (detailed in current state of the project). These include introducing push buttons to start and stop songs, rotary potentiometers to control the volume and a sliding potentiometer as a crossfader. These components have been integrated onto the breadboard with the ATmega328PB, and using the ADC and GPIO pins are altering the status of volume and play/pause variables in our code, that will be integrated with the DFplayer module once it arrives. This shows that our analog inputs are working well our only concern is integrating it with the player module once it arrives.

HW Requirement Verified: (HRS-05)

Verification using the Multimeter that the ADC is read on a 3.3V line and the rotary potentiometer is read on the 5V line:

5V reading (rotary potentiometer)): ![1794612122983](image/README/1794612122983.png)

Slide Potentiometer (3.3V):

![1794612148037](image/README/1794612148037.png)

Video showing Serial Montior output depicting volume changing with individual rotary potentiometer changes, sliding potentiometer causing both to change, and push buttons changing play state from pause (0) to play (1): [https://drive.google.com/file/d/1R-LRVd2xwCVS156AuxXUSCnNqPwCXxBm/view?usp=sharing](https://drive.google.com/file/d/1R-LRVd2xwCVS156AuxXUSCnNqPwCXxBm/view?usp=sharing)

Verification of ADC sampling rate: Based on SRS all ADC sampling should be over 20Hz. They are approximately 25Hz based on the delays written to the monitor between sampling of each pin:

![1794613285244](image/README/1794613285244.png)

### Current state of project

* Software Status

  * SRS-06 Button Debouncing
    Track Start/ Stop Triggers - Pin change interrupts paired with Timer0 OTC tick provide non-blocking 30ms debouncing, and immediate track state changes
  * SRS-02 Volume Control by Rotary Potentiometer
    Single conversion ADC samples two 5V rotary potentiometers at 25Hz to independently scale each track volume (0-30)
  * SRS-03 Crossfading by Sliding Potentiometer
    Single conversion ADC samples the 3.3V sliding potentiometer to blend relative volumes of A and B
* Hardware status

  * HRS-05 Potentiometer ADC interface
    Single conversion ADC reads 5V rotary potentiometer and 3.3V slider potentiometer

At the moment, we have focused on introducing controls for the songs from the DFPlayer module as we wait on the hardware. The tasks executed this week introduced volume,transitions and start/stop controls for the songs, stored as variables that will be inputted into the DFPlayer module once received. All the hardware has been ordered, and until the hardware arrives we have focused on using alternatives available at Detkin/BE Labs that are meeting our current needs and require minimal changes to be replaced.

### Next week's plan

* Software Status

  * SRS 04 Motion Controlled Filtering (Aditri Schar)
    Map tilt thresholds to discrete filter states, and drive GPIO to select active audio filter path (estimated time 2 hours)
  * SRS-01 Audio Playback (if part arrives - all team members)
    Connect existing volume, crossfader and button state logic to Dual-UART integration of the DFPlayer Mini MP3 modules (estimated time 5 hours)
* Hardware Status

  * HRS 04 IMU Communicate with ATMega328PB (Charlotte Lew )
    Verify register reads ACK/ NACK framing via UART and Salae logic analyzer (estimated time 3 hours)
  * HRS 03 2nd order low/ high pass audio filters (Alekha Malhotra)
    Assemble circuit on breadboard and verify cutoff frequencies using oscilloscope (estimated time 3 hours)

## Sprint Review #2

### Last week's progress

This week we completed SRS-01, HRS-02, HRS-03, HRS-04, and HRS-06, and finalized HRS-01, SRS-02 and SRS-06 by integrating Sprint 1 controls with real audio hardware (detailed below). Push buttons and rotary potentiometers now control two DFPlayer Mini (DFR0299) MP3 modules loaded with FAT32 microSD cards (0001.mp3, 0002.mp3 in /mp3) via dual hardware UART on the ATmega328PB (USART0 for Deck A, USART1 for Deck B). Both audio signals pass through a TLV2462CP single-supply summing amplifier biased at a 2.5 V buffered virtual ground, using two 10k $\Omega$ input resistors and a 10 $\mu$F bypass capacitor, with two $1 \mu$F DC blocking capacitors, a 18k $\Omega$ feedback resistor (for 1.8x gain to boost volume)and a 10 $\mu$F output AC coupling capacitor, followed by active 2nd-order low/high-pass filters (1kHz cutoff, -12dB/octave roll-off) and a 5V speaker amplifier module driving a temporary 4 $\Omega$, 3 W Detkin test speaker (reserving our AS07108PO-WR-R speaker, DigiKey 668-1125-ND, for the final build). We also verified 100 kHz I2C communication with the 3.3V LSM6DS0 IMU (0x6B).

Video showing the audio chain working:
[https://drive.google.com/file/d/1p3w2G4brcnSmfvNz1_kMi0C0zU6KmUAq/view?usp=sharing](https://drive.google.com/file/d/1p3w2G4brcnSmfvNz1_kMi0C0zU6KmUAq/view?usp=sharing)

MPLAB Verification:
[https://drive.google.com/file/d/1KKppshyyz4hW-EUymDB7rnj3VKCJOLxQ/view?usp=sharing](https://drive.google.com/file/d/1KKppshyyz4hW-EUymDB7rnj3VKCJOLxQ/view?usp=sharing)

Power Rail Verification
5V
![5V](image/README/5V.jpeg)

3.3V
![3.3V](image/README/3.3V.jpeg)

Summing Amplifier pinout
![3.3V](image/README/summing_amp.jpeg)

### Current state of project

* Software Status

  * SRS-01 Audio PlaybackDual-UART (USART0/USART1) control of two DFPlayer Minis playing microSD MP3s, with pushbutton interrupts independently starting/pausing both tracks simultaneously
  * SRS-02 Volume Control by Rotary Potentiometer (finalized)5V rotary potentiometer ADC values scale to DFPlayer volume (0–30), transmitting UART commands only on value changes
  * SRS-06 Button Debouncing (finalized)
    30ms Timer0 interrupt debounce verified with live DFPlayer UART commands with zero repeated or missed triggers
* Hardware status

  * HRS-01 Microcontroller & Power RailsATmega328PB running at 16 MHz on a 5V regulated rail with a 3.3V LDO regulator supplying the slide potentiometer and IMU
  * HRS-02 Summing AmplifierTLV2462CP inverting summing amplifier (18k $\Omega$ feedback, 10k $\Omega$ inputs, 10 $\mu$F coupling, $1 \mu$F filtering) mixes and boosts both DFPlayer outputs without clipping
  * HRS-03 2nd-Order Low/High-Pass FiltersActive 2nd-order low-pass and high-pass filters (1 kHz cutoff, -12 dB/octave) integrated between the summing and speaker amplifiers
  * HRS-05 Potentiometer ADC Interface5V rotary pots and 3.3V slide pot wired on breadboard; rotary pots control live audio while slide pot integration is pending
  * HRS-06 Speaker Amplifier
    Soldered amplifier module driven by filtered audio powering a temporary 4 $\Omega$, 3 W test speaker (saving AS07108PO-WR-R, DigiKey 668-1125-ND, for final build)

**Design Note Change**
Instead of Motion-Controlled Filtering (SRS-04), we are pivoting to IMU-based song skipping (sending next/previous track commands over UART to the DFPlayer modules).

### Next week's plan

* Crossfading by Sliding Potentiometer (estimated time 1.5 hours) - Aditri ScharADC logic is tested in isolation (done)
  Integrate 3.3V slide potentiometer ADC scaling with live dual-DFPlayer UART volume commands
* IMU Communication (estimated time 3 hours) - Charlotte Lew3.3V LSM6DS0 IMU wired to TWI0 (PC4/PC5) (done - reading X, Y, Z values)Verify 100 kHz I2C register reads (Saleae Logic Analyzer)Map IMU gesture/tilt thresholds to UART next/previous track commands on the DFPlayer modules
* LED Feedback (estimated time 2 hours) - Alekha Malhotra
  Display playback status, volume levels, and track state on the LED matrix at >= 10 Hz for the MVP demo

## MVP Demo

*Demoed to Chris during Lab on. Wednesday*

1. **Block Diagram**

![1795645004957](image/README/1795645004957.png)The ATmega provides the 5V and 3.3V reference voltages needed for the inputs and outputs. The singular crossfader and the two rotary potentiometers are connected to ADC pins on the ATmega, and SPI and I2C connections are set up for the LCD and IMU respectively with the ATmega. Using a software UART on Pins PD4 and PD7, the ATMega communicates with both DFPlayer Modules, the the output of each modules is driven through a low pass RC filter to eliminate noise. Both outputs are used in a summing amplifier (TLV2462CP op-amp), from which the output is sent to a speaker amplifier connected to a 4ohm,3W speaker.

2. **Firmware**

   - LCD Display and Driver
     To communicate with the LCD over SPI, ST7735 is used, to decide what to display display.c is used and LCD_GFX.c decides how to draw on the LCD.
   - UART
     uart.c communicated establishes the UART connection, where USART0 is used to communicate with the serial terminal.
   - I2C/IMU
     I2C is used to communicated with the IMU at 100kHz rate to read in acceleration information about the I2C positions.
   - Main
     Overall control of the workflow.

     Firmware workflow:
     The main file controls output to each DFPlayer module through the 10 byte packet sent to each module. Main also receives the analog input from each volume control (rotary potentiometer) and the crossfader to determine individual and relative volumes. Main also reads in the IMU to choose the track and calls to the LCD to set the display.

     The main file starts with initializing the global variables for pins and shared values that both are controlled by inputs and are sent to the DF Player module, and importing required fles. The push buttons are initialised to PD2 and PD3 with the internal pull up resistor enabled. An interrupt is used to detect the button presses using timer2 (as timer0 is used for the LCD backlight). The ADC readings for the rotary potentiometers and the crossfader feeds into an update_volume() function which converts the relative voltage to a level between 0-30 for each player relative to the crossfader position.

     Both players use a software UART to communicate with the ATMega, where the ATmega only needs to transmit information to each, where interrupts are disabled during data transmission. A command function implements the 10-byte packet expected by the DFPlayer module based on the intended command (eg: choosing 0x06 for volume, 0x16 for stop etc). For the IMU, the x and y axis control each player independently to move between tracks, where we only consider the dominant axis to choose which module to update, and the function waits to return back to flat to take another reading in.

     The actual main function calls the initializing functions, creates the 2 DFplayer structures and starts each up, and enters a forever while loop which checks for inputs and updates the structures accordingly to alter the output from each module to the speaker, displaying the volume, playback and track on the LCD.

   3. **SRS verification**
3. | ID     | Description                                                                                                                                                                                           | Update                                                                                                                                                                                                                                                                                                                                           |
   | ------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
   | SRS-01 | Audio Playback: The system shall independently start and stop two preloaded audio<br />tracks using pushbuttons, responding within 100 milliseconds. Both tracks shall support simultaneous playback. | Complete                                                                                                                                                                                                                                                                                                                                         |
   | SRS-02 | Volume Control: The system shall read two rotary potentiometers through the ADC at least 20 times per<br /> second to control the volume of each track independently.                                 | Complete                                                                                                                                                                                                                                                                                                                                         |
   | SRS-03 | Crossfading: The system shall read the linear potentiometer at least 20 times per second to<br />adjust the relative volumes of the two tracks, enabling smooth transitions between songs.           | Complete                                                                                                                                                                                                                                                                                                                                         |
   | SRS-04 | Motion-Controlled Filtering: The system shall read IMU data through I2C at least 10 times per second to<br />switch between normal, low-pass, and high-pass audio filtering modes.                    | Updated to use the IMU read through I2C at least 10 times per<br />second to switch songs on DFPlayer Module (Complete)). Due to presence of filters<br />for noise for both DFPlayer modules, and the different song frequencies,<br />we decided to implement sogn selection as a feature instead with 5 songs loaded onto <br />eahc module. |
   | SRS-05 | LED Feedback: The system shall update its LED display at least 10 times<br /> per second to indicate playback status, volume levels, and filtering modes.                                             | Updated to using an LCD (SPI communication) to display<br />playback status, song status and volume levels (Complete)). This was decided <br />due to the ability to display text on an LCD, considering that we felt<br />text would provide more usful feedback about track status and choice                                                 |
   | SRS-06 | Button Debouncing: The system shall implement a 30-millisecond debounce interval to prevent unintended repeated button inputs                                                                         | Complete                                                                                                                                                                                                                                                                                                                                         |

   *Data Collection and verification:*
   SRS-01: Button Readout controlling start/stop for B

   ![1795649220032](image/README/1795649220032.png)

   SRS-02, SRS-03: The timing interval between potentiometer readings was collected for 25 readings and printed on the USART. The reach 20Hz the timing between the readings should be <=50ms.

   ![1795649147771](image/README/1795649147771.png)

   SRS-05: Visual Output on LCD

   [https://drive.google.com/file/d/1TA46Jdq0jjPkY8patkDRquIZ4qZ-6E6I/view?usp=sharing](https://drive.google.com/file/d/1TA46Jdq0jjPkY8patkDRquIZ4qZ-6E6I/view?usp=sharing)

   SRS-06: Debounce MS Implemented in software bye checking if the timing between presses is >=30 ms (lines 96 and 105 in main.c)
4. **HRS**

   1. | ID     | Description                                                                                                                                                                       | Update                                                                                                                                                      |
      | ------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------- |
      | HRS-01 | ATMega328PB microcontroller shall operate at 16MHz powered on a 5V regulated power rail<br />with a 3.3V LDO converter supplying low-voltage rails                                | Complete                                                                                                                                                    |
      | HRS-02 | Summing amplifier at unity gain shall combine analog audio outputs from two<br />DFRobot DFR0299 MP3 modules into a single audio path without clipping                            | Complete - Changed to 1.8 gain as unity gain volume was too low                                                                                             |
      | HRS-03 | Active 2nd order low pass and high pass filter stages with cutoff frequency 1kHz and attenuation roll-off rate -12dB/octave                                                       | Discarded as changed feature from frequency filtering to song selection due to passive RC used to control noise                                            |
      | HRS-04 | IMU shall communicate with ATMega328PB via I2C at a minimum clock rate of 100KHz                                                                                                  | Complete                                                                                                                                                    |
      | HRS-05 | Sliding potentiometer powered across 3.3V reference line and rotary potentiometer on 5V rail shall connect microcontroller to ADC channel to control crossfading and channel gain | Complete                                                                                                                                                    |
      | HRS-06 | Final filtered output shall drive a speaker through and amplifier circuit delivering minimum power output of 1.0W RMS                                                             | Mostly complete (Auditory verification used for loudness, power verification remaining)                                                                    |
      | HRS-07 | Custom 3D printed ABS plastic enclosure of minimum 2mm wall thickness shall house all system components                                                                           | In progress: Since we don't plan to print anything with a specific geometry we<br />are considering using laser cutting instead for the sake of efficiency. |

   HRS-01: Multimeter to measure voltage

   ![1795649779803](image/README/1795649779803.jpg)

   ![1795649790892](image/README/1795649790892.jpg)

   HRS 2: Audio output verified (sound of both mixed together) and oscilloscope reading of signals (channel 2 is the output of the summing amplifier, and channel 1 and 3 are the inputs from Player A and B)
   ![1795649930053](image/README/1795649930053.png)

   HRS-04:Oscilloscope Frequency Readout for the clock = 100.1 kHz, meeting the requirement.

   ![1795649693095](image/README/1795649693095.png)

   HRS 5: Multimeter reading of references

   ![1795649818757](image/README/1795649818757.png)![1795649825940](image/README/1795649825940.png)

   **Elements to Make Project whole**
   To make the project whole we need to work on a casing system for our inputs. We have chosen inputs specificically that mimic knobs and sliders on the DJ board so the encasing will help to clean it up and make the board more user friendly. There is no need for a web user interface since to simulate a DJ board we want the inputs to be physical and tangible.

   **Remaining elements and Risks**

   ---

   The biggest remaining element is the enclosure for the the MiniMix board. At the moment, all our intended software and hardware requirements have been met for functionality. Our plan for the final enclosure focuses on hiding the unnecessary hardware and just providing the user access to start/stop buttons, each rotary potentiometer, the crossfader, the IMU and LCD screen, with the speaker also visible. Our main concern is ensuring the wires don't become unplugged within the box, while balancing any necessary adaptability we need before the demo.

## Final Report

Don't forget to make the GitHub pages public website!
If you’ve never made a GitHub pages website before, you can follow this webpage (though, substitute your final project repository for the GitHub username one in the quickstart guide):  [https://docs.github.com/en/pages/quickstart](https://docs.github.com/en/pages/quickstart)

### 1. Video

### 2. Images

### 3. Results

MiniMix is a compact two-deck DJ board built on the ATmega328PB. Each deck is a DFPlayer Mini MP3 module loaded with 5 songs. Pushbuttons start and stop each deck, two rotary potentiometers set each deck’s volume, and a sliding potentiometer crossfades between the decks. Tilting the board with the IMU skips between songs: the X axis controls Deck A and the Y axis controls Deck B. An LCD shows the playback status, current track, and volume of each deck.

The two DFPlayer outputs are each passed through a low-pass RC filter, then mixed by a TLV2462CP op-amp summing amplifier (1.8x gain) and driven through a speaker amplifier into a 4 Ω, 3 W speaker. The firmware is bare-metal C: the buttons use interrupts with Timer2 debouncing, the potentiometers are read with the ADC, the DFPlayers are controlled over software UART, the IMU over I2C, and the LCD over SPI.

#### 3.1 Software Requirements Specification (SRS) Results

| ID     | Description                                                                                                                                                                                       | Validation Outcome                                                                                                                                      |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------- |
| SRS-01 | Audio Playback: The system shall independently start and stop two preloaded audio tracks using pushbuttons, responding within 100 milliseconds. Both tracks shall support simultaneous playback. | **Met**: Button readouts on the serial terminal confirmed start/stop on each deck.                                                               |
| SRS-02 | Volume Control: The system shall read two rotary potentiometers through the ADC at least 20 times per second to control the volume of each track independently.                                  | **Met**: 25 readings were logged over USART and every interval was ≤ 50 ms (about 25 Hz) [Image verification below].)                           |
| SRS-03 | Crossfading: The system shall read the linear potentiometer at least 20 times per second to adjust the relative volumes of the two tracks, enabling smooth transitions between songs.           | **Met**: Measured with SRS-2, also at a frequency of about 25 Hz. [Image verification below])                                                     |
| SRS-04 | IMU Reading: The system shall read IMU data through I2C at least 10 times per second to switch songs on each DFPlayer module.                                                                     | **Met**: Print statements measuring interval between readings were printed to UART demonstrating a frequency ~20 Hz. [Image verification below]) |
| SRS-05 | LED Feedback: The system shall update its LCD at least 10 times per second to show playback status, song status, and volume levels.                                                              | **Met**                                                                                                                                           |
| SRS-06 | Button Debouncing: The system shall implement a 30-millisecond debounce interval to prevent unintended repeated button inputs                                                                     | **Met**: Debounce is done in software by checking that presses are at least 30 ms apart, with no repeated or missed triggers.                    |

**Changes from proposal:** SRS 04 originally used the IMU to switch between normal, low-pass, and high-pass filtering. Each DFPlayer output already needed an RC filter for noise, and songs vary a lot in frequency content, so we changed the IMU to select songs instead. SRS 05 originally used an LED display. We switched to an LCD so we could show readable text about each track.

**Image verification of SRS**:

SRS-2, SRS-03 [Readout of intervals between ADC readings for sliding and rotary potentiometer]

![1796617305167](image/README/1796617305167.png)

SRS-04 [Interval between IMU readings]

![1796617333262](image/README/1796617333262.png)

#### 3.2 Hardware Requirements Specification (HRS) Results

| ID     | Description                                                                                                                                | Validation Outcome                                                                                                                                                                                                          |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | The ATmega328PB shall operate at 16 MHz on a 5 V regulated rail, with a 3.3 V LDO supplying the low-voltage rails.                         | **Met**: Both rails were verified with a multimeter [Image Verification Below]                                                                                                                                        |
| HRS-02 | A summing amplifier shall combine the analog audio outputs of both DFPlayer modules into a single audio path without clipping.             | **Met**: The oscilloscope shows both inputs and the mixed output. Gain was raised from unity to 1.8x because unity gain was too quiet. Summing amplifier also verified by audio output [Image verification required] |
| HRS-03 | Active 2nd-order low-pass and high-pass filters with a 1 kHz cutoff and -12 dB/octave roll-off.                                            | **Dropped: Dropped when the IMU feature changed from filtering to song selection.**                                                                                                                                  |
| HRS-04 | The IMU shall communicate with the ATmega328PB over I2C at a minimum clock rate of 100 kHz.                                                | **Met**: The SCL clock measured 100.1 kHz on the oscilloscope.[Image verification below]                                                                                                                             |
| HRS-05 | The sliding potentiometer shall be powered from the 3.3 V line and the rotary potentiometers from the 5 V rail, connected to ADC channels. | **Met**: The references were verified with a multimeter. [Image verification below]                                                                                                                                  |
| HRS-06 | The filtered output shall drive a speaker through an amplifier with at least 1.0 W RMS output.                                             | **Met**: Verified through audio output                                                                                                                                                                                |
| HRS-07 | A custom enclosure shall house all system components.                                                                                      | **Met**: We used a laser-cut enclosure instead of a 3D-printed one for speed.[Enclosure Image in final Demo]                                                                                                          |

Image verification:

HRS-01

![1796617766330](image/README/1796617766330.jpg)

![1796617774675](image/README/1796617774675.jpg)

HRS-02

![1796617791173](image/README/1796617791173.png)

HRS-04

![1796617828488](image/README/1796617828488.png)

HRS-05

![1796617859519](image/README/1796617859519.png)![1796617865266](image/README/1796617865266.png)

#### 3.3 Final Results

**Final Demo Video:**
[![MiniMix Final Demo Video](https://img.youtube.com/vi/0vrucU2CdEU/0.jpg)]

**Final Demo Box:**
![MiniMix Box](final_photos/finaldemo_box.jpeg)

**Final Demo Circuit:**
![MiniMix Final Circuit](final_photos/finaldemo_circuit.jpeg)

### 4. Conclusion



We successfully designed, built, and validated MiniMix, a self-contained two-deck hardware DJ console powered by an ATmega328PB microcontroller. Combining tactile rotary potentiometers, a linear crossfader, and debounced pushbuttons with I2C IMU tilt gestures for track selection and an SPI LCD interface delivers a responsive mixing experience without external software. On the hardware side, passive RC low-pass filtering paired with a virtual-ground TLV2462CP summing amplifier (1.8x gain) and a speaker power amplifier blends both DFPlayer Mini audio streams cleanly without clipping.

Through structured sprint planning, GitHub version control, and flexible pair-based collaboration, our team met all milestones by the MVP deadline while troubleshooting a finicky IMU, reducing audio noise, and pivoting from frequency filtering to track selection and an LCD display. If we had more time, we would upgrade to higher-quality speakers, migrate the circuit onto a custom PCB inside a cleaner enclosure, and add sound-modulation features such as audio filtering, digital scratching, and beat looping.

## References

* Microchip Technology Inc.,  *ATmega328PB 8-bit AVR Microcontroller with picoPower Technology Datasheet* , 2018.
* SparkFun Electronics, *SparkFun 6 Degrees of Freedom Breakout - LSM6DSO (Qwiic) Hookup Guide / Product Documentation* (STMicroelectronics LSM6DSO 6-Axis IMU).
* Adafruit Industries, *1.8" 128x160 Color TFT LCD Breakout (ST7735R) Product Guide* (Adafruit Product ID: 358).
* Texas Instruments,  *TLV246x Low-Power Rail-to-Rail Input/Output Operational Amplifiers Datasheet* .
* DFRobot / DigiKey,  *DFR0299 DFPlayer Mini MP3 Player Module* , DigiKey Electronics: [https://www.digikey.com/en/products/detail/dfrobot/DFR0299/6588463](https://www.digikey.com/en/products/detail/dfrobot/DFR0299/6588463).


![Demo Day](final_photos/finaldemo.jpeg)