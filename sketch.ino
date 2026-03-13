// Smart Bus Signal System — ESP32 Firmware
// Button → GPIO4 | Green LED → GPIO18 | Red LED → GPIO19

#define BTN_PIN    4
#define GREEN_PIN  18
#define RED_PIN    19

unsigned long pressTime = 0;
bool signalActive = false;

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN,   INPUT_PULLUP);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(RED_PIN,   OUTPUT);

  // Start: RED on, GREEN off
  digitalWrite(RED_PIN,   HIGH);
  digitalWrite(GREEN_PIN, LOW);

  Serial.println("READY — press button to signal");
}

void loop() {
  // Button pressed = LOW (INPUT_PULLUP)
  if (digitalRead(BTN_PIN) == LOW && !signalActive) {
    delay(50); // simple debounce
    if (digitalRead(BTN_PIN) == LOW) {
      signalActive = true;
      pressTime = millis();
      digitalWrite(RED_PIN,   LOW);
      digitalWrite(GREEN_PIN, HIGH);
      Serial.println(">>> SIGNAL ON — Passenger waiting!");
    }
  }

  // Auto reset after 30 seconds
  if (signalActive && millis() - pressTime >= 30000) {
    signalActive = false;
    digitalWrite(GREEN_PIN, LOW);
    digitalWrite(RED_PIN,   HIGH);
    Serial.println(">>> RESET — No passenger.");
  }
}
