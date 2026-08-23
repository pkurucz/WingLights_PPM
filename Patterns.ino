#include "common.h"


// Pattern 1 - Set all LEDs to a solid color
void Pattern1() {
  int hue = map(ppmValues[CHANNEL_ADJUST], 0, 1000, 0, 215);
  fill_solid(topLeftLEDs, TOP_LED_COUNT, CHSV(hue, 255, 255));
  fill_solid(topRightLEDs, TOP_LED_COUNT, CHSV(hue, 255, 255));
  fill_solid(bottomLeftLEDs, BOTTOM_LED_COUNT, CHSV(hue, 255, 255));
  fill_solid(bottomRightLEDs, BOTTOM_LED_COUNT, CHSV(hue, 255, 255));
  FastLED.show();
}

// Pattern 2 - Cycle all LEDs through all HSV colors
void Pattern2() {
  for (int i = 0; i <= 255; i++) {
    for (int j = 0; j < TOP_LED_COUNT; j++) {
      topLeftLEDs[j] = CHSV(i, 255, 255);
      topRightLEDs[j] = CHSV(i, 255, 255);
    }
    for (int j = 0; j < BOTTOM_LED_COUNT; j++) {
      bottomLeftLEDs[j] = CHSV(i, 255, 255);
      bottomRightLEDs[j] = CHSV(i, 255, 255);
    }
    FastLED.show();

    if (ppmValues[CHANNEL_ADJUST] > 0) {
      int waitTime = map(ppmValues[CHANNEL_ADJUST], 0, 1000, 0, 20);
      delay(waitTime);
    }
    
    ReadSignal();
    SetOperatingMode();
    SetPattern();

    if (operatingMode != 3 || patternNumber != 2) break;
  }
}

// Pattern 3 - Static Rainbow
void Pattern3() {
  // Handle the fact that the last TOP_ENDPLATE_LED_COUNT LEDs in topLEDs are actually on the wing endplates
  // Color those LEDs green to indicate the wing endplates
  for (int i = 0; i < TOP_LED_COUNT; i++) {
    if (i < TOP_LED_COUNT - TOP_ENDPLATE_LED_COUNT) {
      topLeftLEDs[i] = CHSV((192 / (TOP_LED_COUNT - 4)) * i, 255, 255);
    } else {
      topLeftLEDs[i] = COLOR_GREEN();
    }

    if (i < TOP_LED_COUNT - TOP_ENDPLATE_LED_COUNT) {
      topRightLEDs[i] = CHSV((192 / (TOP_LED_COUNT - 4)) * i, 255, 255);
    } else { 
      topRightLEDs[i] = COLOR_GREEN();
    }
  } 

  for (int i = 0; i < BOTTOM_LED_COUNT; i++) {
    bottomLeftLEDs[i] = CHSV((192 / (BOTTOM_LED_COUNT - 1)) * i, 255, 255);
    bottomRightLEDs[i] = CHSV((192 / (BOTTOM_LED_COUNT - 1)) * i, 255, 255);
  }
  FastLED.show();
}

// Pattern 4 - Scrolling Rainbow
void Pattern4() {
  unsigned long topPreviousMillis = 0;
  unsigned long bottomPreviousMillis = 0;
  unsigned long topStepCounter = 0;
  unsigned long bottomStepCounter = 0;
  int totalDuration = 1000;  // Define how long it should take to finish the pattern once, in miliseconds
  int topLoopInterval = totalDuration / TOP_LED_COUNT;
  int bottomLoopInterval = totalDuration / BOTTOM_LED_COUNT;

  while (operatingMode == 3 && patternNumber == 4) {
    unsigned long currentMillis = millis();
    
    if (currentMillis - topPreviousMillis >= topLoopInterval) {
      for (int i = 0; i < TOP_LED_COUNT; i++) {
        topLeftLEDs[(i + topStepCounter) % TOP_LED_COUNT] = CHSV((255 / (TOP_LED_COUNT - 1)) * i, 255, 255);
        topRightLEDs[(i + topStepCounter) % TOP_LED_COUNT] = CHSV((255 / (TOP_LED_COUNT - 1)) * i, 255, 255);
      }
      FastLED.show();
      topStepCounter++;
      topPreviousMillis = currentMillis;
    } 

    if (currentMillis - bottomPreviousMillis >= bottomLoopInterval) {
      for (int i = 0; i < BOTTOM_LED_COUNT; i++) {
        bottomLeftLEDs[(i + bottomStepCounter) % BOTTOM_LED_COUNT] = CHSV((255 / (BOTTOM_LED_COUNT - 1)) * i, 255, 255);
        bottomRightLEDs[(i + bottomStepCounter) % BOTTOM_LED_COUNT] = CHSV((255 / (BOTTOM_LED_COUNT - 1)) * i, 255, 255);
      }
      FastLED.show();
      bottomStepCounter++;
      bottomPreviousMillis = currentMillis;
    }

    if (ppmValues[CHANNEL_ADJUST] > 0) {
      int waitTime = map(ppmValues[CHANNEL_ADJUST], 0, 1000, 0, 100);
      delay(waitTime);
    }
    
    ReadSignal();
    SetOperatingMode();
    SetPattern();
  }
}

