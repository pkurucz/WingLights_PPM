// Using the FastLED library to control LEDs
#include<FastLED.h>

#include "common.h"



// Global variables for reading / storing the PPM signal, operaing mode, and which pattern we are in
unsigned long int currentRead, lastRead, lastValidSignal;
int ppmValues[RC_INPUT_CHANNELS + 1];
byte operatingMode, patternNumber;

// Declare the objects that define the two LED arrays that'll be addressed
CRGB topLeftLEDs[TOP_LED_COUNT];
CRGB topRightLEDs[TOP_LED_COUNT];
CRGB bottomLeftLEDs[BOTTOM_LED_COUNT];
CRGB bottomRightLEDs[BOTTOM_LED_COUNT];
  

void setup() {
  // Initialize PPM input pin
  pinMode(RC_INPUT_PIN, INPUT_PULLUP);

  // Initialize serial communication for debugging
  Serial.begin(115200);

  // Display the build version and date
  Serial.print("WingLights Build version: ");
  Serial.println(__DATE__ " " __TIME__);

  // Initialize FastLED
  FastLED.addLeds<LED_TYPE, TOP_LEFT_LED_OUTPUT_PIN, COLOR_ORDER>(topLeftLEDs, TOP_LED_COUNT);
  FastLED.addLeds<LED_TYPE, TOP_RIGHT_LED_OUTPUT_PIN, COLOR_ORDER>(topRightLEDs, TOP_LED_COUNT);
  FastLED.addLeds<LED_TYPE, BOTTOM_LEFT_LED_OUTPUT_PIN, COLOR_ORDER>(bottomLeftLEDs, BOTTOM_LED_COUNT);
  FastLED.addLeds<LED_TYPE, BOTTOM_RIGHT_LED_OUTPUT_PIN, COLOR_ORDER>(bottomRightLEDs, BOTTOM_LED_COUNT);

  // Initialize random number generator seed using analog noise
  randomSeed(analogRead(0));

  // Start with all LEDs off
  fill_solid(topLeftLEDs, TOP_LED_COUNT, COLOR_BLACK());
  fill_solid(topRightLEDs, TOP_LED_COUNT, COLOR_BLACK());
  fill_solid(bottomLeftLEDs, BOTTOM_LED_COUNT, COLOR_BLACK());
  fill_solid(bottomRightLEDs, BOTTOM_LED_COUNT, COLOR_BLACK());
  FastLED.show();

  // Stay in a loop until we see a valid signal and flash a red LED while we wait
  while (!ValidSignal()) {
    Serial.println("Waiting for valid PPM signal...");

    topLeftLEDs[0] = COLOR_RED();
    topRightLEDs[0] = COLOR_RED();
    bottomLeftLEDs[0] = COLOR_RED();
    bottomRightLEDs[0] = COLOR_RED();
    FastLED.show();
    delay(100);
    topLeftLEDs[0] = COLOR_BLACK();
    topRightLEDs[0] = COLOR_BLACK();
    bottomLeftLEDs[0] = COLOR_BLACK();
    bottomRightLEDs[0] = COLOR_BLACK();
    FastLED.show();
    
    ReadSignal();
  }

  // If we made it this far we know we have a valid signal and we're ready to start normal operation. Set operating mode.
  SetOperatingMode();
}

 // Operating mode 2 - LOS mode, top LEDs red, bottom LEDs blue, endplate LEDs green
void Pattern_LOS_mode() {
      // Handle the fact that the last TOP_ENDPLATE_LED_COUNT LEDs in topLEDs are actually on the wing endplates
    for (int i = 0; i < TOP_LED_COUNT; i++) {
      if (i < TOP_LED_COUNT - TOP_ENDPLATE_LED_COUNT) {
        topLeftLEDs[i] = COLOR_RED();
      } else {
        topLeftLEDs[i] = COLOR_GREEN();
      }
    }
    for (int i = 0; i < TOP_LED_COUNT; i++) {
      if (i < TOP_LED_COUNT - TOP_ENDPLATE_LED_COUNT) {
        topRightLEDs[i] = COLOR_RED();
      } else {
        topRightLEDs[i] = COLOR_GREEN();
      }
    }
    
    fill_solid(bottomLeftLEDs, BOTTOM_LED_COUNT, COLOR_BLUE());
    fill_solid(bottomRightLEDs, BOTTOM_LED_COUNT, COLOR_BLUE());
}

void loop() {
  // Operating mode 0 - Lost signal, flash all LEDs red to aid recovery and conserve battery
  if (operatingMode == 0) {
    fill_solid(topLeftLEDs, TOP_LED_COUNT, COLOR_RED());
    fill_solid(topRightLEDs, TOP_LED_COUNT, COLOR_RED());
    fill_solid(bottomLeftLEDs, BOTTOM_LED_COUNT, COLOR_RED());
    fill_solid(bottomRightLEDs, BOTTOM_LED_COUNT, COLOR_RED());
    FastLED.show();
    delay(250);
    fill_solid(topLeftLEDs, TOP_LED_COUNT, COLOR_BLACK());
    fill_solid(topRightLEDs, TOP_LED_COUNT, COLOR_BLACK());
    fill_solid(bottomLeftLEDs, BOTTOM_LED_COUNT, COLOR_BLACK());
    fill_solid(bottomRightLEDs, BOTTOM_LED_COUNT, COLOR_BLACK());
    FastLED.show();
    delay(500);
  }

  // Operating mode 1 - All LEDs off
  if (operatingMode == 1) {
    fill_solid(topLeftLEDs, TOP_LED_COUNT, COLOR_BLACK());
    fill_solid(topRightLEDs, TOP_LED_COUNT, COLOR_BLACK());
    fill_solid(bottomLeftLEDs, BOTTOM_LED_COUNT, COLOR_BLACK());
    fill_solid(bottomRightLEDs, BOTTOM_LED_COUNT, COLOR_BLACK());
    FastLED.show();
  }

  // Operating mode 2 - LOS mode, top LEDs red, bottom LEDs blue, endplate LEDs green
  if (operatingMode == 2) {
    Pattern_LOS_mode();
    FastLED.show();
  }

  // Operating Mode 3 - Patterns
  if (operatingMode == 3) {
    SetPattern();
    switch (patternNumber) {
      case 1: Pattern1(); break;
      case 2: Pattern2(); break;
      case 3: Pattern3(); break;
      case 4: Pattern4(); break;
      case 5: Pattern5(); break;
      case 6: Pattern6(); break;
      default:
        Serial.print("Unknown pattern number: ");
        Serial.println(patternNumber);
        Pattern3();
        break;
    }

  }
  
  ReadSignal();
  SetOperatingMode();
}
