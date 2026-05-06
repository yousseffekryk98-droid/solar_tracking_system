#include <Servo.h>

// Define the LDR sensor pins
#define LDR1 A0
#define LDR2 A1

#define RED_LED 4
#define BLUE_LED 3

#define RAIN_SENSOR A2 // Changed to analog pin A2 for analog reading

// Define the error value. You can change it as you like
#define error 10

// Define a threshold for low light detection (no light). Adjust this based on your LDR readings in dark conditions.
#define LOW_LIGHT_THRESHOLD 100

// Define a threshold for rain detection (wet condition). Adjust based on your sensor's analog readings when wet/dry.
#define RAIN_THRESHOLD 500 // Example: assuming lower values indicate more water (wet)

// Starting point of the servo motor
int Spoint = 90;

// Create an object for the servo motor
Servo servo;

void setup() {
  // Start serial communication for debugging
  Serial.begin(9600);

  // Include servo motor PWM pin
  servo.attach(11);

  // Set the starting point of the servo
  servo.write(Spoint);
  delay(1000);

  pinMode(RED_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  // No pinMode for analog input (RAIN_SENSOR)
}

void loop() {
  // Get the LDR sensor values
  int Idr1 = analogRead(LDR1);
  int Idr2 = analogRead(LDR2);
  int rain = analogRead(RAIN_SENSOR); // Now reading as analog

  // Print values for debugging
  Serial.print("LDR1 (A0): ");
  Serial.print(Idr1);
  Serial.print(" | LDR2 (A1): ");
  Serial.print(Idr2);
  Serial.print(" | Rain (A2): ");
  Serial.print(rain);
  Serial.print(" | Spoint: ");
  Serial.print(Spoint);

  // Control blue LED based on rain analog value
  if (rain < RAIN_THRESHOLD) { // lower value = wet
    digitalWrite(BLUE_LED, HIGH);
  } else {
    digitalWrite(BLUE_LED, LOW);
  }

  // Control red LED: on if at least one LDR senses light, off if neither does
  if (Idr1 >= LOW_LIGHT_THRESHOLD || Idr2 >= LOW_LIGHT_THRESHOLD) {
    digitalWrite(RED_LED, HIGH);
  } else {
    digitalWrite(RED_LED, LOW);
  }

  // Check if both LDRs are not sensing light
  if (Idr1 < LOW_LIGHT_THRESHOLD && Idr2 < LOW_LIGHT_THRESHOLD) {
    Spoint = 90; // Reset to default position
    Serial.println(" | Low light - Reset to 90");
  } else {
    // Get the difference of these values
    int value1 = abs(Idr1 - Idr2);

    if (value1 <= error) {
      Spoint = 90; // Reset if light is balanced
      Serial.println(" | Balanced - Reset to 90");
    } else {
      if (Idr1 > Idr2) {
        Spoint--; // Move towards LDR1 side
        Serial.println(" | Adjusting left (LDR1 brighter)");
      }
      if (Idr1 < Idr2) {
        Spoint++; // Move towards LDR2 side
        Serial.println(" | Adjusting right (LDR2 brighter)");
      }
    }
  }

  // Constrain Spoint to valid servo range
  Spoint = constrain(Spoint, 0, 180);

  // Write values on the servo motor
  servo.write(Spoint);

  delay(80); // Reduced delay for faster response
}
