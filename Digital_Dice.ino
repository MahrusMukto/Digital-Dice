#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define screenWidth 128
#define screenHeight 64
#define oledAddress 0x3C
#define sensorAddress 0x68

Adafruit_SSD1306 display(screenWidth, screenHeight, &Wire, -1);

int16_t accelX;
int16_t accelY;
int16_t accelZ;

long oldMotion = 0;

bool isRolling = false;

unsigned long shakeTime = 0;
unsigned long animTime = 0;

int animFrame = 0;
int rollAnimation = 1;
int finalRoll = 1;

int shakeLimit = 10000;
int stopDelay = 900;
int buzzerPin = 18;

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  pinMode(buzzerPin, OUTPUT);

  Wire.beginTransmission(sensorAddress);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission();

  if (!display.begin(SSD1306_SWITCHCAPVCC, oledAddress)) {
    while (true);
  }

  randomSeed(analogRead(34));

  display.clearDisplay();
  drawDice(1);
  display.display();
}

void loop() {
  readAccel();

  long newMotion = abs(accelX) + abs(accelY) + abs(accelZ);
  long motionChange = abs(newMotion - oldMotion);
  oldMotion = newMotion;

  if (motionChange > shakeLimit) {
    isRolling = true;
    shakeTime = millis();
  }

  if (isRolling) {
    tone(buzzerPin, 500);

    if (millis() - animTime > 100) {
      animTime = millis();
      animFrame++;

      rollAnimation = random(1, 7);

      display.clearDisplay();
      drawSpin(rollAnimation, animFrame);
      display.display();
    }

    if (millis() - shakeTime > stopDelay) {
      isRolling = false;
      noTone(buzzerPin);

      finalRoll = random(1, 7);

      display.clearDisplay();
      drawDice(finalRoll);
      display.display();

      tone(buzzerPin, 1500);
      delay(200);
      noTone(buzzerPin);
    }
  }
}

void readAccel() {
  Wire.beginTransmission(sensorAddress);
  Wire.write(0x3B);
  Wire.endTransmission(false);

  Wire.requestFrom(sensorAddress, 6);

  accelX = Wire.read() << 8 | Wire.read();
  accelY = Wire.read() << 8 | Wire.read();
  accelZ = Wire.read() << 8 | Wire.read();
}

void drawDice(int diceNum) {
  int diceX = 41;
  int diceY = 17;
  int diceSize = 46;

  display.drawRoundRect(diceX, diceY, diceSize, diceSize, 6, SSD1306_WHITE);
  drawPips(diceNum, diceX, diceY);
}

void drawSpin(int diceNum, int frameNum) {
  int shiftAmount = 0;

  if (frameNum % 4 == 0) shiftAmount = -7;
  if (frameNum % 4 == 1) shiftAmount = 0;
  if (frameNum % 4 == 2) shiftAmount = 7;
  if (frameNum % 4 == 3) shiftAmount = 0;

  int diceX = 41 + shiftAmount;
  int diceY = 17;
  int diceSize = 46;

  display.drawRoundRect(diceX, diceY, diceSize, diceSize, 6, SSD1306_WHITE);
  drawPips(diceNum, diceX, diceY);
}

void drawPips(int diceNum, int diceX, int diceY) {
  int leftX = diceX + 12;
  int middleX = diceX + 23;
  int rightX = diceX + 34;

  int topY = diceY + 12;
  int middleY = diceY + 23;
  int bottomY = diceY + 34;

  if (diceNum == 1) {
    drawPip(middleX, middleY);
  }

  if (diceNum == 2) {
    drawPip(leftX, topY);
    drawPip(rightX, bottomY);
  }

  if (diceNum == 3) {
    drawPip(leftX, topY);
    drawPip(middleX, middleY);
    drawPip(rightX, bottomY);
  }

  if (diceNum == 4) {
    drawPip(leftX, topY);
    drawPip(rightX, topY);
    drawPip(leftX, bottomY);
    drawPip(rightX, bottomY);
  }

  if (diceNum == 5) {
    drawPip(leftX, topY);
    drawPip(rightX, topY);
    drawPip(middleX, middleY);
    drawPip(leftX, bottomY);
    drawPip(rightX, bottomY);
  }

  if (diceNum == 6) {
    drawPip(leftX, topY);
    drawPip(rightX, topY);
    drawPip(leftX, middleY);
    drawPip(rightX, middleY);
    drawPip(leftX, bottomY);
    drawPip(rightX, bottomY);
  }
}

void drawPip(int xPos, int yPos) {
  display.fillCircle(xPos, yPos, 4, SSD1306_WHITE);
}