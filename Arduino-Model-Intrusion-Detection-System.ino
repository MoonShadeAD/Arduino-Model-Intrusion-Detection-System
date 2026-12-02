/*
  PROJECT:
  Arduino-Based Intrudsion Detection System Model

  Controller: Arduino UNO
  Algorithm: Multi-Sensor Temporal Event Correlation

  Sensors:
  IR, Ultrasonic, LDR

  Outputs:
  Green LED, Yellow LED, Red LED, Buzzer
*/

const int IR_PIN = 2;
const int TRIG_PIN = 3;
const int ECHO_PIN = 4;
const int BUZZER_PIN = 5;

const int GREEN_LED = 6;
const int RED_LED = 7;
const int SWITCH_PIN = 8;
const int YELLOW_LED = 9;

const int LDR_PIN = A0;

// CONFIGURATION 

const bool IR_ACTIVE_LOW = true;

const int DISTANCE_THRESHOLD = 15; 
const int LIGHT_THRESHOLD = 100;

const unsigned long CORRELATION_WINDOW = 5000;
const unsigned long ALERT_DURATION = 5000;

const unsigned long IR_DEBOUNCE = 50;
const unsigned long SENSOR_COOLDOWN = 1500;

// VARIABLES 

bool armed = false;

unsigned long eventID = 0;

unsigned long lastEventTime[3] = {0, 0, 0};
bool eventExists[3] = {false, false, false};

unsigned long alertStart = 0;
int alertLevel = 0;

int lightBaseline = 0;
int distanceBaseline = -1;

unsigned long lastDistanceRead = 0;
unsigned long lastLightEvent = 0;

bool previousIRRaw = false;
bool stableIR = false;

unsigned long lastIRChange = 0;

unsigned long lastSwitchChange = 0;
bool lastSwitchReading = HIGH;
bool stableSwitchReading = HIGH;

const unsigned long DISTANCE_INTERVAL = 100;

// SENSOR FUNCTIONS 

bool readIRActive()
{
  int reading = digitalRead(IR_PIN);
  if (IR_ACTIVE_LOW)
  {
    return reading == LOW;
  }
  return reading == HIGH;
}

