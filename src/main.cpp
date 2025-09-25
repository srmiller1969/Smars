/**
 * @file main.cpp
 * @author Sean Miller
 * @brief Referenced with thanks from https://www.youtube.com/watch?v=mft36w5Hl1I
 *        https://3delworld.com/how-to-make-smars-robot-3d-printed-2023/
 *        3delworld@gmail.com
 * @version 0.1
 * @date 2025-09-24
 * 
 */
#include <Arduino.h>
//#include <AFMotor.h>
#include <AFMotor_R4.h>
#include <SoftwareSerial.h> //To declare new RX-TX pins

#define RX_PIN 9
#define TX_PIN 10

SoftwareSerial bluetoothSerial(RX_PIN, TX_PIN);// RX, TX  // RX-pin on b

AF_DCMotor MotorL(1);  // Motor for drive Left on M1
AF_DCMotor MotorR(2);  // Motor for drive Right on M2

#define MOTOR_SPEED 250

char bt='S'; // bluetooth data init with S for stop

//ultrasonic setup:
 const int trigPin = A0; // trig pin connected to Arduino's pin A0
 const int echoPin = A1; // echo pin connected to Arduino's pin A1

// defines variables
long duration;
int distanceCm=0;

// function prototypes
void obstacleAvoidance();
int getDistance();
void bluetoothControl();
void forward();
void backward();
void left();
void right();
void Stop();


void setup() {
  Serial.begin(115200);      // set up Serial library at 115200 bps
  bluetoothSerial.begin(9600);// start serial communication using bluetooth.

  Serial.println("Setup SMARS Obstacle Avoidance Mod");
  pinMode(trigPin, OUTPUT);  // Sets the trigPin as an Output
  pinMode(echoPin, INPUT);   // Sets the echoPin as an Input

  // Set the speed to start, from 0 (off) to 255 (max speed)
  // sometimes the motors don't have the same speed, so use these values tomake your SMARS move straight
  MotorL.setSpeed(MOTOR_SPEED);
  MotorR.setSpeed(MOTOR_SPEED);
  // turn on motor
  MotorL.run(RELEASE);
  MotorR.run(RELEASE);
}

// main program loop
void loop() {
#if 1

  obstacleAvoidance();

#else

  bluetoothControl();

#endif
}

/**
 * @brief Control SMARS with obstacle avoidance mode
 * 
 */
void obstacleAvoidance()
{
  distanceCm=getDistance(); // variable to store the distance measured by the sensor
   
  Serial.println(distanceCm); // print the distance that was measured

 //if the distance is less than 7cm, SMARS will go backward for 1 second, and turn right for 1 second
  if((distanceCm <= 7)&&(distanceCm!=0))
  {
    backward();
    delay(500);
    left();
    delay(500);
  }
  else 
  {
    forward(); //otherwise it will continue forward
  }
 
}

/**
 * @brief Get the Distance to an object in cm
 *
 * @return int RETURNS THE DISTANCE MEASURED BY THE HC-SR04 DISTANCE SENSOR
 */
int getDistance() {
  int echoTime;                   //variable to store the time it takes for a ping to bounce off an object
  int calcualtedDistance;         //variable to store the distance calculated from the echo time
  
  //send out an ultrasonic pulse that's 10ms long
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10); 
  digitalWrite(trigPin, LOW);

  echoTime = pulseIn(echoPin, HIGH);      //use the pulsein command to see how long it takes for the
                                          //pulse to bounce back to the sensor

  calcualtedDistance = echoTime / 58.26;  //calculate the distance of the object that reflected the pulse (half the bounce time multiplied by the speed of sound)
  return calcualtedDistance;              //send back the distance that was calculated
}

/**
 * @brief Control SMARS with bluetooth commmands
 * 
 */
void bluetoothControl()
{
  bt = bluetoothSerial.read(); // Read in coming data from the phone app.
  if (bt == 'f' || bt == 'F')
  {
    forward();
  }
  if (bt == 'b' || bt == 'B')
  {
    backward();
  }
  if (bt == 'L' || bt == 'l')
  {
    left();
  }
  if (bt == 'R' || bt == 'r')
  {
    right();
  }
  if (bt == 'S')
  {
    Stop();
  }
  if (bt == 'j' || bt == 'J')
  {
    Stop();
  }
}

/**
 * @brief Drive forward
 * 
 */
void forward()
{
  Serial.print("fwd");
  MotorL.run(FORWARD);
  MotorR.run(FORWARD);
}

/**
 * @brief Drive backword
 * 
 */
void backward()
{
  Serial.print("back");
  MotorL.run(BACKWARD);
  MotorR.run(BACKWARD);
}

/**
 * @brief Drive left
 * 
 */
void left()
{
  Serial.print("left");
  MotorL.run(FORWARD);
  MotorR.run(BACKWARD);
}

/**
 * @brief Drive drive
 * 
 */
void right()
{
  Serial.print("right");
  MotorL.run(BACKWARD);
  MotorR.run(FORWARD);
}

/**
 * @brief Stop SMARS
 * 
 */
void Stop()
{
  Serial.print(" All motor stopped");
  MotorL.run(RELEASE);
  MotorR.run(RELEASE);
}