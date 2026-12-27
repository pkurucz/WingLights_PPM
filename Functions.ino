#include "common.h"

#include "RCProtocol.h"

static byte sbusFrame[25];
static byte sbusFramePos = 0;

static byte crsfFrame[64];
static byte crsfFramePos = 0;

void InitRCInput() {
#if RC_PROTOCOL == RC_PROTOCOL_PPM
  pinMode(RC_INPUT_PIN, INPUT_PULLUP);
  Serial.println("RC input: PPM");
#elif RC_PROTOCOL == RC_PROTOCOL_SBUS
  // WARNING: SBUS decoding has not been tested on hardware.
  pinMode(RC_SERIAL_RX_PIN, INPUT);
  Serial1.begin(100000, SERIAL_8E2);
  sbusFramePos = 0;
  Serial.println(SBUS_INVERTED
    ? "RC input: SBUS (inverted line, external UART inverter required)"
    : "RC input: SBUS (non-inverted UART line)");
#elif RC_PROTOCOL == RC_PROTOCOL_CRSF
  // WARNING: CRSF RX decoding has not been tested on hardware.
  pinMode(RC_SERIAL_RX_PIN, INPUT);
  Serial1.begin(420000);
  crsfFramePos = 0;
  Serial.println("RC input: CRSF RX-only");
#else
#error "RC_PROTOCOL must be RC_PROTOCOL_PPM, RC_PROTOCOL_SBUS, or RC_PROTOCOL_CRSF"
#endif
}

static int NormalizeSbusChannel(uint16_t value) {
  if (value < 172) value = 172;
  if (value > 1811) value = 1811;
  return (int)((uint32_t)(value - 172) * 1000UL / (1811UL - 172UL));
}

static int NormalizeCrsfChannel(uint16_t value) {
  if (value < 172) value = 172;
  if (value > 1811) value = 1811;
  return (int)((uint32_t)(value - 172) * 1000UL / (1811UL - 172UL));
}

static bool ProcessSbusByte(byte value) {
  if (sbusFramePos == 0) {
    if (value != 0x0F) return false;
  }

  sbusFrame[sbusFramePos++] = value;
  if (sbusFramePos < 25) return false;

  sbusFramePos = 0;

  if (sbusFrame[24] & 0x08) return false;  // Failsafe

  for (int i = 0; i < RC_CHANNELS_TO_MONITOR + 1; i++) {
    uint16_t channel = DecodeSbusChannel(sbusFrame, i);
    ppmValues[i] = NormalizeSbusChannel(channel);
  }
  lastValidSignal = millis();
  return true;
}

static uint8_t CrsfCrc8(const byte *data, byte length) {
  uint8_t crc = 0;
  for (byte i = 0; i < length; i++) {
    crc ^= data[i];
    for (byte bit = 0; bit < 8; bit++) {
      crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0xd5) : (uint8_t)(crc << 1);
    }
  }
  return crc;
}

static bool ProcessCrsfByte(byte value) {
  if (crsfFramePos == 0) {
    // CRSF uses several device addresses. The frame address is not needed
    // because RC channel frame type 0x16 identifies the payload.
  }

  crsfFrame[crsfFramePos++] = value;
  if (crsfFramePos < 2) return false;

  byte frameLength = crsfFrame[1];
  byte totalLength = frameLength + 2;
  if (frameLength < 2 || totalLength > sizeof(crsfFrame)) {
    crsfFramePos = 0;
    return false;
  }
  if (crsfFramePos < totalLength) return false;

  crsfFramePos = 0;
  if (CrsfCrc8(&crsfFrame[1], frameLength) != crsfFrame[totalLength - 1]) return false;
  if (crsfFrame[2] != 0x16) return true;

  for (int i = 0; i < RC_CHANNELS_TO_MONITOR + 1; i++) {
    uint16_t channel = DecodeCrsfChannel(crsfFrame + 3, i);
    ppmValues[i] = NormalizeCrsfChannel(channel);
  }
  lastValidSignal = millis();
  return true;
}

