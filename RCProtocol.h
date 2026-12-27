#ifndef RC_PROTOCOL_H
#define RC_PROTOCOL_H

#include <Arduino.h>

inline uint16_t DecodeSbusChannel(const byte *frame, uint8_t channel) {
  uint32_t bitIndex = (uint32_t)channel * 11U;
  uint32_t byteIndex = bitIndex / 8U;
  uint32_t bitOffset = bitIndex % 8U;
  const byte *data = frame + 1;

  return (uint16_t)(((uint32_t)data[byteIndex]
    | ((uint32_t)data[byteIndex + 1] << 8)
    | ((uint32_t)data[byteIndex + 2] << 16)) >> bitOffset) & 0x07FF;
}

inline uint16_t DecodeCrsfChannel(const byte *payload, uint8_t channel) {
  uint32_t bitIndex = (uint32_t)channel * 11U;
  uint32_t byteIndex = bitIndex / 8U;
  uint32_t bitOffset = bitIndex % 8U;

  return (uint16_t)(((uint32_t)payload[byteIndex]
    | ((uint32_t)payload[byteIndex + 1] << 8)
    | ((uint32_t)payload[byteIndex + 2] << 16)) >> bitOffset) & 0x07FF;
}

#endif
