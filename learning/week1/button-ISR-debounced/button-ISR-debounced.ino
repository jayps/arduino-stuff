/**
  Hardware interrupt (ISR) button press.
*/

constexpr uint8_t BUTTON_PIN = 2;
constexpr uint8_t LED_PIN = 8;
bool ledState = false;

// button state 
volatile bool currentButtonState = HIGH;
bool stableButtonState = HIGH;

// change tracking
volatile unsigned long lastStateChange = 0;
constexpr unsigned long debounceDuration = 30;


void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonChanged, CHANGE);
}

void onButtonChanged () {
  // variables used in here should be volatile so that they
  // are not optimized by the compiler
  // because they can change outside of normal loop execution
  lastStateChange = millis();
  currentButtonState = digitalRead(BUTTON_PIN);
}

void loop() {
  /**
  Consume variables from the ISR. 
  Only consume what is truly necessary during the noInterrupts -> interrupts lines because millis stops advancing while this is active.
  We don't need to clear them back to default values because these are consumed and not persisted. 
  If we were queueing events, we would clear them so that we could know another event is pending.
  */
  noInterrupts();
  const uint8_t current = currentButtonState;
  const unsigned long lastTransition = lastStateChange;
  interrupts();
  
  const unsigned long now = millis();
  
  // how long since the last button change event?
  const unsigned long elapsed = now - lastTransition;
  
  // Has the debounce duration elapsed?
  const bool debounceDurationElapsed = elapsed >= debounceDuration;

  // has the button state changed from the stable state?
  const bool buttonStateHasChanged = current != stableButtonState;

  // is there a button transition that has been stable long enough?
  if (debounceDurationElapsed && buttonStateHasChanged) {
    // set the new stable state
    stableButtonState = current;

    // falling edge detection for the button
    if (stableButtonState == LOW) {
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }
  }
}
