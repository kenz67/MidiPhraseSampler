#include "StateLed.h"

void StateLed::showState(CRGB& led, LooperStates state, bool on) {
    const CRGB color = on ? StateLedColors::forState(state) : CRGB::Black;
    if (led != color) {
        led = color;
        FastLED.show();
    }
}
