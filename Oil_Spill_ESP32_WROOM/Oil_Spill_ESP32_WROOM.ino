#include <BluetoothSerial.h>
#include <WiFiClient.h>

#define BLYNK_PRINT Serial
#define BAUD_RATE 9600
#define CAPACITIVE_SENSOR 34

#define MOTOR_LEFT_EN 23
#define MOTOR_RIGHT_EN 5
#define MOTOR_LEFT_A 19
#define MOTOR_LEFT_B 18
#define MOTOR_RIGHT_A 22
#define MOTOR_RIGHT_B 21

#define CAB_SIZE 100

#define BLYNK_TEMPLATE_ID "BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Oil Spill Detector"
#define BLYNK_AUTH_TOKEN "BLYNK_AUTH_TOKEN"
#include <BlynkSimpleEsp32.h>
#define BLYNK_PRINT 0

const char *ssid = "Infinix NOTE 8 OS";
const char *password = "qwertyytrewq";

BluetoothSerial SerialBT;
uint8_t speed;

int32_t zero = 0;

void stop();
void turnLeft();
void turnRight();
void forward();
void backward();

bool canCalibrate = false;
int8_t buttonState = 0;
char readData;

BLYNK_WRITE(V1){
  buttonState = param.asInt();
  if(buttonState) canCalibrate = true;
  Serial.print("Button: ");
  Serial.println(buttonState);
}

void setup() {

  pinMode(MOTOR_LEFT_EN, OUTPUT);
  pinMode(MOTOR_RIGHT_EN, OUTPUT);
  pinMode(MOTOR_LEFT_A, OUTPUT);
  pinMode(MOTOR_LEFT_B, OUTPUT);
  pinMode(MOTOR_RIGHT_A, OUTPUT);
  pinMode(MOTOR_RIGHT_B, OUTPUT);

  pinMode(CAPACITIVE_SENSOR, INPUT_PULLUP);

  Serial.begin(BAUD_RATE);
  Serial.println("Starting...");

  speed = map(3, 0, 10, 0, 255);

  SerialBT.begin("Oil_Spill_Dectector_BT");
  Serial.println("Bluetooth has started");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);
  
}
void calibrate_sensor(){
  int32_t sum = 0;

  for(int i = 0; i < CAB_SIZE; i++){
    sum += analogRead(CAPACITIVE_SENSOR);
    delay(100);
  }
  zero = sum / CAB_SIZE;
  Serial.print("Calibrate Value: ");
  Serial.println(zero);
  canCalibrate = false;
}
int32_t getReading(){
  int32_t sum = 0;
  for(int i = 0; i < CAB_SIZE; i++){
    sum += analogRead(CAPACITIVE_SENSOR);
    delay(1);
  }
  return sum / CAB_SIZE;
}

void loop() {
  if (SerialBT.available()) {
    //Serial.write(SerialBT.read());
    switch(SerialBT.read()){
      case 'F':
      forward();
      Serial.println("Forward");
      break;
      case 'B':
      backward();
      Serial.println("Backward");
      break;
      case 'L':
      turnLeft();
      break;
      case 'R':
      turnRight();
      break;
      case 'S':
      stop();
      break;
      case '0':
      speed = map(0, 0, 10, 0, 255);
      break;
      case '1':
      speed = map(1, 0, 10, 0, 255);
      break;
      case '2':
      speed = map(2, 0, 10, 0, 255);
      break;
      case '3':
      speed = map(3, 0, 10, 0, 255);
      break;
      case '4':
      speed = map(4, 0, 10, 0, 255);
      break;
      case '5':
      speed = map(5, 0, 10, 0, 255);
      break;
      case '6':
      speed = map(6, 0, 10, 0, 255);
      break;
      case '7':
      speed = map(7, 0, 10, 0, 255);
      break;
      case '8':
      speed = map(8, 0, 10, 0, 255);
      break;
      case '9':
      speed = map(9, 0, 10, 0, 255);
      break;
      case 'q':
      speed = map(10, 0, 10, 0, 255);
      break;
    }
    
  }
  Blynk.run();

  int32_t value = getReading() - zero;
  Serial.println(value);
  
  value = (int32_t)map(value, zero, 1800, 0, 100);
  Serial.println(value);

  if(canCalibrate) calibrate_sensor();
  
  Blynk.virtualWrite(V0, value);
  Blynk.virtualWrite(V2,(value > 50) ? 1 : 0);
  delay(100);

}

void stop() {
  digitalWrite(MOTOR_LEFT_A, LOW);
  digitalWrite(MOTOR_LEFT_B, LOW);
  digitalWrite(MOTOR_RIGHT_A, LOW);
  digitalWrite(MOTOR_RIGHT_B, LOW);
  analogWrite(MOTOR_LEFT_EN, 0);
  analogWrite(MOTOR_RIGHT_EN, 0);
}
void turnLeft() {
  digitalWrite(MOTOR_LEFT_A, LOW);
  digitalWrite(MOTOR_LEFT_B, HIGH);
  digitalWrite(MOTOR_RIGHT_A, HIGH);
  digitalWrite(MOTOR_RIGHT_B, LOW);
  analogWrite(MOTOR_LEFT_EN, speed);
  analogWrite(MOTOR_RIGHT_EN, speed);
}
void turnRight() {
  digitalWrite(MOTOR_LEFT_A, HIGH);
  digitalWrite(MOTOR_LEFT_B, LOW);
  digitalWrite(MOTOR_RIGHT_A, LOW);
  digitalWrite(MOTOR_RIGHT_B, HIGH);
  analogWrite(MOTOR_LEFT_EN, speed);
  analogWrite(MOTOR_RIGHT_EN, speed);
}
void forward() {
  digitalWrite(MOTOR_LEFT_A, HIGH);
  digitalWrite(MOTOR_LEFT_B, LOW);
  digitalWrite(MOTOR_RIGHT_A, HIGH);
  digitalWrite(MOTOR_RIGHT_B, LOW);
  analogWrite(MOTOR_LEFT_EN, speed);
  analogWrite(MOTOR_RIGHT_EN, speed);
}
void backward() {
  digitalWrite(MOTOR_LEFT_A, LOW);
  digitalWrite(MOTOR_LEFT_B, HIGH);
  digitalWrite(MOTOR_RIGHT_A, LOW);
  digitalWrite(MOTOR_RIGHT_B, HIGH);
  analogWrite(MOTOR_LEFT_EN, speed);
  analogWrite(MOTOR_RIGHT_EN, speed);
}
