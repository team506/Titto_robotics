# TittoDIYLib

> Arduino library for controlling Titto biped robot and similar 4-servo biped platforms.

## Table of Contents

- [Compatible Hardware](#compatible-hardware)
- [Library Structure](#library-structure)
- [Quick Start](#quick-start)
- [Movement Functions](#movement-functions)
- [Dance Functions](#dance-functions)
- [Sound Functions](#sound-functions)
- [Gesture Functions](#gesture-functions)
- [Examples](#examples)
- [API Reference](#api-reference)
- [Troubleshooting](#troubleshooting)
- [Contributing](#contributing)

## Compatible Hardware

Designed for Arduino Nano boards, adaptable to other microcontrollers:

- Arduino Nano (every version)
- Arduino Uno
- Arduino Micro
- Arduino Mega
- Arduino Mini
- Arduino Leonardo
- ESP8266
- ESP32

## Library Structure

```
TittoDIYLib/
├── src/
│   ├── Titto.cpp          # Main library implementation
│   ├── Titto.h            # Main header file
│   ├── Titto_gestures.h   # Gesture definitions
│   ├── Titto_mouths.h     # Mouth pattern functions
│   ├── Titto_sounds.h     # Sound effect definitions
│   ├── Titto_matrix.h     # LED matrix control
│   ├── Oscillator.cpp     # Smooth servo movement algorithm
│   ├── Oscillator.h
│   └── SerialCommand.cpp  # Bluetooth communication
├── examples/              # Example sketches
├── keywords.txt           # Syntax highlighting
├── library.properties     # Library metadata
└── README.md
```

## Quick Start

### Pin Configuration

Default servo and buzzer pin assignments (AVR Arduino):

```cpp
#define LeftLeg   2  // Left leg servo
#define RightLeg  3  // Right leg servo
#define LeftFoot  4  // Left foot servo
#define RightFoot 5  // Right foot servo
#define Buzzer   13  // Buzzer pin
```

### Basic Setup

```cpp
#include <Titto.h>
Titto Titto;

void setup() {
  // Initialize with calibration enabled (true = calibrate servos)
  Titto.init(LeftLeg, RightLeg, LeftFoot, RightFoot, true, Buzzer);
  Titto.home();  // Move to neutral standing position
}

void loop() {
  Titto.walk(10, 1000, 1);  // Walk 10 steps forward at normal speed
  delay(1000);
}
```

## Movement Functions

All movement functions use smooth servo oscillation.

### Walk

```cpp
Titto.walk(steps, time, direction);
```

- `steps`: Number of steps to perform
- `time`: Duration per step in milliseconds (500-3000 recommended, higher = slower)
- `direction`: `1` for forward, `-1` for backward

Example:
```cpp
Titto.walk(5, 1000, 1);  // 5 steps forward
```

Speed reference: Slow=2000, Normal=1000, Fast=500

### Turn

```cpp
Titto.turn(steps, time, direction);
```

- `steps`: Number of turn steps
- `time`: Duration per step in milliseconds
- `direction`: `1` for left, `-1` for right

### Bend

```cpp
Titto.bend(steps, time, direction);
```

- `direction`: `1` for left bend, `-1` for right bend

### Shake Leg

```cpp
Titto.shakeLeg(steps, time, direction);
```

- `direction`: `1` for left, `-1` for right

### Jump

```cpp
Titto.jump(steps, time);
```

Note: Robot performs an up-down motion, not a true jump.

## Dance Functions

Dance routines with adjustable height/size parameter `h`.

### Moonwalker

```cpp
Titto.moonwalker(steps, time, height, direction);
```

- `height`: 15-40 recommended

Example:
```cpp
Titto.moonwalker(3, 1000, 25, 1);
```

### Crusaito

```cpp
Titto.crusaito(steps, time, height, direction);
```

- `height`: 20-50 recommended

### Flapping

```cpp
Titto.flapping(steps, time, height, direction);
```

- `height`: 10-30 recommended
- `direction`: `1` for front, `-1` for back

### Swing

```cpp
Titto.swing(steps, time, height);
```

- `height`: 0-50 recommended

### Tiptoe Swing

```cpp
Titto.tiptoeSwing(steps, time, height);
```

- `height`: 0-50 recommended

### Jitter

```cpp
Titto.jitter(steps, time, height);
```

- `height`: 5-25 recommended

### Up Down

```cpp
Titto.updown(steps, time, height);
```

- `height`: 0-90 recommended

### Ascending Turn

```cpp
Titto.ascendingTurn(steps, time, height);
```

- `height`: 5-15 recommended

## Sound Functions

### Predefined Sounds

19 built-in sound effects accessible via `sing()`:

```cpp
Titto.sing(S_connection);
Titto.sing(S_disconnection);
Titto.sing(S_buttonPushed);
Titto.sing(S_mode1);
Titto.sing(S_mode2);
Titto.sing(S_mode3);
Titto.sing(S_surprise);
Titto.sing(S_OhOoh);
Titto.sing(S_OhOoh2);
Titto.sing(S_cuddly);
Titto.sing(S_sleeping);
Titto.sing(S_happy);
Titto.sing(S_superHappy);
Titto.sing(S_happy_short);
Titto.sing(S_sad);
Titto.sing(S_confused);
Titto.sing(S_fart1);
Titto.sing(S_fart2);
Titto.sing(S_fart3);
```

### Custom Tones

```cpp
Titto._tone(frequency, noteDuration, silentDuration);
```

- `frequency`: Tone frequency in Hz
- `noteDuration`: Length of tone in milliseconds
- `silentDuration`: Pause after tone in milliseconds

### Bend Tones

```cpp
Titto.bendTones(initialFreq, finalFreq, factor, noteDuration, silentDuration);
```

- `initialFreq`: Starting frequency in Hz
- `finalFreq`: Ending frequency in Hz
- `factor`: Multiplier for frequency progression (e.g., 1.04)
- `noteDuration`: Length of each note
- `silentDuration`: Silence between notes

## Gesture Functions

Gestures combine movement and sound to express emotions:

```cpp
Titto.playGesture(gestureName);
```

Available gestures:

- `TittoHappy` - Happy emotion
- `TittoSuperHappy` - Very happy
- `TittoSad` - Sad emotion
- `TittoVictory` - Victory celebration
- `TittoAngry` - Angry emotion
- `TittoSleeping` - Sleeping mode
- `TittoFretful` - Fretful/grumpy
- `TittoLove` - Loving gesture
- `TittoConfused` - Confused reaction
- `TittoFart` - Fart sound effect
- `TittoWave` - Waving hello/goodbye
- `TittoMagic` - Magic show trick
- `TittoFail` - Failure gesture

## Examples

Find all examples in Arduino IDE:

**File** → **Examples** → **TittoDIYLib**

| Example | Description |
|---------|-------------|
| `Titto_allmoves` | Test all movements, sounds, and gestures |
| `Titto_APP` | Bluetooth mobile app integration |
| `Titto_touchmodes` | Touch sensor/button demo modes |
| `Titto_avoid` | Obstacle avoidance with ultrasonic sensor |
| `Titto_CalibrationWalk` | Servo calibration walk |
| `Titto_happybirthday` | Birthday melody |
| `Titto_singleladies` | Dance to "Single Ladies" |
| `Titto_smoothcriminal` | Dance to "Smooth Criminal" |
| `Titto_testSensor` | Read any analog sensor |
| `Titto_photoresistor` | Light sensor testing |

## API Reference

### Core Functions

| Function | Parameters | Returns | Description |
|----------|------------|---------|-------------|
| `init()` | pins[], calibrate, buzzerPin | void | Initialize servos and pins |
| `home()` | - | void | Move to neutral standing position |
| `walk()` | steps, time, dir | void | Walking gait |
| `turn()` | steps, time, dir | void | Rotate in place |
| `bend()` | steps, time, dir | void | Bend body sideways |
| `shakeLeg()` | steps, time, dir | void | Shake one leg |
| `jump()` | steps, time | void | Up-down jumping motion |
| `sing()` | soundID | void | Play predefined sound |
| `_tone()` | freq, onTime, offTime | void | Play custom tone |
| `bendTones()` | freq1, freq2, factor, on, off | void | Play frequency sweep |
| `playGesture()` | gesture | void | Execute gesture routine |

*Full API documentation available in header files (`src/*.h`).*

## Troubleshooting

### Compilation Errors

**"Titto.h: No such file or directory"**
- Ensure library is installed in Arduino IDE libraries folder
- Restart Arduino IDE after installation

### Servo Issues

**Servos jitter or move erratically**
- Check power supply (externally powered servos recommended)
- Verify wiring connections
- Ensure sufficient current (servos can draw 500mA+ each)

**Calibration problems**
- Servos may need manual calibration adjustment in `Titto.h` or `Oscillator.h`
- Call `Titto.home()` after `init()` to center servos

### Sound Not Playing

**Buzzer silent**
- Verify buzzer is passive (active buzzers won't work with tone() function)
- Confirm correct buzzer pin defined in `init()`
- Check buzzer wiring (positive to pin, negative to GND)

### ESP32 Compatibility

Some examples may require pin number adjustments. ESP32 does not support all PWM pins for servo control.
