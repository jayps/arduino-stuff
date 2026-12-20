uint32_t cycle = 0;

struct Light {
  uint8_t PIN;
  uint32_t DURATION;
  bool on;
  uint32_t lastToggle;
};

Light lights[] = {
  //red
  {
    8,
    500,
    false,
    0
  },
  //blue
  {
    9, 
    600,
    false,
    0
  },
  //green
  {
    10, 
    700,
    false,
    0
  },
  //yellow
  {
    11, 
    800,
    false,
    0
  }
};

void setup() {
  for (Light light : lights) {
    pinMode(light.PIN, OUTPUT);
  }
}

void loop() {
  uint32_t now = millis();

   for (Light& light : lights) {
    if (now - light.lastToggle >= light.DURATION) {
      light.on = !light.on;
      digitalWrite(light.PIN, light.on ? HIGH : LOW);
      light.lastToggle = now;
    }
  }
}
