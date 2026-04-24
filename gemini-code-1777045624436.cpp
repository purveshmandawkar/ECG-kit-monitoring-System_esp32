/*
 * Project: ESP32 AD8232 Heart Monitor
 * Description: High-resolution ECG signal acquisition using ESP32 ADC1.
 * Author: [Purvesh Mandawkar /https://github.com/purveshmandawkar]
 */

// --- Configuration ---
#define PIN_ECG_OUT   36  // Analog Output from AD8232 (VP)
#define PIN_LEAD_POS  32  // LO+ Lead-off Detection
#define PIN_LEAD_NEG  33  // LO- Lead-off Detection

const int SAMPLING_RATE_HZ = 250;
const int DELAY_MS = 1000 / SAMPLING_RATE_HZ;

void setup() {
  // 115200 is standard for ESP32; avoids buffer overflow
  Serial.begin(115200);

  // Initialize digital inputs for lead detection
  pinMode(PIN_LEAD_POS, INPUT);
  pinMode(PIN_LEAD_NEG, INPUT);

  // ADC Calibration (Optional but recommended for ESP32)
  analogReadResolution(12); // Sets 0-4095 range
}

void loop() {
  // Logic: Check if electrodes are connected to skin
  bool isLeadDisconnected = (digitalRead(PIN_LEAD_POS) == HIGH || digitalRead(PIN_LEAD_NEG) == HIGH);

  if (isLeadDisconnected) {
    // Print a flat baseline to indicate 'No Signal'
    Serial.println(2048); 
  } else {
    // Capture the raw heartbeat signal
    int rawValue = analogRead(PIN_ECG_OUT);
    
    // Output directly to Serial Plotter
    Serial.println(rawValue);
  }

  // Precise timing for 250Hz sampling
  delay(DELAY_MS);
}