# 🌞 Solar Tracking System with Rain Detection

## Overview
This project is an **Arduino-based Solar Tracking System** with integrated **Rain Detection**.  
It automatically adjusts the position of a solar panel to maximize sunlight exposure while monitoring rain conditions for safety.

## Features
- **Dual LDR Sensors**: Detect sunlight intensity from two directions.
- **Servo Motor Control**: Rotates the solar panel between 0°–180° for optimal positioning.
- **Rain Sensor**: Detects wet conditions and triggers a safety LED.
- **LED Indicators**:
  - 🔴 Red LED → Sunlight detected
  - 🔵 Blue LED → Rain detected
- **Failsafe Mechanisms**:
  - Resets to default position (90°) in low light or balanced light conditions.
  - Constrained servo range to prevent over-rotation.

## Hardware Requirements
- Arduino Uno (or compatible board)
- 2 × LDR sensors
- 1 × Rain sensor (analog output)
- 1 × Servo motor (PWM pin 11)
- 2 × LEDs (Red & Blue)
- Resistors and jumper wires

## Pin Configuration
| Component   | Pin  |
|-------------|------|
| LDR1        | A0   |
| LDR2        | A1   |
| Rain Sensor | A2   |
| Red LED     | D4   |
| Blue LED    | D3   |
| Servo Motor | D11  |

## Code Explanation
- **Thresholds**:
  - `LOW_LIGHT_THRESHOLD = 100` → Below this, system resets to default.
  - `RAIN_THRESHOLD = 500` → Below this, rain is detected.
- **Error Margin**:
  - `error = 10` → Prevents unnecessary servo movement when light difference is small.
- **Servo Control**:
  - Moves left/right based on which LDR detects stronger light.
  - Resets to 90° when balanced or in low light.

## How It Works
1. LDR sensors measure light intensity.
2. Arduino compares values:
   - If one side is brighter → Servo rotates towards it.
   - If balanced → Servo resets to 90°.
3. Rain sensor checks for wet conditions:
   - If rain detected → Blue LED turns ON.
4. Red LED indicates sunlight presence.

## Future Improvements
- Add **dual-axis tracking** (4 LDRs + 2 servos).
- Integrate **RTC or GPS** for time-based tracking.
- Optimize with **smart algorithms** for efficiency.
<img width="1200" height="1600" alt="image" src="https://github.com/user-attachments/assets/bf86c55e-3989-44c9-b617-d6ae1656b3fa" />

---

## License
This project is licensed under the MIT License.  
Feel free to use, modify, and distribute with attribution.

