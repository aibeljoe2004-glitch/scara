#include <Arduino.h>

// Motor 1
#define STEP1 22
#define DIR1  23
#define EN1   13

// Motor 2
#define STEP2 25
#define DIR2  27
#define EN2   26

String command = "";
bool running = false;

int currentDelay = 800;   // starting slow
int targetDelay  = 600;    // final speed
int accelStep    = 200;     // smaller = smoother


// ===== Function Declarations =====
void rTilt();
void lTilt();
void stopMotors();
void runMotors();
void rotateRight();
void rotateLeft();

void setup() {

  pinMode(STEP1, OUTPUT);
  pinMode(DIR1, OUTPUT);
  pinMode(EN1, OUTPUT);

  pinMode(STEP2, OUTPUT);
  pinMode(DIR2, OUTPUT);
  pinMode(EN2, OUTPUT);

  // Enable drivers
  digitalWrite(EN1, LOW);
  digitalWrite(EN2, LOW);

  Serial.begin(115200);
  Serial.println("Type: rotr or stop");
}

void loop() {

  // Read Serial Command
  if (Serial.available()) {

    command = Serial.readStringUntil('\n');
    command.trim();

    Serial.print("Command received: ");
    Serial.println(command);

    if (command == "1") {
      rTilt();
    }

    else if (command == "2"){
      lTilt();
    }
    
    else if (command == "3"){
      rotateRight();
    }

    else if (command == "4"){
      rotateLeft();
    }

    else if (command == "0") {
      stopMotors();
    }

    else {
      Serial.println("Unknown command");
    }
  }

  // Run motors continuously if enabled
  runMotors();
}

// ================= FUNCTIONS =================

// Start rotating
void rTilt() {

  running = true;

  // Opposite directions
  digitalWrite(DIR1, HIGH);
  digitalWrite(DIR2, LOW);

  Serial.println("Rotating Right");
}

void lTilt(){

  running = true;

  // Opposite directions
  digitalWrite(DIR1, LOW);
  digitalWrite(DIR2, HIGH);

  Serial.println("Rotating Left");
} 

void rotateRight(){

  running = true;

  // Opposite directions
  digitalWrite(DIR1, HIGH);
  digitalWrite(DIR2, HIGH);

  Serial.println("Rotating Right");
}

void rotateLeft(){

  running = true;

  // Opposite directionsl
  digitalWrite(DIR1, LOW);
  digitalWrite(DIR2, LOW);

  Serial.println("Rotating Left");
} 

// Stop motors
void stopMotors() {

  running = false;

   currentDelay = 800;

  Serial.println("Motors Stopped");
}

// Step motors while running
void runMotors() {

  if (!running) return;

  // Acceleration ramp
  if (currentDelay > targetDelay) {
    currentDelay -= accelStep;
  }

  digitalWrite(STEP1, HIGH);
  digitalWrite(STEP2, HIGH);
  delayMicroseconds(currentDelay);

  digitalWrite(STEP1, LOW);
  digitalWrite(STEP2, LOW);
  delayMicroseconds(currentDelay);
}

