#include <SoftwareSerial.h>

SoftwareSerial BTSerial(2, 3); // RX = D2, TX = D3

#define IN1 7
#define IN2 6
#define IN3 5
#define IN4 4
#define ENA 9
#define ENB 10

void setup() {
    Serial.begin(9600);
    BTSerial.begin(9600);

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);

    analogWrite(ENA, 255); // Set motor speed (0-255)
    analogWrite(ENB, 255);

    Serial.println("Voice-Controlled Car Ready!");
}

void loop() {
    if (BTSerial.available()) {
        String com = BTSerial.readString();
        com.trim();

        Serial.print("Command Received: ");
        Serial.println(com);

        if (com == "forward") {
            moveForward();
        }
        else if (com == "backward" || com == "reverse") {
            moveBackward();
        }
        else if (com == "left") {
            turnLeft();
        }
        else if (com == "right") {
            turnRight();
        }
        else if (com == "turn full left") {
            turnFullLeft();
        }
        else if (com == "turn full right") {
            turnFullRight();
        }
        else if (com.startsWith("turn left")) {
            int angle = com.substring(10).toInt();
            turnLeftByAngle(angle);
        }
        else if (com.startsWith("turn right")) {
            int angle = com.substring(11).toInt();
            turnRightByAngle(angle);
        }
        else if (com == "stop") {
            stopMotors();
        }
    }
}

// 🚗 Move Forward
void moveForward() {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    Serial.println("Moving Forward");
}

// 🚗 Move Backward
void moveBackward() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    Serial.println("Moving Backward");
}

// 🔄 Turn Left by Angle
void turnLeftByAngle(int angle) {
    int turnTime = map(angle, 0, 180, 0, 1000);
    
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    
    Serial.print("Turning Left ");
    Serial.print(angle);
    Serial.println(" Degrees");

    delay(turnTime);
    stopMotors();
}

// 🔄 Turn Right by Angle
void turnRightByAngle(int angle) {
    int turnTime = map(angle, 0, 180, 0, 1000);

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    
    Serial.print("Turning Right ");
    Serial.print(angle);
    Serial.println(" Degrees");

    delay(turnTime);
    stopMotors();
}

// 🔄 Full 360° Left Turn
void turnFullLeft() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    
    Serial.println("Turning FULL Left (360°)");

    delay(2000);  // Adjust based on your car's speed
    stopMotors();
}

// 🔄 Full 360° Right Turn
void turnFullRight() {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    
    Serial.println("Turning FULL Right (360°)");

    delay(2000);  // Adjust based on your car's speed
    stopMotors();
}

// 🔄 Turn Exactly 90° Left
void turnLeft() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    Serial.println("Turning Left");

    delay(500);  // Adjust this based on your car's movement speed
    stopMotors();
}

// 🔄 Turn Exactly 90° Right
void turnRight() {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

    Serial.println("Turning Right");

    delay(500);  // Adjust this based on your car's movement speed
    stopMotors();
}

// ⛔ Stop Motors
void stopMotors() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    Serial.println("Stopping Motors");
}
