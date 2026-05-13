/*
  =====================================================
  VOITURE ARDUINO - ÉVITEMENT D'OBSTACLES
  =====================================================
  Auteur  : raoufcharef16-alt
  GitHub  : https://github.com/raoufcharef16-alt/Voiture-Arduino
  
  Composants :
    - Arduino UNO
    - Capteur ultrasonique HC-SR04
    - Servo moteur SG90
    - Pont en H L298N
    - 2x Moteurs DC

  Connexions :
    D2  → HC-SR04 Trig
    D3  → HC-SR04 Echo
    D4  → L298N IN1
    D5  → L298N IN2
    D6  → L298N IN3
    D7  → L298N IN4
    D9  → Servo SG90 Signal
    D10 → L298N ENA (PWM)
    D11 → L298N ENB (PWM)
  =====================================================
*/

#include <Servo.h>

// ===== BROCHES =====
#define TRIG_PIN  2
#define ECHO_PIN  3
#define SERVO_PIN 9

#define IN1 4
#define IN2 5
#define IN3 6
#define IN4 7

#define ENA 10
#define ENB 11

// ===== PARAMÈTRES =====
#define CENTRE        90   // servo droit devant
#define GAUCHE       180   // servo à gauche
#define DROITE         0   // servo à droite

#define VITESSE      180   // vitesse moteurs (0-255)
#define DISTANCE_STOP 20   // distance obstacle en cm

Servo monServo;

// ===================================
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  monServo.attach(SERVO_PIN);
  monServo.write(CENTRE);
  delay(1000);
}

// ===================================
void loop() {
  long dist = mesurerDistance();

  Serial.print("Distance: ");
  Serial.print(dist);
  Serial.println(" cm");

  if (dist > DISTANCE_STOP) {
    avancer();
  } else {
    arreter();
    delay(300);
    reculer();
    delay(400);
    arreter();

    // Scanner les 3 directions
    long distG = scannerCote(GAUCHE);
    delay(200);
    long distC = scannerCote(CENTRE);
    delay(200);
    long distD = scannerCote(DROITE);

    Serial.print("G:"); Serial.print(distG);
    Serial.print(" C:"); Serial.print(distC);
    Serial.print(" D:"); Serial.println(distD);

    // Revenir au centre
    monServo.write(CENTRE);
    delay(400);

    // Choisir la meilleure direction
    if (distG > distD && distG > distC) {
      tournerGauche();
    } else if (distD > distG && distD > distC) {
      tournerDroite();
    } else {
      avancer();
    }
    delay(450);
    arreter();
  }
  delay(50);
}

// ===================================
long mesurerDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duree = pulseIn(ECHO_PIN, HIGH, 30000);
  long distance = duree * 0.034 / 2;
  if (distance == 0) distance = 999;
  return distance;
}

// ===================================
long scannerCote(int angle) {
  monServo.write(angle);
  delay(500);
  return mesurerDistance();
}

// ===================================
void avancer() {
  analogWrite(ENA, VITESSE); analogWrite(ENB, VITESSE);
  digitalWrite(IN1, LOW);    digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);    digitalWrite(IN4, HIGH);
}

void reculer() {
  analogWrite(ENA, VITESSE); analogWrite(ENB, VITESSE);
  digitalWrite(IN1, HIGH);   digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);   digitalWrite(IN4, LOW);
}

void tournerGauche() {
  analogWrite(ENA, VITESSE); analogWrite(ENB, VITESSE);
  digitalWrite(IN1, HIGH);   digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);    digitalWrite(IN4, HIGH);
}

void tournerDroite() {
  analogWrite(ENA, VITESSE); analogWrite(ENB, VITESSE);
  digitalWrite(IN1, LOW);    digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);   digitalWrite(IN4, LOW);
}

void arreter() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}
