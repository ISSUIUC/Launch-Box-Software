# Launch Box Software

Firmware for the two Launch Box boards. Both carry an ESP32-S3-MINI-1U and an
E22-900MM22S (SX1262) LoRa radio. 

Ground = control center
Receiver = Remote ignitor

## Build and flash

    pio run -e hw_test_receiver            # build
    pio run -e hw_test_receiver -t upload  # build and flash
    pio run                                # build every target

Each hardware test is switched on with a `#define` (for example
`SIMPLE_LED_TEST`) in `src/<target>/main.cpp`.
