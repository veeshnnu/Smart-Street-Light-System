// Smart Street Light System Using STM32 Blue Pill
// Board: STM32F103C8T6
//
// Improved version:
//  - Hysteresis (separate ON/OFF thresholds) so the lights do not
//    flicker when the light level is near the threshold at dusk/dawn.
//  - Averaging of LDR readings to ignore single noisy ADC samples.
//  - INPUT_ANALOG pin mode for the LDR pin.
//  - State-change messages only, instead of printing every loop.

const int LDR_PIN = PA0;

const int LED1 = PA1;
const int LED2 = PA2;
const int LED3 = PA3;

// Hysteresis thresholds (12-bit ADC: 0-4095)
// Lights turn ON when it gets darker than ON_THRESHOLD,
// and turn OFF only when it gets brighter than OFF_THRESHOLD.
// Adjust after checking actual LDR readings in the Serial Monitor.
// Note: whether darkness gives a low or high value depends on how
// the LDR and its resistor are wired.
const int ON_THRESHOLD = 1800;
const int OFF_THRESHOLD = 2200;

const int SAMPLES = 10;          // readings averaged per measurement
bool lightsOn = false;

int readLightLevel()
{
  long total = 0;
  for (int i = 0; i < SAMPLES; i++)
  {
    total += analogRead(LDR_PIN);
    delay(5);
  }
  return total / SAMPLES;
}

void setLights(bool on)
{
  digitalWrite(LED1, on ? HIGH : LOW);
  digitalWrite(LED2, on ? HIGH : LOW);
  digitalWrite(LED3, on ? HIGH : LOW);
}

void setup()
{
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  pinMode(LDR_PIN, INPUT_ANALOG);

  Serial.begin(9600);

  // STM32 ADC resolution
  analogReadResolution(12);

  setLights(false);
}

void loop()
{
  int lightValue = readLightLevel();

  Serial.print("LDR Value: ");
  Serial.print(lightValue);
  Serial.print(" | Lights: ");
  Serial.println(lightsOn ? "ON" : "OFF");

  if (!lightsOn && lightValue < ON_THRESHOLD)
  {
    // Darkness detected: turn ON all street lights
    lightsOn = true;
    setLights(true);
    Serial.println("Night detected - Street Lights ON");
  }
  else if (lightsOn && lightValue > OFF_THRESHOLD)
  {
    // Daylight detected: turn OFF all street lights
    lightsOn = false;
    setLights(false);
    Serial.println("Day detected - Street Lights OFF");
  }

  delay(500);
}
