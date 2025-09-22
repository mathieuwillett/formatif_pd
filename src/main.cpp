#include <Arduino.h>

#include <FastLED.h>

#include <MicroOscSlip.h>

MicroOscSlip<128> monOsc(&Serial);

#define MA_BROCHE_BOUTON 39

#define MA_BROCHE_ANGLE 32

CRGB pixelAtom;

void setup() {
  pinMode( MA_BROCHE_BOUTON , INPUT );
  FastLED.addLeds<WS2812, 27, GRB>(&pixelAtom, 1); 
  Serial.begin(115200);
}


void loop() {
  int maLectureAngle = analogRead(MA_BROCHE_ANGLE);
  int maLectureBouton = digitalRead( MA_BROCHE_BOUTON );
  monOsc.sendInt("/pot" , maLectureAngle);
  monOsc.sendInt("/but" , maLectureBouton);
  delay(50);
  FastLED.show();
  if (maLectureAngle > 2048) {
    pixelAtom = CRGB(0,0,255);
  } else {
    pixelAtom = CRGB(255,246,0);
  }
}
