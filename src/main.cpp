
#include <Arduino.h>
#include <arduino-timer.h>
#include <IRremote.hpp>
#include <WS2812FX.h>

const uint8_t kRecvPin = 26;  

// Adafruit_NeoPixel strip(NEOPIXEL_NUM, PIN_NEOPIXEL, NEO_GRB);
WS2812FX ws2812fx = WS2812FX(NEOPIXEL_NUM, PIN_NEOPIXEL, NEO_GRB);

Timer<1, millis> effectTimer; 
bool runningEffect;

void stopEffects() {
  Serial.println("Ending effects!");
  ws2812fx.setMode(FX_MODE_STATIC);
  ws2812fx.setColor(BLACK);
  runningEffect = false;
}
bool stopEffectTrampoline(void*) {
  stopEffects();
  return false;
}

void startEffects() {
  Serial.println("Starting effects!");
  ws2812fx.setColor(WHITE);
  ws2812fx.setMode(FX_MODE_CHASE_RAINBOW);
  runningEffect = true;
  effectTimer.in(2500, stopEffectTrampoline);
}

void setup() {
  ws2812fx.init();
  ws2812fx.setBrightness(20);
  ws2812fx.setColor(BLACK);

  // Start the receiver and if not 3. parameter specified, take LED_BUILTIN pin from the internal boards definition as default feedback LED
  IrReceiver.begin(kRecvPin, ENABLE_LED_FEEDBACK);

  Serial.begin(115200);
  Serial.println();
  Serial.print("IRrecvDemo is now running and waiting for IR message on Pin ");
  Serial.println(kRecvPin);
  ws2812fx.start();
}

void loop() {
  ws2812fx.service();
  effectTimer.tick();

  if (!runningEffect && IrReceiver.decode()) {
    Serial.println("Decode success!");
    if (IrReceiver.decodedIRData.protocol == MAGIQUEST) {
      Serial.print("Got Magiquest: ");
      Serial.println(IrReceiver.decodedIRData.decodedRawData);
      startEffects();
    } else {
      // Serial.println("*** UNKNOWN IR SIGNAL??? ***");
    }

    IrReceiver.resume();
  }
}