// Pattern 5 - Dazzling flashing LEDs
void Pattern5() {
  // Start with all LEDs off
  fill_solid(topLeftLEDs, TOP_LED_COUNT, CRGB(0, 0, 0));
  fill_solid(topRightLEDs, TOP_LED_COUNT, CRGB(0, 0, 0));
  fill_solid(bottomLeftLEDs, BOTTOM_LED_COUNT, CRGB(0, 0, 0));
  fill_solid(bottomRightLEDs, BOTTOM_LED_COUNT, CRGB(0, 0, 0));
  FastLED.show();
  
  while (operatingMode == 3 && patternNumber == 5) {
    for (int i = 0; i < TOP_LED_COUNT; i++) {
      // Determine hue
      int hue = random(0, 256);

      // Determine if LED will be on or off - 25% chance of being off
      int rnd = random(0,100);
      int value = 255;
      if (rnd < 25) value = 0;
      
      topLeftLEDs[i] = CHSV(hue, 255, value);
      topRightLEDs[i] = CHSV(hue, 255, value);
    }

    for (int i = 0; i < BOTTOM_LED_COUNT; i++) {
      // Determine hue
      int hue = random(0, 256);

      // Determine if LED will be on or off - 25% chance of being off
      int rnd = random(0,100);
      int value = 255;
      if (rnd < 25) value = 0;
      bottomLeftLEDs[i] = CHSV(hue, 255, value);
      bottomRightLEDs[i] = CHSV(hue, 255, value);
    }

    FastLED.show();
    
    int waitTime = map(ppmValues[CHANNEL_ADJUST], 0, 1000, 20, 60);
    delay(waitTime);

    ReadSignal();
    SetOperatingMode();
    SetPattern();
  }
}


// Pattern 6 - Scrolling Rainbow like pattern 6 but with random sparkle
void Pattern6() {
  unsigned long topPreviousMillis = 0;
  unsigned long bottomPreviousMillis = 0;
  unsigned long topStepCounter = 0;
  unsigned long bottomStepCounter = 0;
  int totalDuration = 1000;  // Define how long it should take to finish the pattern once, in miliseconds
  int topLoopInterval = totalDuration / TOP_LED_COUNT;
  int bottomLoopInterval = totalDuration / BOTTOM_LED_COUNT;

  const int sparkleLedCount = 3;  // Number of LEDs that will randomly sparkle


  while (operatingMode == 3 && patternNumber == 6) {
    unsigned long currentMillis = millis();
    
    if (currentMillis - topPreviousMillis >= topLoopInterval) {
      for (int i = 0; i < TOP_LED_COUNT; i++) {
        topLeftLEDs[(i + topStepCounter) % TOP_LED_COUNT] = CHSV((255 / (TOP_LED_COUNT - 1)) * i, 255, 255);
        topRightLEDs[(i + topStepCounter) % TOP_LED_COUNT] = CHSV((255 / (TOP_LED_COUNT - 1)) * i, 255, 255);
      }

      for (int i = 0; i < sparkleLedCount; i++) {
        int sparkleIndex = random(0, TOP_LED_COUNT);
        topLeftLEDs[sparkleIndex] = COLOR_WHITE();
        sparkleIndex = random(0, TOP_LED_COUNT);
        topRightLEDs[sparkleIndex] = COLOR_WHITE();
      }

      FastLED.show();
      topStepCounter++;
      topPreviousMillis = currentMillis;
    } 

    if (currentMillis - bottomPreviousMillis >= bottomLoopInterval) {
      for (int i = 0; i < BOTTOM_LED_COUNT; i++) {
        bottomLeftLEDs[(i + bottomStepCounter) % BOTTOM_LED_COUNT] = CHSV((255 / (BOTTOM_LED_COUNT - 1)) * i, 255, 255);
        bottomRightLEDs[(i + bottomStepCounter) % BOTTOM_LED_COUNT] = CHSV((255 / (BOTTOM_LED_COUNT - 1)) * i, 255, 255);
      }
      for (int i = 0; i < sparkleLedCount; i++) {
        int sparkleIndex = random(0, BOTTOM_LED_COUNT);
        bottomLeftLEDs[sparkleIndex] = COLOR_WHITE();
        sparkleIndex = random(0, BOTTOM_LED_COUNT);
        bottomRightLEDs[sparkleIndex] = COLOR_WHITE();
      }
      FastLED.show();
      bottomStepCounter++;
      bottomPreviousMillis = currentMillis;
    }

    if (ppmValues[CHANNEL_ADJUST] > 0) {
      int waitTime = map(ppmValues[CHANNEL_ADJUST], 0, 1000, 0, 100);
      delay(waitTime);
    }
    
    ReadSignal();
    SetOperatingMode();
    SetPattern();
  }
}