// Pins for H-Bridge and engine control
#define enA 6 // PWM pin 
#define in1 28 // digital pin
#define in2 30 // digital pin
#define enB 10 // PWM pin 
#define in3 32 // digital pin
#define in4 34 // digital pin

// Ultrasonic sensor pins (digital)
#define trigPin 48
#define echoPin 46

// Buzzer pin
#define buzz 43

// LED mode
//#define Pin1_R 2 //set led spate
//#define Pin1_G 3
//#define Pin1_B 4
#define Pin2_R 11 //set led fata
#define Pin2_G 7
#define Pin2_B 12

//switch party mode
//const byte switch0 = 52;
//const int button_State = 0;

// Distances
const int CLOSE_DISTANCE = 10;
const int MEDIUM_DISTANCE = 6;
const int CLOSEST_DISTANCE = 3;

// PWM value engine speed
int motorSpeedA = 0;
int motorSpeedB = 0;

int yAxis=0;
int xAxis=0;
unsigned long receivedNumber;
int partyMode, claxon;

void setup() 
{
  // OUTPUT pins for engine control
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(38400);

  // Buzzer pin
  digitalWrite(buzz, HIGH);
  pinMode(buzz, OUTPUT);
  analogWrite(5, 1); //pin 5 connected to vcc of buzzer to adjust the sound by controlling the pwm for the voltage control 
  
  //Party mode
  /*pinMode(Pin1_R, OUTPUT);
  pinMode(Pin1_G, OUTPUT);
  pinMode(Pin1_B, OUTPUT);
  */

  pinMode(Pin2_R, OUTPUT);
  pinMode(Pin2_G, OUTPUT);
  pinMode(Pin2_B, OUTPUT);

  analogWrite(Pin2_R, 255);
  analogWrite(Pin2_G, 255);
  analogWrite(Pin2_B, 255);

  //pinMode(switch0, INPUT_PULLUP);
}

void safe() 
{
  float duration;
  float distance;

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration * 0.0343) / 2;

  if (distance <= CLOSE_DISTANCE && distance > MEDIUM_DISTANCE) 
  {
    // Object is close, activate the buzzer for 500ms
    digitalWrite(buzz, LOW);
    delay(500);
    digitalWrite(buzz, HIGH);
  } else if (distance <= MEDIUM_DISTANCE && distance > CLOSEST_DISTANCE) 
  {
    // Object is closer, activate the buzzer for 250ms
    digitalWrite(buzz, LOW);
    delay(250);
    digitalWrite(buzz, HIGH);
  } else if (distance <= CLOSEST_DISTANCE) 
  {
    // Object is closest, stop motors and buzz continuously until distance change
    while (distance <= CLOSEST_DISTANCE) 
    {
      digitalWrite(buzz, LOW);
      delay(100);
      digitalWrite(buzz, HIGH);
      delay(2);

      digitalWrite(trigPin, LOW);
      delayMicroseconds(2);
      digitalWrite(trigPin, HIGH);
      delayMicroseconds(10);
      digitalWrite(trigPin, LOW);

      duration = pulseIn(echoPin, HIGH);
      distance = (duration * 0.0343) / 2;
    }
  } else 
    {
      // Object is not close, turn off the buzzer
      digitalWrite(buzz, HIGH);
    }
  delay(200);
}

void driving()
{
  // For the joystick we've used, the origin of the axes is in the top left corner
  // The center is around (512, 512), but we've added a margin of error of 10 on both sides, so the interval is (522, 502)

  if (Serial.available() >=0) 
  {
    receivedNumber = Serial.parseInt();
    xAxis = receivedNumber/1000;
    yAxis = receivedNumber%1000;
  }
  if(receivedNumber <= 255255)
  {
    Serial.print("Received Number: ");
    Serial.println(receivedNumber);
  
    if (yAxis < 126) // Going forward
    {
      // Set Motor A backward
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      // Set Motor B backward
      digitalWrite(in3, HIGH);
      digitalWrite(in4, LOW);
      // Map Y values for backward movement to PWM motor speeds
      motorSpeedA = map(yAxis, 127, 0, 0, 250);
      motorSpeedB = map(yAxis, 127, 0, 0, 250);
    } 
    else if (yAxis > 130) // Going backward
    {
      // Set Motor A forward
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      // Set Motor B forward
      digitalWrite(in3, LOW);
      digitalWrite(in4, HIGH);
      // Map Y values for forward movement to PWM motor speeds
      motorSpeedA = map(yAxis, 130, 255, 0, 250);
      motorSpeedB = map(yAxis, 130, 255, 0, 250);
    } 
    else 
    {
      // If the joystick is in the center
      motorSpeedA = 0;
      motorSpeedB = 0;
    }

    // The X axis is used for left/right turning
    if (xAxis < 126) 
    {
      // Map X values for left turn and adjust motor speeds
      int xMapped = map(xAxis, 127, 0, 0, 250);
      motorSpeedA = motorSpeedA - xMapped;
      motorSpeedB = motorSpeedB + xMapped;
      // Make sure we don't have negative speed
      if (motorSpeedA < 50) 
      {
        motorSpeedA = 50;
      }
      if (motorSpeedB > 250) 
      {
        motorSpeedB = 250;
      }
    } 
    else if (xAxis > 130) 
    {
      // Map X values for right turn and adjust motor speeds
      int xMapped = map(xAxis, 130, 255, 0, 250);
      motorSpeedA = motorSpeedA + xMapped;
      motorSpeedB = motorSpeedB - xMapped;
      if (motorSpeedA > 250) 
      {
        motorSpeedA = 250;
      }
      if (motorSpeedB < 50) 
      {
        motorSpeedB = 50;
      }
    }
  // Send PWM signals to Motor A and Motor B
    analogWrite(enA, motorSpeedA);
    analogWrite(enB, motorSpeedB);
  }
}

/*void Party() 
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  motorSpeedA = 250;
  analogWrite(enA, motorSpeedA);
  delay(400);

  analogWrite(Pin1_R, 255); //some kind of orange or yellow I don't remember
  analogWrite(Pin1_G, 155);
  analogWrite(Pin1_B, 0);
        
  analogWrite(Pin2_R, 0); //blue
  analogWrite(Pin2_G, 0);
  analogWrite(Pin2_B, 255);
        
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  motorSpeedA = 250;
  analogWrite(enA, motorSpeedA);
  delay(400);

  analogWrite(Pin1_R, 255); //red
  analogWrite(Pin1_G, 0);
  analogWrite(Pin1_B, 0);
        
  analogWrite(Pin2_R, 0); //green
  analogWrite(Pin2_G, 255);
  analogWrite(Pin2_B, 0);
}

void No_Party() 
{
  motorSpeedA = 0;
  motorSpeedB = 0;
  analogWrite(Pin1_R, 0);
  analogWrite(Pin1_G, 0);
  analogWrite(Pin1_B, 0);
  analogWrite(Pin2_R, 0);
  analogWrite(Pin2_G, 0);
  analogWrite(Pin2_B, 0);
}*/

void loop() 
{
  driving();
  safe();
  delay(65);

  /*byte switchState = partyMode;    
  if((switchState) == HIGH)
    Party();
    else 
    No_Party();*/
  /*if(partyMode == 1)
    Party();
    else 
    No_Party(); */
}