static void ReadSerialFrame() {
  while (Serial1.available() > 0) {
#if RC_PROTOCOL == RC_PROTOCOL_SBUS
    ProcessSbusByte((byte)Serial1.read());
#elif RC_PROTOCOL == RC_PROTOCOL_CRSF
    ProcessCrsfByte((byte)Serial1.read());
#endif
  }
}

/*
 * This function reads the PPM signal and updates the global variable ppmValues with the values for the channels that we care about.
 * After loading ppmValues this function also updates the global variable lastRead which is used to control how often this function
 * runs and also to determine if we have a valid signal.
 * 
 * This function should only run after a certain ammount of time (defined by MIN_TIME_BETWEEN_PPM_READS) has passed since the last read
 * because it takes so long to run. This makes sure that we don't spend all of our time reading PPM values and don't leave any
 * time for LED updates. It would be much more elegant to do this with interrupts vs. waiting for a complete PPM frame each time we want
 * an update, but I haven't been able to figure out how to do that with FastLED because of the way it enables / disables interrupts.
 * See https://github.com/FastLED/FastLED/wiki/Interrupt-problems for more info.
 */
void ReadSignal() {
#if RC_PROTOCOL == RC_PROTOCOL_PPM
  currentRead = millis();

  // Only run if enough time has passed since the last read
  if (currentRead - lastRead >= MIN_TIME_BETWEEN_PPM_READS) {
    int values[RC_INPUT_CHANNELS + 1], startingPos;
    for (int i = 0; i < RC_INPUT_CHANNELS + 1; i++) {
      values[i] = pulseIn(RC_INPUT_PIN,HIGH);
      if (values[i] == 0) return;   // Exit funciton if singal is invalid      
      if (values[i] > 3000) startingPos = i;  // With all channels maxed out the space between frames was ~ 3800us
    }

    // Copy values to ppmValues
    for (int i = 0; i < RC_CHANNELS_TO_MONITOR + 1; i++) {
      ppmValues[i] = values[(i + startingPos) % (RC_INPUT_CHANNELS + 1)] - 587;  // My captured values were offset by +587us
      
      // Ensure all values fall between 0 and 1000
      if (ppmValues[i] > 1000) ppmValues[i] = 1000;
      if (ppmValues[i] < 0) ppmValues[i] = 0;
    }
    
    lastRead = currentRead;
    lastValidSignal = currentRead;
  }
#else
  ReadSerialFrame();
#endif
}


bool ValidSignal() {
  if (millis() - lastValidSignal > 3000) return false;
  else return true;
}


void SetOperatingMode() {
  static byte lastOperatingMode = 0;

  if (!ValidSignal()) operatingMode = 0;                                                         // Mode 0 - Lost signal
  else if (ppmValues[CHANNEL_MODE] <= 333) operatingMode = 1;                                    // Mode 1 - Off     
  else if (ppmValues[CHANNEL_MODE] > 333 && ppmValues[CHANNEL_MODE] < 666) operatingMode = 2;    // Mode 2 - LOS
  else if (ppmValues[CHANNEL_MODE] >= 666) operatingMode = 3;                                    // Mode 3 - Patterns       

  // Update lastOperatingMode if it has changed
  if (operatingMode != lastOperatingMode) {
    lastOperatingMode = operatingMode;
    Serial.print("Operating mode changed to: ");
    Serial.println(operatingMode);
  }
}


void SetPattern() {
  static byte lastPatternNumber = 0;
  
  // Map ppmValues[CHANNEL_PATTERN] to a pattern number between 1 and 6
  // This lines up with the 6 position switch on the Radiomaster TX16S
  patternNumber = ((ppmValues[CHANNEL_PATTERN] + 100) / 200) + 1;
  if (patternNumber >= 7) patternNumber = 6;  // Handle values outside of the expected range

  // Update lastPatternNumber if it has changed
  if (patternNumber != lastPatternNumber) {
    lastPatternNumber = patternNumber;
    Serial.print("Pattern number changed to: ");
    Serial.print(patternNumber);
    Serial.print(", ppmValue: ");
    Serial.println(ppmValues[CHANNEL_PATTERN]);
  }
}
