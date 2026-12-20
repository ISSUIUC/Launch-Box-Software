#pragma once

#include "errors.h"
#include "hal.h"
#include "pins.h"

#include <E22.h>

// Change to 434.0 or other frequency, must match RX's freq!
#define TX_FREQ 915.0

#define TX_OUTPUT_POWER 22      // dBm
#define LORA_BANDWIDTH 0        // [0: 125 kHz, 1: 250 kHz, 2: 500 kHz, 3: Reserved]
#define LORA_SPREADING_FACTOR 8 // [SF7..SF12]
#define LORA_CODINGRATE 4       // [1: 4/5, 2: 4/6,  3: 4/7,  4: 4/8]
#define LORA_PREAMBLE_LENGTH 10 // Same for Tx and Rx
#define LORA_SYMBOL_TIMEOUT 0   // Symbols
#define LORA_FIX_LENGTH_PAYLOAD_ON false
#define LORA_IQ_INVERSION_ON false
#define RX_TIMEOUT_VALUE 1000
#define TX_TIMEOUT_VALUE 1000
#define LORA_BUFFER_SIZE 64 // Define the payload size here
#define LORA_SYNC_WORD 0x67 // private LoRa sync word

/**
 * @class TelemetryBackend
 *
 * @brief Class that wraps the Telemetry functions
 */
class TelemetryBackend
{
public:
    TelemetryBackend();
    [[nodiscard]] ErrorCode init();

    int16_t getRecentRssi();
    ErrorCode setFrequency(float frequency);
    void set_spi_mutex(SemaphoreHandle_t mtx) { lora.set_spi_mutex(mtx); }

    /**
     * @brief This function transmits data from the struct provided as
     * the parameter (data collected from sensor suite) to the
     * ground station. The function also switches to a new commanded
     * frequency based on a previously received command and waits for
     * a response from the ground station.
     *
     * @param sensor_data: struct of data from the sensor suite to be
     *                     transmitted to the ground station.
     *
     * @return void
     */
    template <typename T>
    void send(const T &data)
    {
        static_assert(sizeof(T) <= 0xFF, "The data type to send is too large"); // Max payload is 255

        SX1268Error result = lora.send((uint8_t *)&data, sizeof(T));
        if (result != SX1268Error::NoError)
        {
            Serial.print("Lora TX error ");
            Serial.println((int)result);
            // Re init the lora
            (void)init();
        }
    }

    /**
     * @brief Reads message from the LoRa
     *
     * @param write The buffer to write the data to
     *
     * @return bool indicating a successful read and write to buffer
     */
    template <typename T>
    bool read(T *write, int wait_milliseconds)
    {
        static_assert(sizeof(T) <= 0xFF, "The data type to receive is too large");
        uint8_t len = sizeof(T);
        // set receive mode
        SX1268Error result = lora.recv((uint8_t *)write, len, wait_milliseconds);
        if (result == SX1268Error::NoError)
        {
            return true;
        }
        else if (result == SX1268Error::RxTimeout)
        {
            return false;
        }
        else
        {
            Serial.print("Lora error on rx ");
            Serial.println((int)result);

            // Re init the lora
            (void)init();
            return false;
        }
    }

private:
    SX1268 lora;
};
