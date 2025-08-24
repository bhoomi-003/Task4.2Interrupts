const int red = 3;     
const int green = 4;   
const int button = 2;  
const int trig = 8;    
const int echo = 7;    

volatile bool redState = LOW;    
volatile bool greenState = LOW;  
volatile bool buttonFlag = false;   // flag for button event
volatile bool sensorFlag = false;   // flag for sensor event

long duration;
int distance;
int threshold = 30; // cm

// ---------------- Distance Function ----------------
int getDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duration = pulseIn(echo, HIGH);
  distance = duration * 0.034 / 2;  // convert to cm
  return distance;
}

// ---------------- Interrupt Handlers ----------------
void handleButton() {
  buttonFlag = true;   // just set flag
}

void handleSensor() {
  sensorFlag = true;   // just set flag
}

void setup() {
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(button, INPUT_PULLUP);  // button wired to GND
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  Serial.begin(9600);

  // attach interrupt for button
  attachInterrupt(digitalPinToInterrupt(button), handleButton, FALLING);
}

void loop() {
  // ---- Handle button event ----
  if (buttonFlag) {
    buttonFlag = false;
    redState = !redState;
    digitalWrite(red, redState);
    Serial.println("Button interrupt: toggled RED LED");
  }

  // ---- Handle sensor event ----
  if (sensorFlag) {
    sensorFlag = false;
    greenState = !greenState;
    digitalWrite(green, greenState);
    Serial.println("Sensor interrupt: toggled GREEN LED");
  }

  // ---- Ultrasonic check ----
  int dist = getDistance();
  Serial.print("Distance: ");
  Serial.println(dist);

  if (dist < threshold) {
    handleSensor(); // emulate sensor interrupt
    delay(1000);    // simple hold-off so it doesn’t spam
  }

  delay(200);
}
