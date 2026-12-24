# IoT Salt Tank Monitor

**Embedded systems | PCB design | Ultrasonic sensing | Wi-Fi | Low-power IoT**

Designed by Griffin Moskal

## Overview
A battery-powered monitoring device designed to eliminate routine manual inspections of a water softener salt tank. An ultrasonic sensor measures the distance to the salt surface, an ESP32 processes the measurement, and a Blynk dashboard displays the estimated fill level remotely.

| Custom PCB design | Mobile dashboard prototype |
| --- | --- |
| ![PCB](images/completed-pcb.jpg) | <img src="images/blynk-dashboard.jpg" width="230" alt="Blynk dashboard showing 63 percent"> |

## System architecture

```mermaid
flowchart LR
    A[Ultrasonic sensor] -->|Echo pulse| B[ESP32-C6]
    B -->|Trigger| A
    C[3.7 V LiPo] --> B
    C --> D[Voltage divider]
    D -->|ADC| B
    B -->|Wi-Fi| E[Blynk Cloud]
    E --> F[Mobile dashboard]
```

## Design evolution

| Iteration | Implementation | Outcome |
| --- | --- | --- |
| 1 | Arduino Uno R3, ultrasonic sensor, three LEDs | Demonstrated local salt-level indication |
| 2 | ESP32 and Blynk | Demonstrated remote percentage-based monitoring |
| 3 | ESP32-C6, 3.3 V-compatible ultrasonic sensor, custom PCB | Designed compact battery-powered hardware with battery voltage sensing |

### Prototype 1 — Local indication
The first prototype used an Arduino Uno R3 and a 40 kHz ultrasonic sensor. Green, yellow, red and blinking red LEDs indicated progressively lower salt levels. Serial output supported measurement debugging.

![Arduino breadboard](images/prototype-1-front.jpg)

### Prototype 2 — Wireless monitoring
An ESP32 replaced the local LED interface with Wi-Fi communication to Blynk. The measured distance was mapped to a percentage for the mobile dashboard.

![ESP32 breadboard](images/prototype-2.jpg)

### Prototype 3 — Custom hardware
The design transitioned to an ESP32-C6 and HC-SR04P sensor compatible with a 3.3 V supply. This avoided the need for a 5 V sensor supply and its echo-level divider. A separate voltage divider was added for battery monitoring. The PCB was designed in KiCad, with modified battery-pad access and a connector for the rechargeable battery. Gerber files were prepared for fabrication through JLCPCB.

![Schematic](images/schematic.jpg)

![PCB layout](images/pcb-layout.jpg)

## Measurement and firmware
The ultrasonic time-of-flight measurement uses `d = c × t / 2`, where the nominal speed of sound is 343 m/s at room temperature. The prototype maps 40 cm to 100% and 80 cm to 0% using `fill = 2.5 × (80 - d_cm)`. This is a height-based estimate, not a direct measurement of salt mass.

Firmware was developed in Arduino IDE using C++. The design incorporates GPIO trigger/echo timing, serial debugging, Wi-Fi communication, ADC battery sensing and a planned daily wake/deep-sleep duty cycle.

## Power management
A 600 mAh rechargeable battery and a daily three-second active interval were considered. Using assumed currents of 150 mA active and 15 µA asleep gives an idealized average of approximately 20.2 µA and a theoretical runtime of 3.4 years. The original design estimate was 2.5 years after allowing for battery aging and discharge. These are estimates, not measured battery-life results; actual whole-device sleep current, sensor current, divider loading and Wi-Fi connection duration must be verified.

## Testing and engineering lessons
- Demonstrated LED transitions at different sensor-to-salt distances.
- Demonstrated a Blynk dashboard displaying a scaled salt level.
- Identified the mismatch between a 5 V sensor and a battery-powered 3.3 V system.
- Designed a battery-voltage measurement circuit and PCB assembly features.
- Documented ADC accuracy and Wi-Fi connection issues during development; final quantitative validation is not included in the supplied documentation.

## Repository contents
- `images/` — original project photographs and design screenshots.
- `docs/` — detailed design notes and power analysis.
- `firmware/` — reconstructed early prototype code and instructions for adding original source.

## Future improvements
Low-salt notifications, temperature compensation for ultrasonic ranging, verified whole-system power measurements and long-term reliability testing.

## Tools and technologies
Arduino IDE, C++, ESP32, GPIO, ADC, serial communication, Wi-Fi, Blynk IoT, KiCad, SolidWorks.

*Portfolio documentation assembled from the original project presentation and design notes. Native PCB, CAD and final firmware files are not included because they were not supplied.*
