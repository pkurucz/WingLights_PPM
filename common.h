#ifndef COMMON_H
#define COMMON_H


// Define constants - everything that may need to be changed to port this to a different setup should be here
#define MIN_TIME_BETWEEN_PPM_READS 250  // Minimum time between PPM signal reads in milliseconds

#define RC_INPUT_PIN 15
#define RC_INPUT_CHANNELS 8            // Pulling a PPM output from a Crossfire receiver in 8 channel mode
#define RC_CHANNELS_TO_MONITOR 6         // We will only need to monitor the first 6 channels

#define CHANNEL_THROTTLE 1   // The RC channel that has the motor throttle value
#define CHANNEL_MODE 4       // The RC channel that defines the operating mode
#define CHANNEL_PATTERN 5    // The RC channel that chooses a pattern in pattern mode
#define CHANNEL_ADJUST 6     // The RC channel that adjusts LED parameters in whatever mode is being displayed (color, speed, etc.)

#define LED_TYPE WS2812B
//#define COLOR_ORDER RBG
#define COLOR_ORDER RGB

#define COLOR_RED() CRGB(255, 0, 0)
#define COLOR_GREEN() CRGB(0, 255, 0)
#define COLOR_BLUE() CRGB(0, 0, 255)
#define COLOR_YELLOW() CRGB(255, 255, 0)
#define COLOR_CYAN() CRGB(0, 255, 255)
#define COLOR_MAGENTA() CRGB(255, 0, 255)
#define COLOR_WHITE() CRGB(255, 255, 255)
#define COLOR_BLACK() CRGB(0, 0, 0)
#define COLOR_ORANGE() CRGB(255, 128, 0)
#define COLOR_PINK() CRGB(255, 192, 203)
#define COLOR_PURPLE() CRGB(128, 0, 128)
#define COLOR_TEAL() CRGB(0, 128, 128)
#define COLOR_BROWN() CRGB(128, 64, 0)
#define COLOR_GRAY() CRGB(128, 128, 128)
#define COLOR_LIGHT_GRAY() CRGB(192, 192, 192)
#define COLOR_DARK_GRAY() CRGB(64, 64, 64)
#define COLOR_LIGHT_BLUE() CRGB(128, 128, 255)
#define COLOR_DARK_BLUE() CRGB(0, 0, 128)
#define COLOR_LIGHT_GREEN() CRGB(128, 255, 128)
#define COLOR_DARK_GREEN() CRGB(0, 128, 0)
#define COLOR_LIGHT_RED() CRGB(255, 128, 128)
#define COLOR_DARK_RED() CRGB(128, 0, 0)
#define COLOR_LIGHT_YELLOW() CRGB(255, 255, 128)
#define COLOR_DARK_YELLOW() CRGB(128, 128, 0)


// Blufo Setup:
//   4 Strings:
//      Top Left and Right:  1-x Top, x - x Side marker bottom, x - x Side marker top
//      Bottom Left and Right: 1-x Bottom
#define TOP_LEFT_LED_OUTPUT_PIN 9
#define TOP_RIGHT_LED_OUTPUT_PIN 8
#define BOTTOM_LEFT_LED_OUTPUT_PIN 7
#define BOTTOM_RIGHT_LED_OUTPUT_PIN 6

// First LED is hidden in the fusalage
// Last (TOP_ENDPLATE_LED_COUNT) LEDs are actually mounted on the wingtips/endplate
#define TOP_LED_COUNT 29  
#define TOP_ENDPLATE_LED_COUNT 8

// First LED is hidden in the fusalage
#define BOTTOM_LED_COUNT 14   

#if 0
typedef struct {
  uint8_t gpio;
  uint8_t start_led;
  uint8_t stop_led;
} led_string_t;
#endif


#endif // COMMON_H