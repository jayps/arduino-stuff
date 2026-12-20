/**
  Hardware interrupt (ISR) button press.
*/

constexpr uint8_t BUTTON_PIN = 2;
constexpr uint8_t LED_PIN = 8;
bool ledState = false;
volatile bool buttonPressed = false;

void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonPressed, CHANGE);
}

void onButtonPressed () {
  buttonPressed = true;
}

void loop() {
  noInterrupts();
  const bool pressed = buttonPressed;
  buttonPressed = false;
  interrupts();

  if (pressed) {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
}
