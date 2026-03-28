#include <ESP32Servo.h> 

Servo radarServo;  

// --- PINS ---
const int servoPin = 16;  
const int trigPin = 19;
const int echoPin = 21;
const int detectedLED = 23;
const int clearLED = 22;

// Controller
const int switchPin = 15;
const int vrxPin = 2;
const int vryPin = 4;

// --- CALIBRATED SPEEDS ---
int STOP_SPEED = 96; 
int SPIN_CW = 116;       
int SPIN_CCW = 76; 
S
// --- STATES & THRESHOLDS ---
String mode = "auto";
bool lastJoystickButtonState = HIGH; 
const int DETECTION_THRESHOLD = 15; 

// *** TUNE THIS NUMBER ***
int TIME_FOR_360 = 2500; 

void setup() {
  Serial.begin(115200);        
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(detectedLED, OUTPUT); 
  pinMode(clearLED, OUTPUT);
  pinMode(switchPin, INPUT_PULLUP);
  
  // Setup Servo - Only one timer is usually necessary
  ESP32PWM::allocateTimer(0);
  radarServo.setPeriodHertz(50); 
  radarServo.attach(servoPin, 500, 2400);      
  
  Serial.println("System Armed. Commencing Active Scan...");
  delay(2000); 
}

void checkJoystickButton() {
  bool currentButtonState = digitalRead(switchPin);
  if (lastJoystickButtonState == HIGH && currentButtonState == LOW) {
    delay(50); // Debounce
    if (mode == "auto") {
      mode = "manual";
      Serial.println("\n*** OVERRIDE ENGAGED: MANUAL MODE ***");
      radarServo.write(STOP_SPEED); 
      digitalWrite(clearLED, HIGH);
      digitalWrite(detectedLED, LOW);
    } else {
      mode = "auto";
      Serial.println("\n*** RESUMING PATROL: AUTO MODE ***");
    }
  }
  lastJoystickButtonState = currentButtonState;
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
}

void sweepAndScan(int speed, int duration) {
  radarServo.write(speed); 
  long elapsedSweepTime = 0; 
  long lastLoopTime = millis(); 
  long lastFlashTime = 0;
  int flashInterval = 100; 
  bool isRedLedOn = false; 
  
  while (elapsedSweepTime < duration) {
    checkJoystickButton();
    if (mode == "manual") return; // Exit immediately if button pressed
    
    long now = millis();
    long deltaTime = now - lastLoopTime;
    lastLoopTime = now;
    
    int currentDistance = getDistance();

    // Data for Radar Visualizer
    float angleEstimate = ((float)elapsedSweepTime / TIME_FOR_360) * 180.0;
    if (speed == SPIN_CCW) angleEstimate = 180.0 - angleEstimate;
    Serial.print((int)angleEstimate);
    Serial.print(",");
    Serial.println(currentDistance);

    if (currentDistance > 0 && currentDistance <= DETECTION_THRESHOLD) {
      radarServo.write(STOP_SPEED);
      if (millis() - lastFlashTime >= flashInterval) {
        lastFlashTime = millis();         
        isRedLedOn = !isRedLedOn;         
        digitalWrite(detectedLED, isRedLedOn); 
      }
      digitalWrite(clearLED, LOW); 
    } else {
      radarServo.write(speed);
      digitalWrite(detectedLED, LOW); 
      isRedLedOn = false;
      digitalWrite(clearLED, HIGH); 
      elapsedSweepTime += deltaTime;
    }
    delay(50); 
  }
  radarServo.write(STOP_SPEED);
}

void handleManualMode() {
  int xValue = analogRead(vrxPin); 
  if (xValue > 3000) {
    radarServo.write(SPIN_CW);
  } else if (xValue < 1000) {
    radarServo.write(SPIN_CCW);
  } else {
    radarServo.write(STOP_SPEED);
  }
  delay(50); 
}

void loop() {
  checkJoystickButton();
  if (mode.equals("auto")){
    sweepAndScan(SPIN_CW, TIME_FOR_360); 
    if (mode == "auto") {
      delay(500); // Brief pause before reversing
      sweepAndScan(SPIN_CCW, TIME_FOR_360);  
      delay(500);
    }
  } else {
    handleManualMode();
  }
}