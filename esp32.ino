// =======================================================
// STANDARD ESP32 - SILENT CONTINUOUS 6-TAP VALIDATION
// =======================================================

const int VIBRATION_PIN = 27;   
const int TRIGGER_OUT_PIN = 26; 

int tapCount = 0;
unsigned long lastTapTime = 0;
const unsigned long TAP_DEBOUNCE = 150;       // Minimum time (ms) to separate rapid spikes
const unsigned long MAX_TAP_INTERVAL = 1500;  // Maximum allowed time (ms) BETWEEN taps for it to be continuous
const unsigned long SYSTEM_COOLDOWN = 5000;   // Cooldown after triggering camera

unsigned long lastTriggerTime = 0;
bool isCooldown = false;

void setup() {
  Serial.begin(115200);
  pinMode(VIBRATION_PIN, INPUT);
  pinMode(TRIGGER_OUT_PIN, OUTPUT);
  digitalWrite(TRIGGER_OUT_PIN, LOW);
  Serial.println("System Active. Standing by for continuous 6-tap event...");
}

void loop() {
  int sensorState = digitalRead(VIBRATION_PIN);
  unsigned long currentTime = millis();

  // Reset the system cooldown tracking
  if (isCooldown && (currentTime - lastTriggerTime >= SYSTEM_COOLDOWN)) {
    isCooldown = false;
    tapCount = 0;
    Serial.println("Monitoring resumed. Ready for next sequence.");
  }

  // If a tap is detected (and we aren't in global cooldown)
  if (sensorState == HIGH && !isCooldown) { 
    
    // Check if this tap is separated enough from the previous spike to avoid mechanical bounce noise
    if (currentTime - lastTapTime >= TAP_DEBOUNCE) {
      
      // Enforce continuity: If a gap between taps is too long, reset count
      if (tapCount > 0 && (currentTime - lastTapTime > MAX_TAP_INTERVAL)) {
        tapCount = 0; 
      }
      
      tapCount++;
      lastTapTime = currentTime;
      
      delay(100); // Small pause to ride out the rest of the physical vibration wave
    }
  }

  // Background safety reset if the sequence stalls out before reaching 6
  if (tapCount > 0 && tapCount < 6 && (currentTime - lastTapTime > MAX_TAP_INTERVAL)) {
    tapCount = 0;
  }

  // Trigger phase: Only fires when exactly 6 continuous taps are reached
  if (tapCount >= 6 && !isCooldown) {
    Serial.println("\n🚀 [MATCH] 6 continuous taps detected! Firing ESP32-CAM...");
    
    digitalWrite(TRIGGER_OUT_PIN, HIGH); // Signal ESP32-CAM
    delay(800);                          // Give CAM time to read it
    digitalWrite(TRIGGER_OUT_PIN, LOW);  
    
    lastTriggerTime = currentTime;       // Mark cooldown start time
    isCooldown = true;
    tapCount = 0;                        // Clear count
    Serial.println("🔒 Cooldown active for 5 seconds to prevent spam...");
  }
}