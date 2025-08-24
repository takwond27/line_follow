#include <TM1637Display.h>

// Motor Pins
#define LM1 4
#define LM2 5
#define RM1 2
#define RM2 3
#define ENA 9
#define ENB 10

// IR Sensor Pins
#define irLeft A0
#define irCenter A1
#define irRight A2

// LED & Display Pins
#define GREEN_LED 6
#define CLK 7
#define DIO 8

TM1637Display display(CLK, DIO);

// Motor speed (0-255)
int motorSpeed = 160;

void setup() {
  pinMode(LM1, OUTPUT); pinMode(LM2, OUTPUT);
  pinMode(RM1, OUTPUT); pinMode(RM2, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  pinMode(irLeft, INPUT);
  pinMode(irCenter, INPUT);
  pinMode(irRight, INPUT);

  pinMode(GREEN_LED, OUTPUT);

  Serial.begin(9600);
  display.setBrightness(7);
  display.showNumberDec(3, true); // Slot number display
  digitalWrite(GREEN_LED, HIGH); // LED ON at entry
  delay(2000);
}

void loop() {
  lineFollow();

  if (slotReached()) {
    reverseBot();
    delay(2000);
    stopBot();

    // Countdown 10 to 0
    for (int i = 10; i >= 0; i--) {
      display.showNumberDec(i, true);
      delay(1000);
    }

    exitPath();
    digitalWrite(GREEN_LED, LOW);
    while (1); // End loop
  }
}

// ================= Helper Functions ===================

void forward() {
  digitalWrite(LM1, HIGH); digitalWrite(LM2, LOW);
  digitalWrite(RM1, HIGH); digitalWrite(RM2, LOW);
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

void reverseBot() {
  digitalWrite(LM1, LOW); digitalWrite(LM2, HIGH);
  digitalWrite(RM1, LOW); digitalWrite(RM2, HIGH);
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

void stopBot() {
  digitalWrite(LM1, LOW); digitalWrite(LM2, LOW);
  digitalWrite(RM1, LOW); digitalWrite(RM2, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void turnLeft() {
  digitalWrite(LM1, LOW); digitalWrite(LM2, LOW);
  digitalWrite(RM1, HIGH); digitalWrite(RM2, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, motorSpeed);
}

void turnRight() {
  digitalWrite(LM1, HIGH); digitalWrite(LM2, LOW);
  digitalWrite(RM1, LOW); digitalWrite(RM2, LOW);
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, 0);
}

void lineFollow() {
  int left = digitalRead(irLeft);
  int center = digitalRead(irCenter);
  int right = digitalRead(irRight);

  if (center == LOW && left == HIGH && right == HIGH) forward();
  else if (left == LOW) turnLeft();
  else if (right == LOW) turnRight();
  else stopBot();
}

bool slotReached() {
  int l = digitalRead(irLeft);
  int c = digitalRead(irCenter);
  int r = digitalRead(irRight);

  if (l == LOW && c == LOW && r == LOW) {
    delay(200); // Debounce
    return true;
  }
  return false;
}

void exitPath() {
  forward();
  delay(3000);
  stopBot();
}
