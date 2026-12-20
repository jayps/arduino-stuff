/**
  Debounced button press.
*/

constexpr uint8_t BUTTON_PIN = 2;
constexpr uint8_t LED_PIN = 8;
bool previousButtonState = HIGH;
bool currentButtonState = HIGH;
bool stableButtonState = HIGH;
unsigned long lastStateChange = 0;
constexpr unsigned long debounceDuration = 30;
bool ledState = false;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
}

void updateStates(unsigned long now) {
  if (currentButtonState != previousButtonState) {
    previousButtonState = currentButtonState;
    lastStateChange = now;
  }
};

unsigned long computeStateChangeTime(unsigned long now) {
  return now - lastStateChange;
};

bool stateHasChanged(unsigned long now) {
  unsigned long stateChangeTime = computeStateChangeTime(now);

  return stateChangeTime >= debounceDuration && currentButtonState != stableButtonState;
};

void loop() {
  unsigned long now = millis();
  currentButtonState = digitalRead(BUTTON_PIN);

  updateStates(now);

  if (stateHasChanged(now)) {
    stableButtonState = currentButtonState;

    /**
    Falling edge detection (HIGH -> LOW)
    Executes once when the button has been held down and has remained stable for 30ms
    */
    if (stableButtonState == LOW) {
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }      
  }
}