float readDistance()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);

  if (duration == 0)
  {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

// EVENT CLASSIFICATION 

int calculateCorrelation(unsigned long now)
{
  int count = 0;
  for (int i = 0; i < 3; i++)
  {
    if (eventExists[i] && (unsigned long)(now - lastEventTime[i]) <= CORRELATION_WINDOW)
    {
      count++;
    }
  }
  return count;
}

void registerEvent(int sensorID, const char* description, float value)
{
  unsigned long now = millis();
  eventID++;
  lastEventTime[sensorID] = now;
  eventExists[sensorID] = true;
  int correlationCount = calculateCorrelation(now);
  alertLevel = correlationCount;
  alertStart = now;

  Serial.println();
  Serial.println("========== EVENT RECORD ==========");

  Serial.print("EVENT ID: ");
  Serial.println(eventID);

  Serial.print("ELAPSED TIME (ms): ");
  Serial.println(now);

  Serial.print("SOURCE: ");
  Serial.println(description);

  Serial.print("MEASURED VALUE: ");
  Serial.println(value);

  Serial.print("CORRELATED SENSOR COUNT: ");
  Serial.println(correlationCount);

  Serial.print("CLASSIFICATION: ");

  if (correlationCount == 1)
  {
    Serial.println("LEVEL 1 - SINGLE OBSERVATION");
  }
  else if (correlationCount == 2)
  {
    Serial.println("LEVEL 2 - MULTI-SENSOR CORRELATION");
  }
  else
  {
    Serial.println("LEVEL 3 - MULTIPLE-CHANNEL CORRELATION");
  }

  Serial.println("==================================");
}

//  IR DETECTION 

void checkIR()
{
  bool currentReading = readIRActive();
  unsigned long now = millis();
  if (currentReading != previousIRRaw)
  {
    previousIRRaw = currentReading;
    lastIRChange = now;
  }

  if ((unsigned long)(now - lastIRChange) >= IR_DEBOUNCE)
  {
    if (currentReading != stableIR)
    {
      stableIR = currentReading;
      if (stableIR)
      {
        registerEvent(0, "IR SENSOR - DETECTION", 1);
      }
    }
  }
}

//  ULTRASONIC DETECTION 

void checkUltrasonic()
{
  unsigned long now = millis();
  if ((unsigned long)(now - lastDistanceRead) < DISTANCE_INTERVAL)
  {
    return;
  }
  lastDistanceRead = now;
  float distance = readDistance();

  if (distance < 0 || distance > 400)
  {
    return;
  }

  if (distanceBaseline < 0)
  {
    distanceBaseline = (int)distance;
    return;
  }

  int difference = abs((int)distance - distanceBaseline);

  if (difference >= DISTANCE_THRESHOLD)
  {
    registerEvent(1,"ULTRASONIC - DISTANCE CHANGE",distance);
    distanceBaseline = (int)distance;
  }
}

//  LIGHT DETECTION 

void checkLDR()
{
  int lightValue = analogRead(LDR_PIN);
  int difference = abs(lightValue - lightBaseline);
  if (difference >= LIGHT_THRESHOLD)
  {
    unsigned long now = millis();
    if ((unsigned long)(now - lastLightEvent)>= SENSOR_COOLDOWN)
    {
      registerEvent(2,"LDR - LIGHTING CHANGE",lightValue);
      lastLightEvent = now;
      lightBaseline = lightValue;
    }
  }
  else
  {
    // Slowly adapt to gradual environmental drift
    lightBaseline = (lightBaseline * 9 + lightValue) / 10;
  }
}

//  OUTPUT CONTROL 
void updateOutputs()
{
  unsigned long now = millis();
  if (alertLevel > 0 && (unsigned long)(now - alertStart) > ALERT_DURATION)
  {
    alertLevel = 0;
  }

  digitalWrite(GREEN_LED,armed && alertLevel < 2 ? HIGH : LOW);
  digitalWrite(YELLOW_LED,armed && alertLevel == 2 ? HIGH : LOW);
  digitalWrite(RED_LED,armed && alertLevel >= 3 ? HIGH : LOW);

  // Audible warning for correlated events
  if (armed && alertLevel >= 2)
  {
    if ((now / 250) % 2 == 0)
    {
      digitalWrite(BUZZER_PIN, HIGH);
    }
    else
    {
      digitalWrite(BUZZER_PIN, LOW);
    }
  }
  else
  {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

//  SYSTEM CONTROL 
void checkSwitch()
{
  bool reading = digitalRead(SWITCH_PIN);
  unsigned long now = millis();
  if (reading != lastSwitchReading)
  {
    lastSwitchChange = now;
    lastSwitchReading = reading;
  }

  if ((unsigned long)(now - lastSwitchChange) >= 40)
  {
    if (reading != stableSwitchReading)
    {
      stableSwitchReading = reading;
      bool newArmedState = (reading == LOW);
      if (newArmedState != armed)
      {
        armed = newArmedState;
        Serial.println();
        if (armed)
        {
          Serial.println("SYSTEM ARMED");

          // Establish fresh sensor baselines
          lightBaseline = analogRead(LDR_PIN);
          float d = readDistance();

          if (d >= 0 && d <= 400)
          {
            distanceBaseline = (int)d;
          }
          for (int i = 0; i < 3; i++)
          {
            eventExists[i] = false;
          }
          alertLevel = 0;
        }
        else
        {
          Serial.println("SYSTEM DISARMED");
          alertLevel = 0;
        }
      }
    }
  }
}

//  SETUP 

void setup()
{
  Serial.begin(9600);

  pinMode(IR_PIN, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  pinMode(SWITCH_PIN, INPUT_PULLUP);

  digitalWrite(TRIG_PIN, LOW);

  lightBaseline = analogRead(LDR_PIN);

  previousIRRaw = readIRActive();
  stableIR = previousIRRaw;

  Serial.println();
  Serial.println("FORENSIC MONITORING SYSTEM");
  Serial.println("System initialized.");
  Serial.println("Switch ON to arm monitoring.");
}

//  MAIN LOOP 
void loop()
{
  checkSwitch();
  if (armed)
  {
    checkIR();
    checkUltrasonic();
    checkLDR();
    updateOutputs();
  }
  else
  {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }
}