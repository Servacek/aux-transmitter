/*
  Bluetooth music + call button for ESP32.

  What this does:
  - Advertises itself over Bluetooth
  - Streams music (A2DP) out over I2S to the PCM5102 DAC -> car AUX
  - Exposes a speaker-only A2DP Bluetooth audio device
  - One button:
      - Double press   -> play previous track
      - Single press   -> skip to next track
    - Automatically reconnects to the last phone after a temporary
        out-of-range disconnect.

  Library required (add to platformio.ini):
    lib_deps = https://github.com/pschatzmann/ESP32-A2DP.git

  Wiring (LaskaKit GY-PCM5102 DAC -> ESP32):
    VIN -> 3V3   GND -> GND
    BCK -> GPIO27   LCK -> GPIO25   DIN -> GPIO26
    SCK -> unconnected   FLT -> GND   DEMP -> GND   XSMT -> 3V3

  Wiring (Felicia switch contact -> ESP32):
    One contact -> GPIO4
    Other contact -> GND

*/

#include "Arduino.h"
#include "BluetoothA2DPSink.h"
#include "esp_gap_bt_api.h"

#include "utils.h"

#define BUTTON_PIN 21

#define DOUBLE_PRESS_THRESHOLD 350 // milliseconds

//////////////////////////////////

i2s_pin_config_t i2s_pins = {.bck_io_num   = 25, // BCK pin
                             .ws_io_num    = 27, // LRCK pin
                             .data_out_num = 26, // DIN
                             .data_in_num  = I2S_PIN_NO_CHANGE};

BluetoothA2DPSink a2dp_sink;

volatile bool bufferAudioPlay = false;

// Button debounce state
bool                lastButtonState  = HIGH; // last raw reading
bool                buttonState      = HIGH; // stable debounced state
unsigned long       lastDebounceTime = 0;
const unsigned long debounceDelay    = 50;
unsigned long       lastButtonPress  = 0;

unsigned long       lastDoublePress  = 0;

inline void keep_bluetooth_discoverable() {
    esp_bt_gap_set_scan_mode(ESP_BT_CONNECTABLE, ESP_BT_GENERAL_DISCOVERABLE);
}

void on_connection_state_changed(esp_a2d_connection_state_t state, void* ptr) {
    keep_bluetooth_discoverable();

    switch (state) {
    case ESP_A2D_CONNECTION_STATE_CONNECTING:
        Serial.println("Connecting...");
        bufferPlayFrequency(440, 0.2);
        break;

    case ESP_A2D_CONNECTION_STATE_CONNECTED:
        Serial.print("Device connected! Peer: ");
        Serial.println(a2dp_sink.get_peer_name());

        // Play a beep to confirm connection (optional)
        bufferPlayFrequency(550, 0.2); // Short high beep
        bufferAudioPlay = true;
        break;

    case ESP_A2D_CONNECTION_STATE_DISCONNECTED:
        Serial.println("Device disconnected!");
        break;

    case ESP_A2D_CONNECTION_STATE_DISCONNECTING:
        Serial.println("Disconnecting...");
        break;

    default:
        Serial.printf("Unknown connection state: %d\n", state);
        break;
    }
}

void handleButtonPress() {
    // Handle triple press
    if (lastDoublePress != 0 && (millis() - lastDoublePress) < DOUBLE_PRESS_THRESHOLD) {
        Serial.println("Button: triple press detected, skipping track");
        // Disconnect the currently connected device.
        a2dp_sink.disconnect();
        lastDoublePress = 0; // Reset to avoid quadruple press
        return;
    }

    // Handle double press
    if (lastButtonPress != 0 && (millis() - lastButtonPress) < DOUBLE_PRESS_THRESHOLD) {
        Serial.println("Button: double press detected, playing previous track");
        a2dp_sink.previous();
        a2dp_sink.previous(); // Call twice to ensure it goes back one track
        lastButtonPress = 0;  // Reset to avoid triple press
        lastDoublePress = millis();
        return;
    }

    Serial.println("Button: skipping track");
    a2dp_sink.next();
}

void setup() {
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    keep_bluetooth_discoverable();
    Serial.println("Setting up Bluetooth A2DP sink...");
    a2dp_sink.set_pin_config(i2s_pins);
    // The second argument is the number of reconnect attempts, not a delay.
    a2dp_sink.set_auto_reconnect(true);
    a2dp_sink.set_on_connection_state_changed(on_connection_state_changed);
    if (a2dp_sink.get_volume() < 10) {
        a2dp_sink.set_volume(70); // Set a reasonable default volume (0-127)
    }

    a2dp_sink.start("Kristiánov Peugeot");
    keep_bluetooth_discoverable();

    // Button setup
    lastButtonState = digitalRead(BUTTON_PIN);
    buttonState     = lastButtonState;

    Serial.println("Ready. Pair your phone to 'Kristiánov Peugeot'.");
}

void loop() {
    bool reading = digitalRead(BUTTON_PIN);

    // If the input changed, reset the debounce timer
    if (reading != lastButtonState) {
        lastDebounceTime = millis();
    }

    // After the debounce delay, check if the reading is stable
    if ((millis() - lastDebounceTime) > debounceDelay) {
        // Handle both switch transitions after the reading is stable.
        if (reading != buttonState) { // Switch state changed
            buttonState = reading;
            handleButtonPress();

            lastButtonPress = millis();
        }
    }

    // Update lastButtonState with the current reading (for next loop)
    lastButtonState = reading;

    executeBufferedPlay(a2dp_sink);

    if (bufferAudioPlay) {
        bufferAudioPlay = false;
        a2dp_sink.play();
    }

    if (a2dp_sink.get_connection_state() == ESP_A2D_CONNECTION_STATE_CONNECTED) {
        // If connected, check if the phone is still in range
        if (!a2dp_sink.is_connected()) {
            Serial.println("Phone out of range, attempting to reconnect...");
            a2dp_sink.reconnect();
        }
    }
}
