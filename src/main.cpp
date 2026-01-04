#include <Adafruit_ZeroDMA.h>
#include <Arduino.h>
#include <WS2812FX.h>

#include <IRremote.hpp>

// Create a ButtonModule instance with pin 5 and rising edge detection
#define SERIAL_DEVICE Serial

const uint8_t kButtonPin = 4;
const uint8_t kLedPin = 26;
const uint8_t kLedCount = 10;
const uint8_t kRecvPin = 26;  

WS2812FX ws2812fx = WS2812FX(kLedCount, kLedPin, NEO_GRB + NEO_KHZ800);
uint32_t color = BLACK;

void setup() {
  ws2812fx.init();
  ws2812fx.setBrightness(255);

  // Start the receiver and if not 3. parameter specified, take LED_BUILTIN pin from the internal boards definition as default feedback LED
  IrReceiver.begin(kRecvPin, ENABLE_LED_FEEDBACK);

  SERIAL_DEVICE.begin(115200);
  while (!SERIAL_DEVICE)  // Wait for the serial connection to be establised.
    delay(50);
  SERIAL_DEVICE.println();
  SERIAL_DEVICE.print("IRrecvDemo is now running and waiting for IR message on Pin ");
  SERIAL_DEVICE.println(kRecvPin);

  ws2812fx.start();
}

void loop() {
  ws2812fx.setColor(color);
  ws2812fx.service();

  if (IrReceiver.decode()) {
    Serial.println("Decode success!");
    if (IrReceiver.decodedIRData.protocol == MAGIQUEST) {
      Serial.print("Got Magiquest: ");
      Serial.println(IrReceiver.decodedIRData.decodedRawData);
    } else {
      // Serial.println("*** UNKNOWN IR SIGNAL??? ***");
    }
    
    IrReceiver.resume();
  }
}
