#include <FastLED.h>
#include <MidiController.h>
#include "src/LooperStateButton.h"

ButtonBase* buttons[] = {
    //new ButtonNote(13, 0, midiNote[Gb][4]),
    new LooperStateButton(
        13,    //pin
        0,     //channel
        14, 0, //ccNumber1, value1  (Record)
        15, 0, //ccNumber2, value2  (Play/Pause)
        16, 0, //longPressccNumber, longPressValue  (Clear)
        1000,  //longPressDurationMs
        11,    //recordingLedPin
        12     //playingLedPin
    ),
    new ButtonLatch(4, 1, 29),
};

PotentiometerBase* pots[] = {};


#define LED_PIN 2
#define NUM_LEDS 1
#define BRIGHTNESS 60

CRGB leds[NUM_LEDS];

// PotentiometerBase* pots[] = {
//     new Potentiometer(A0, 1, 31, 0),
//};

const short NUM_BUTTONS = sizeof(buttons) / sizeof(buttons[0]);
const short NUM_POTS = sizeof(pots) / sizeof(pots[0]);

void setup() {
    MidiController::setup(buttons, NUM_BUTTONS, pots, NUM_POTS);
    FastLED.addLeds<WS2812, LED_PIN, RGB>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);
}

void loop() {
    MidiController::update(buttons, NUM_BUTTONS, pots, NUM_POTS);
    leds[0] = CRGB::Red;
    FastLED.show();
    Debug::printString("Red LED on");    
    delay(3000);

    leds[0] = CRGB::Green;
    FastLED.show();
    Debug::printString("Green LED on");
    delay(3000);

    leds[0] = CRGB::Blue;
    FastLED.show();
    Debug::printString("Blue LED on");
    delay(3000);

    leds[0] = CRGB::Orange;
    FastLED.show();
    Debug::printString("Orange LED on");
    delay(3000);

    leds[0] = CRGB::Black;
    FastLED.show();
    Debug::printString("Black LED on");
    delay(3000);

    delay(1);
    yield();
}
