
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address, 16 columns and 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int buzzerPin = 7;
const int buttonPin = 2;
const int ledPin = 8;

const int TOTAL_ROUNDS = 3;

unsigned long bestTime = 999999;
unsigned long totalTime = 0;

// Wait until the player releases the button
void waitForRelease() {
  while (digitalRead(buttonPin) == LOW) {
    delay(5);
  }
  delay(30);
}

// Play one reaction round
unsigned long playRound(int roundNumber) {

  while (true) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Round ");
    lcd.print(roundNumber);
    lcd.print(" of 3");

    lcd.setCursor(0, 1);
    lcd.print("Wait for light");

    Serial.print("Round ");
    Serial.println(roundNumber);

    // Choose a random waiting time
    unsigned long waitTime = random(2000, 5001);
    unsigned long waitStart = millis();

    bool falseStart = false;

    // Detect an early button press
    while (millis() - waitStart < waitTime) {

      if (digitalRead(buttonPin) == LOW) {
        delay(20);

        if (digitalRead(buttonPin) == LOW) {
          falseStart = true;
          break;
        }
      }
    }

    // Retry if the player pressed too early
    if (falseStart) {

      tone(buzzerPin, 250, 500);
      lcd.clear();
      lcd.print("False start!");
      lcd.setCursor(0, 1);
      lcd.print("Try again");

      Serial.println("False start!");

      waitForRelease();
      delay(800);

      continue;
    }

    // Turn on the LED
    digitalWrite(ledPin, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PRESS NOW!");

    unsigned long startTime = millis();

    // Wait for the player to press the button
    while (digitalRead(buttonPin) == HIGH) {
    }

    // Calculate reaction time
    unsigned long reactionTime = millis() - startTime;

    digitalWrite(ledPin, LOW);
    
    tone(buzzerPin, 1000, 150);
    
    waitForRelease();

    // Display the reaction result
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Reaction time:");

    lcd.setCursor(0, 1);
    lcd.print(reactionTime);
    lcd.print(" ms");

    Serial.print("Reaction time: ");
    Serial.print(reactionTime);
    Serial.println(" ms");

    delay(1800);

    return reactionTime;
  }
}

void setup() {

  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);

  digitalWrite(ledPin, LOW);

  Serial.begin(9600);

  // Initialise LCD
  lcd.init();
  lcd.backlight();

  randomSeed(analogRead(A0));

  lcd.setCursor(0, 0);
  lcd.print("MINI REACTION");
  lcd.setCursor(0, 1);
  lcd.print("CHALLENGE!");

  delay(2000);
}

void loop() {

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Press to start");

  // Wait for start button
  while (digitalRead(buttonPin) == HIGH) {
  }

  waitForRelease();

  totalTime = 0;

  lcd.clear();
  lcd.print("GAME START!");

  delay(1000);

  // Complete three rounds
  for (int round = 1; round <= TOTAL_ROUNDS; round++) {

    unsigned long result = playRound(round);

    totalTime += result;

    // Update personal best
    if (result < bestTime) {
      bestTime = result;
    }
  }

  // Calculate average reaction time
  unsigned long averageTime = totalTime / TOTAL_ROUNDS;

   tone(buzzerPin, 1000, 150);
  // Display final results
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Average: ");
  lcd.print(averageTime);
  lcd.print(" ms");

  lcd.setCursor(0, 1);
  lcd.print("Best: ");
  lcd.print(bestTime);
  lcd.print(" ms");

  Serial.println("GAME FINISHED!");
  Serial.print("Average: ");
  Serial.println(averageTime);
  Serial.print("Best: ");
  Serial.println(bestTime);

  delay(5000);
}
