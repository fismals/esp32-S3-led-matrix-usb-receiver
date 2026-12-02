#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>
#include <Adafruit_NeoPixel.h>
#include <string>
#define MATRIX_PIN 14

Adafruit_NeoMatrix matrix = Adafruit_NeoMatrix(
    8, 8, MATRIX_PIN,
    NEO_MATRIX_TOP + NEO_MATRIX_LEFT +
    NEO_MATRIX_ROWS + NEO_MATRIX_PROGRESSIVE,
    NEO_RGB + NEO_KHZ800
);

struct car_control {
    int throttle = 0;
  };

car_control cc;
char asciivalue;
String input = "";
String message = "";

void setup() {
  // put your setup code here, to run once:
      Serial.begin(230400);
      asciivalue = Serial.read();
      input = "";
      message = "";
      matrix.begin();
      matrix.clear();
      matrix.drawPixel(2, 5, matrix.Color(55, 55, 55));
      matrix.drawPixel(5, 5, matrix.Color(55, 55, 55));
      matrix.drawPixel(0, 4, matrix.Color(55, 55, 55));
      matrix.drawPixel(7, 4, matrix.Color(55, 55, 55));
      matrix.drawPixel(1, 3, matrix.Color(55, 55, 55));
      matrix.drawPixel(6, 3, matrix.Color(55, 55, 55));
      matrix.drawPixel(2, 2, matrix.Color(55, 55, 55));
      matrix.drawPixel(5, 2, matrix.Color(55, 55, 55));
      matrix.drawPixel(3, 2, matrix.Color(55, 55, 55));
      matrix.drawPixel(4, 2, matrix.Color(55, 55, 55));
      matrix.show();
      sleep(1);
      matrix.clear();
      matrix.show();
}

void loop() {
   while (Serial.available() > 0) {
    asciivalue = Serial.read();
      Serial.print("asciivalue: ");
      Serial.println(asciivalue);
      input = asciivalue;
    if (asciivalue == '\n') {
      message.trim();
      input = asciivalue;
      cc.throttle = message.toInt();
    
      Serial.print("message: ");
      Serial.println(message);
      Serial.print("throttle: ");
      Serial.println(cc.throttle);
      message = "";
    }
    else {
      message += input;
    }
    }

  if (cc.throttle > 0) {
    matrix.clear();
    matrix.fillScreen(matrix.Color(0, 100, 0));
    matrix.show();
  }

  if (cc.throttle < 0) {
    matrix.clear();
    matrix.fillScreen(matrix.Color(100, 0, 0));
    matrix.show();
  }

  if (cc.throttle == 0) {
    matrix.clear();
    matrix.show();
  }

String input = "";
String message = "";
}