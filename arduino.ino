// --- CONFIGURATION ---
#define HOLDING_MODE true  
int holdingSpeedStandard = 32;
int holdingSpeedFloor4 = 40;

// --- DOOR SETTINGS ---
int doorSpeed = 200;               
int doorStayOpenTime = 3500;       
unsigned long doorTimeout = 2000;      // ⏱️ Max time before giving up
unsigned long doorDebounceTime = 55;   // 🛡️ Switch must be stable for 55ms

// --- MATRIX 1: TRAVEL SPEEDS ---
int tripSpeeds[4][4] = {
  { 0,   150, 150, 160 },
  { 25,  0,   150, 154 },
  { 25,  25,  0,   165 },
  { 25,  25,  25,  0   }
};

// --- MATRIX 2: TUG PWM ---
int tugPWM[4][4] = {
  { 0, 130, 125, 75 },
  { 0, 0,   135, 75 },
  { 0, 145, 0,   83 },
  { 0, 150, 150, 0  }
};

// --- MATRIX 3: TUG TIME ---
int tugTime[4][4] = {
  { 0, 150, 175, 500 },
  { 0, 0,   175, 500 },
  { 0, 200, 0,   500 },
  { 0, 320, 400, 0   }
};

// --- PIN DEFINITIONS ---
#define IN1 7
#define IN2 8
#define ENA 9
#define DOOR_IN1 11
#define DOOR_IN2 12
#define DOOR_ENA 10

const int LIMIT_PINS[4]  = {2, 3, 4, 5}; 
const int BUTTON_PINS[4] = {A0, A1, A2, A3};

#define DOOR_CLOSED_LIMIT A5
#define DOOR_OPEN_LIMIT   A4

// --- DISPLAY ---
#define CLOCK_PIN 13  
#define DATA_PIN  0   
#define LATCH_PIN 6   

const int NUM[5] = {202, 249, 164, 176, 153};

// --- GLOBAL STATE ---
int currentFloor = 1;
int targetFloor = 0;
int startFloor  = 0;

bool moving = false;
bool showTarget = false;   

bool passedSwitch[4] = {false, false, false, false};
unsigned long lastDisplayRefresh = 0;

// ===================== SETUP =====================
void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(ENA, OUTPUT);
  pinMode(DOOR_IN1, OUTPUT); pinMode(DOOR_IN2, OUTPUT); pinMode(DOOR_ENA, OUTPUT);

  pinMode(DOOR_OPEN_LIMIT, INPUT_PULLUP);
  pinMode(DOOR_CLOSED_LIMIT, INPUT_PULLUP);

  for (int i = 0; i < 4; i++) {
    pinMode(LIMIT_PINS[i], INPUT_PULLUP);
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }

  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(DATA_PIN, OUTPUT);

  stopMotor();

  for (int i = 0; i < 4; i++) {
    if (digitalRead(LIMIT_PINS[i]) == LOW) {
      currentFloor = i + 1;
      break;
    }
  }

  updateDisplay(currentFloor);
}

// ===================== LOOP =====================
void loop() {
  if (!moving) {
    for (int i = 0; i < 4; i++) {
      if (digitalRead(BUTTON_PINS[i]) == LOW) {
        startFloor = currentFloor;
        targetFloor = i + 1;
        showTarget = true;   

        if (targetFloor == currentFloor) {
          operateDoors();
          showTarget = false;
        } else {
          startMoving();
        }
        delay(250);
        break;
      }
    }
  }

  if (moving) {
    if (digitalRead(LIMIT_PINS[targetFloor - 1]) == LOW) {
      handleArrival();
    }
    else {
      for (int i = 0; i < 4; i++) {
        if (digitalRead(LIMIT_PINS[i]) == LOW && !passedSwitch[i]) {
          passedSwitch[i] = true;
          currentFloor = i + 1;
          analogWrite(ENA, tripSpeeds[startFloor-1][targetFloor-1]);
        }
        if (digitalRead(LIMIT_PINS[i]) == HIGH) {
          passedSwitch[i] = false;
        }
      }
    }
  }

  if (millis() - lastDisplayRefresh > 15) {
    if (showTarget) updateDisplay(targetFloor);
    else updateDisplay(currentFloor);
    lastDisplayRefresh = millis();
  }
}

// ===================== ARRIVAL =====================
void handleArrival() {
  int sIdx = startFloor - 1;
  int tIdx = targetFloor - 1;

  if (targetFloor == 1) {
    stopMotor();
  } else {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, tugPWM[sIdx][tIdx]);
    delay(tugTime[sIdx][tIdx]);

    int hold = (targetFloor == 4) ? holdingSpeedFloor4 : holdingSpeedStandard;
    analogWrite(ENA, hold);
  }

  currentFloor = targetFloor;
  moving = false;
  showTarget = false;   
  delay(500);
  operateDoors();
}

// ===================== DOORS WITH DEBOUNCE =====================
void operateDoors() {
  if (currentFloor != 1) {
    int hold = (currentFloor == 4) ? holdingSpeedFloor4 : holdingSpeedStandard;
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    analogWrite(ENA, hold);
  }

  // --- OPENING ---
  digitalWrite(DOOR_IN1, HIGH); digitalWrite(DOOR_IN2, LOW);
  analogWrite(DOOR_ENA, doorSpeed);
  delay(400); // Kick-start delay to clear current switch
  waitForDoorLimit(DOOR_OPEN_LIMIT);
  stopDoor();

  delay(doorStayOpenTime);

  // --- CLOSING ---
  digitalWrite(DOOR_IN1, LOW); digitalWrite(DOOR_IN2, HIGH);
  analogWrite(DOOR_ENA, doorSpeed);
  delay(400); 
  waitForDoorLimit(DOOR_CLOSED_LIMIT);
  stopDoor();
}

// 🛡️ DEBOUNCE HELPER FUNCTION
void waitForDoorLimit(int limitPin) {
  unsigned long doorStartTime = millis();
  unsigned long lastLowTime = 0;
  bool switchIsStable = false;

  while (!switchIsStable && (millis() - doorStartTime < doorTimeout)) {
    updateDisplay(currentFloor); // Keep 7-segment alive

    if (digitalRead(limitPin) == LOW) {
      if (lastLowTime == 0) lastLowTime = millis(); // Start timer on first LOW
      
      if (millis() - lastLowTime >= doorDebounceTime) {
        switchIsStable = true; // Signal has been LOW and stable
      }
    } else {
      lastLowTime = 0; // Reset if signal bounces back to HIGH
    }
  }
}

// ===================== HELPERS =====================
void startMoving() {
  bool up = (targetFloor > currentFloor);
  digitalWrite(IN1, up ? HIGH : LOW);
  digitalWrite(IN2, up ? LOW  : HIGH);
  analogWrite(ENA, tripSpeeds[startFloor - 1][targetFloor - 1]);
  moving = true;
}

void stopMotor() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
}

void stopDoor() {
  digitalWrite(DOOR_IN1, LOW); digitalWrite(DOOR_IN2, LOW);
  analogWrite(DOOR_ENA, 0);
}

void updateDisplay(int floorToShow) {
  if (floorToShow < 1 || floorToShow > 4) return;
  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, NUM[floorToShow]);
  digitalWrite(LATCH_PIN, HIGH);
}