/**
 * @file telemetry.cpp
 *
 * @brief This file defines the telemetry class used to facilitate
 * telemetry commands and data transfer between the on-board flight
 * computer and the ground station.
 *
 * Spaceshot Avionics 2023-24
 * Illinois Space Society - Software Team
 * Gautam Dayal
 * Nicholas Phillips
 * Patrick Marschoun
 * Peter Giannetos
 * Rishi Gokkumutkkala
 * Aaditya Voruganti
 * Magilan Sendhil
 */

#include "telemetry_backend.h"
#include "pins.h"

/**
 * @brief Default constructor for the telemetry system
 */
TelemetryBackend::TelemetryBackend() : lora(SPI, SX1262_CS, SX1262_BUSY, SX1262_GPIO_1, SX1262_RX_EN, SX1262_RESET, SX1262_TX_EN)
{
}
/**
 * @brief Initializes the telemetry system
 *
 * @return Error Code
 */
ErrorCode TelemetryBackend::init()
{
    if (lora.setup() != SX1268Error::NoError)
        return ErrorCode::LoraCouldNotBeInitialized;
    if (lora.set_modulation_params(8, LORA_BW_250, LORA_CR_4_8, false) != SX1268Error::NoError)
        return ErrorCode::LoraCommunicationFailed;
    if (lora.set_frequency((uint32_t)(TX_FREQ * 1e6)) != SX1268Error::NoError)
        return ErrorCode::LoraCommunicationFailed;
    if (lora.set_tx_power(22) != SX1268Error::NoError)
        return ErrorCode::LoraCommunicationFailed;
    if (lora.set_sync_word(LORA_SYNC_WORD) != SX1268Error::NoError)
        return ErrorCode::LoraCommunicationFailed;

    return ErrorCode::NoError;
}

/**
 * @brief Gets RSSI of recent packets
 *
 * @return RSSI of most recent packet
 */
int16_t TelemetryBackend::getRecentRssi()
{
    return 0;
}

/**
 * @brief Sets new frequency for the LoRa module
 *
 * @param freq New frequency to set the LoRa module to (MHz)
 */
ErrorCode TelemetryBackend::setFrequency(float freq)
{
    if (lora.set_frequency((uint32_t)(freq * 1e6)) != SX1268Error::NoError)
    {
        return ErrorCode::LoraCommunicationFailed;
    }
    else
    {
        return ErrorCode::NoError;
    }
}
