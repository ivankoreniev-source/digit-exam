const byte OUTPUT_PIN = 9;
const byte INPUT_PIN = 2;
const unsigned int GENERATOR_HZ = 12500;

const unsigned long MICROSECONDS_PER_SECOND = 1000000UL;
const unsigned long SAMPLE_INTERVAL_US = MICROSECONDS_PER_SECOND;
const unsigned long SERIAL_BAUD = 115200;

volatile unsigned long pulseCount = 0;
unsigned long previousCount = 0;
unsigned long previousTimeUs = 0;

void countPulse() {
  ++pulseCount;
}

unsigned long readPulseCount() {
  noInterrupts();
  unsigned long count = pulseCount;
  interrupts();
  return count;
}

float calculateFrequency(unsigned long pulses, unsigned long elapsedUs) {
  return float(pulses) * MICROSECONDS_PER_SECOND / elapsedUs;
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  tone(OUTPUT_PIN, GENERATOR_HZ);
  previousTimeUs = micros();
  attachInterrupt(digitalPinToInterrupt(INPUT_PIN), countPulse, RISING);
}

void loop() {
  unsigned long nowUs = micros();
  unsigned long elapsedUs = nowUs - previousTimeUs;
  if (elapsedUs < SAMPLE_INTERVAL_US) {
    return;
  }

  unsigned long currentCount = readPulseCount();
  unsigned long pulses = currentCount - previousCount;
  previousCount = currentCount;
  previousTimeUs = nowUs;

  Serial.print("Frequency_Hz:");
  Serial.println(calculateFrequency(pulses, elapsedUs));
}
