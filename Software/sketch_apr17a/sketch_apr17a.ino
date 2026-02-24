#include <AFMotor.h>
#include <Servo.h> 

Servo myservo;  // create servo object to control a servo
int pos = 0;  // variable to store the servo position


AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

const int trigPin = A0;
const int echoPin = A1;

const int IRSensor1 = A2;
const int IRSensor2 = A3;
const int IRSensor3 = A4;

int IRSensor1_status;
int IRSensor2_status;
int IRSensor3_status;

const int Buzzer1 = A5;

int buzzerState = LOW;  
char msg;
char call;


void setup() 
{
  //Set initial speed of the motor & stop
  motor1.setSpeed(80);
  motor1.run(RELEASE);
  motor2.setSpeed(80);
  motor2.run(RELEASE);
  motor3.setSpeed(80);
  motor3.run(RELEASE);
  motor4.setSpeed(80);
  motor4.run(RELEASE);

  pinMode(trigPin, OUTPUT);         // Sets the trigPin as an Output
  pinMode(echoPin, INPUT);          // Sets the echoPin as an Input

  pinMode(IRSensor1, INPUT);          // Sets the echoPin as an Input
  pinMode(IRSensor2, INPUT);          // Sets the echoPin as an Input
  pinMode(IRSensor3, INPUT);          // Sets the echoPin as an Input
  pinMode(Buzzer1, OUTPUT);          // Sets the echoPin as an Input
  myservo.attach(10);   

  Serial.begin(9600);
  myservo.write(0);

}

void loop() 
{
  uint8_t i;
  IRSensor1_status = digitalRead(IRSensor1);
  IRSensor2_status = digitalRead(IRSensor2);
  IRSensor3_status = digitalRead(IRSensor3);
/*
  Serial.print("Status1: ");
  Serial.print(IRSensor1_status);
  Serial.print("Status2: ");
  Serial.print(IRSensor2_status);
  Serial.print("Status3: ");
  Serial.print(IRSensor3_status);
  Serial.println("");
  */
  if(IRSensor1_status == 0 || IRSensor2_status == 0 || IRSensor3_status ==0){
    motor_stop();
    ActivateExtinguisher();
    triggerBuzzer();
    SendMessage();
  }else{
    distance_check();
  }

  


/*
  myservo.write(90);
  delay(2000);
  myservo.write(0);
*/  
/*
  // sweeps from 0 degrees to 180 degrees
  for(pos = 0; pos <= 180; pos += 1) 
  {
    myservo.write(pos);
    delay(20);
  }
  // sweeps from 180 degrees to 0 degrees
  for(pos = 180; pos>=0; pos-=1)
  {
    myservo.write(pos);
    delay(20);
  }

  */

}



void distance_check(void){

  // Clears the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  long duration = pulseIn(echoPin, HIGH);
  // Calculating the distance
  float distance = duration * 0.034 / 2;
  // Prints the distance on the Serial Monitor
//  Serial.print("Distance: ");
//  Serial.println(distance);
  if(distance <=40 ){
//    Serial.print("MOTOR OFF");
//    motor_stop();
 //   Serial.print("MOTOR BACK");
//    motor_back();
//    Serial.print("MOTOR LEFT");
    turn_left();
//    Serial.print("MOTOR OFF");
    motor_stop();
  }else{
      // Turn on motor
//        Serial.print("MOTOR ON");
         motor1.run(FORWARD);
         motor2.run(FORWARD);
         motor4.run(FORWARD);
         motor3.run(FORWARD);
  }
}

void motor_stop(void){
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
  delay(200);
}

void turn_left(void){
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
  delay(100);
  
}

void motor_back(void){
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
    delay(100);
}

void ActivateExtinguisher(void){
  myservo.write(90);
  delay(2000);
  myservo.write(0);
}


// Trigger the buzzer 
void triggerBuzzer(void) { 
if (buzzerState == LOW) { 
buzzerState = HIGH; 
digitalWrite(Buzzer1, buzzerState); 
} 
else { 
buzzerState = LOW; 
digitalWrite(Buzzer1, buzzerState);
 } 
delay(500); 
}


void SendMessage(void)
{
  Serial.println("AT+CMGF=1");    //Sets the GSM Module in Text Mode
  delay(1000);  // Delay of 1000 milli seconds or 1 second
  Serial.println("AT+CMGS=\"+60XXXXXXXXX\"\r"); // Replace x with mobile number
  delay(1000);
  Serial.println("sim900a sms");// The SMS text you want to send
  delay(100);
   Serial.println((char)26);// ASCII code of CTRL+Z
  delay(1000);
}
