# Launch Box Software

Firmware for the two Launch Box boards. 

Ground = control center
Receiver = Remote ignitor

## Build and flash

    pio run -e hw_test_receiver            # build
    pio run -e hw_test_receiver -t upload  # build and flash
    pio run                                # build every target

