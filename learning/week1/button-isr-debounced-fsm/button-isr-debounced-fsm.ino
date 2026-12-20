/**
  Hardware interrupt (ISR) button press.
*/

enum class OperatingMode {
  OFF,
  ON,
  BLINK_SLOW,
  BLINK_FAST
};

constexpr uint8_t BUTTON_PIN = 2;
constexpr uint8_t LED_PIN = 8;
bool ledState = false;
OperatingMode operatingMode = OperatingMode::OFF;

// button state 
volatile bool currentButtonState = HIGH;
bool stableButtonState = HIGH;

// change tracking
volatile unsigned long lastStateChange = 0;
constexpr unsigned long debounceDuration = 30;

// Blink timing
unsigned long lastBlinkChange = 0;


void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonChanged, CHANGE);
}

void onButtonChanged () {
  lastStateChange = millis();
  currentButtonState = digitalRead(BUTTON_PIN);
}

void setLedState(bool state) {
  if (ledState == state) {
    return;
  }

  ledState = state;
  digitalWrite(LED_PIN, ledState);
}

void blink(unsigned long now) {
  const unsigned int blinkInterval = operatingMode == OperatingMode::BLINK_FAST ? 100 : 500;
  if (now - lastBlinkChange >= blinkInterval) {
    lastBlinkChange = now;
    setLedState(!ledState);
  }
}

void loop() {
  noInterrupts();
  const uint8_t current = currentButtonState;
  const unsigned long lastTransition = lastStateChange;
  const unsigned long now = millis();
  interrupts();  
  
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
      // change the operating mode
      switch(operatingMode) {
        case OperatingMode::OFF:
          operatingMode = OperatingMode::ON;
          break;
        case OperatingMode::ON:
          lastBlinkChange = now;
          operatingMode = OperatingMode::BLINK_SLOW;
          break;
        case OperatingMode::BLINK_SLOW:
          lastBlinkChange = now;
          operatingMode = OperatingMode::BLINK_FAST;
          break;
        case OperatingMode::BLINK_FAST:
          operatingMode = OperatingMode::OFF;
          break;
        default:
          operatingMode = OperatingMode::OFF;
          break;
      }
    }
  }

  switch(operatingMode) {
    case OperatingMode::OFF:
      setLedState(LOW);
      break;
    case OperatingMode::ON:
      setLedState(HIGH);
      break;
    case OperatingMode::BLINK_SLOW:
    case OperatingMode::BLINK_FAST:
      blink(now);
      break;
    default:
      operatingMode = OperatingMode::OFF;
      break;
  }
}
