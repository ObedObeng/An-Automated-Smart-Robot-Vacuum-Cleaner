// Define Constants
const int trigPins[] = {3, 6, 10};
const int echoPins[] = {5, 9, 11};
const int irPin = 2;
const int motorPins[] = {4, 7, 8, 12};
const int obstacleDistanceThreshold = 15;

int a = 0; // Define and initialize 'a'
int irState = LOW; // Define and initialize 'irState'



void setup() {
    // Initialize the serial communication
    Serial.begin(9600);

    // Pin setup (as before)
    for (int i = 0; i < 3; i++) {
        pinMode(trigPins[i], OUTPUT);
        pinMode(echoPins[i], INPUT);
    }
    pinMode(irPin, INPUT);
    for (int i = 0; i < 4; i++) {
        pinMode(motorPins[i], OUTPUT);
    }
}

void loop() {
    int distanceLeft = measureDistance(trigPins[0], echoPins[0]);
    int distanceFront = measureDistance(trigPins[1], echoPins[1]);
    int distanceRight = measureDistance(trigPins[2], echoPins[2]);

    irState = digitalRead(irPin); // Read the IR sensor state

    // Print distance measurements to the serial monitor
    Serial.print("Distance Left: ");
    Serial.print(distanceLeft);
    Serial.print(" cm, Distance Front: ");
    Serial.print(distanceFront);
    Serial.print(" cm, Distance Right: ");
    Serial.print(distanceRight);
    Serial.println(" cm");

    if (irState == LOW) {
        avoidObstacle();
    } else {
        navigate(distanceLeft, distanceFront, distanceRight);
    }
}

int measureDistance(int trigPin, int echoPin) {
    // Ultrasonic sensor distance measurement logic (as before)
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    long duration = pulseIn(echoPin, HIGH);
    int distance = duration * 0.034 / 2;
    return distance;
}

void avoidObstacle() {
    // Motor control for avoiding obstacles (as before)
        digitalWrite(motorPins[0], LOW);
        digitalWrite(motorPins[1], HIGH);
        digitalWrite(motorPins[2], HIGH);
        digitalWrite(motorPins[3], LOW);
    delay(1000);
}

void navigate(int distanceLeft, int distanceFront, int distanceRight) {
    if ((a == 0 && irState == LOW && distanceLeft <= 15 && distanceFront > 15 && distanceRight <= 15) ||
        (a == 0 && irState == LOW && distanceLeft > 15 && distanceFront > 15 && distanceRight > 15)) 
    {
        // Move forward
        
         digitalWrite(motorPins[0], HIGH);
        digitalWrite(motorPins[1], LOW);
        digitalWrite(motorPins[2], LOW);
        digitalWrite(motorPins[3], HIGH);
    }
    else if ((a == 1 && irState == LOW) ||
             (irState == LOW && distanceLeft <= 15 && distanceFront <= 15 && distanceRight > 15) ||
             (irState == LOW && distanceLeft <= 15 && distanceFront <= 15 && distanceRight > 15) ||
             (irState == LOW && distanceLeft <= 15 && distanceFront > 15 && distanceRight > 15) ||
             (distanceLeft <= 15 && distanceFront > 15 and distanceRight > 15)) {

        // Rotate left
        digitalWrite(motorPins[0], HIGH);
        digitalWrite(motorPins[1], LOW);
        digitalWrite(motorPins[2], HIGH);
        digitalWrite(motorPins[3], LOW);
        delay(100);
        a = 0;
    }
      else if ((irState == LOW && distanceLeft > 15 && distanceFront <= 15 && distanceRight <= 15) ||
             (irState == LOW && distanceLeft > 15 && distanceFront > 15 && distanceRight <= 15) ||
             (irState == LOW && distanceLeft > 15 && distanceFront <= 15 && distanceRight > 15)) {

        // Rotate right
        digitalWrite(motorPins[0], LOW);
        digitalWrite(motorPins[1], HIGH);
        digitalWrite(motorPins[2], LOW);
        digitalWrite(motorPins[3], HIGH);
    }
    else {
        // Default behavior (move forward)
        digitalWrite(motorPins[0], LOW);
        digitalWrite(motorPins[1], HIGH);
        digitalWrite(motorPins[2], HIGH);
        digitalWrite(motorPins[3], LOW);
    }
}
