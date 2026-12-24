# Engineering design notes

## Initial prototype thresholds
| Distance (cm) | Indication |
|---|---|
| ≤45.72 | Green |
| >45.72 to 60.96 | Yellow |
| >60.96 to 76.2 | Red |
| >76.2 | Blinking red |

![Top view](../images/prototype-1-top.jpg)

| Full | Half | Low |
|---|---|---|
| ![Green](../images/prototype-1-test-green.jpg) | ![Yellow](../images/prototype-1-test-yellow.jpg) | ![Red](../images/prototype-1-test-red.jpg) |

## Hardware transition
The initial HC-SR04 requires a 5 V supply. The later HC-SR04P was selected for compatibility with the 3.3 V supply. The original design notes considered a 1 kΩ / 2 kΩ echo divider for the 5 V sensor; this was not required for the later sensor when powered at 3.3 V. The battery ADC divider is a separate circuit.

![Final breadboard](../images/final-breadboard.jpg)

The presentation describes an early battery divider with two 120 Ω resistors. If continuously connected across 3.7 V, that divider alone draws approximately 15.4 mA. This is incompatible with the microamp-level sleep budget. Verify the actual final resistor values and whether the divider and sensor are switched off during sleep before claiming battery runtime.

## Power estimate
Average current = (150 mA × 3 s + 0.015 mA × 86,397 s) / 86,400 s = 0.02021 mA.
Ideal runtime = 600 mAh / 0.02021 mA ≈ 29,690 hours ≈ 3.39 years.
The original notes estimate 2.5 years after derating. This calculation is conditional and excludes any loads not represented by the assumed currents. No measured complete-system lifetime is documented.

## Validation status
The source presentation documents breadboard operation and PCB design, as well as assembly and ADC debugging. It does not provide final measured accuracy, sleep current or long-term reliability data. SolidWorks enclosure development is referenced but native CAD files are unavailable.
