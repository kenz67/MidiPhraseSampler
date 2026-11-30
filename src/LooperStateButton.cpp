#include <Arduino.h>
#include "LooperStateButton.h"
#include "Debug.h"
#include "StateLed.h"

LooperStateButton::LooperStateButton(
    byte pin, byte channel, byte ccNumber1, byte value1, CRGB& stateLed,
    byte ccNumber2, byte value2, byte longPressccNumber,
    byte longPressValue, unsigned long longPressDurationMs)
    : ButtonControl(pin, channel, ccNumber1, value1, longPressccNumber,
                    longPressValue, longPressDurationMs),
        _channel(channel),
        _ccNumber1(ccNumber1),
        _value1(value1),
        _ccNumber2(ccNumber2),
        _value2(value2),
        _longPressccNumber(longPressccNumber),
        _longPressValue(longPressValue),
        _stateLed(stateLed) {}

void LooperStateButton::init() {
    updateStateLeds();
}

void LooperStateButton::update() {
    ButtonControl::update();
    updateStateLeds();
}

void LooperStateButton::onButtonPress() {
    switch (_state) {
    case LooperStates::Empty:
        sendControlMessage(_ccNumber1, 127);
        _state = LooperStates::Recording;
        break;
    case LooperStates::Recording:
        sendControlMessage(_ccNumber1, 0);
        sendControlMessage(_ccNumber2, 127);
        _state = LooperStates::Playing;
        break;
    case LooperStates::Playing:
        sendControlMessage(_ccNumber2, 0);
        _lastBlinkTime = millis();
        _pausedLedOn = true;
        _state = LooperStates::Paused;
        break;
    case LooperStates::Paused:
        sendControlMessage(_ccNumber2, 127);
        _state = LooperStates::Playing;
        break;
    }

    updateStateLeds();
    Debug::printNameValuePair("\033[32mState set to\033[0m", stateNames[static_cast<int>(_state)]);
}

void LooperStateButton::onLongPress() {
    sendControlMessage(_longPressccNumber, _longPressValue);
    sendControlMessage(_ccNumber1, 0);
    sendControlMessage(_ccNumber2, 0);
    _state = LooperStates::Empty;
    updateStateLeds();
    Debug::printNameValuePair("\033[32mState set to\033[0m", stateNames[static_cast<int>(_state)]);
}

void LooperStateButton::updateStateLeds() {
    if (_state == LooperStates::Paused &&
        millis() - _lastBlinkTime >= 500UL) {
        _lastBlinkTime = millis();
        _pausedLedOn = !_pausedLedOn;
    }
    StateLed::showState(
        _stateLed, _state,
        _state != LooperStates::Paused || _pausedLedOn);
}

void LooperStateButton::sendControlMessage(byte ccNumber, byte value) {
    midiEventPacket_t message = {0x0B, uint8_t(0xB0 | _channel), ccNumber, value};
    sendMidiMsg(message);
}