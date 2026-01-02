#include <AlfredoCRSF.h>
#include <HardwareSerial.h>
#include <smorphi_single.h>
#include <ESP32Servo.h>

//RF Reciever PINS (Do Not Change)
#define PIN_RX 4
#define PIN_TX 17 

// Set up / instatntiation of robot and controller objects
HardwareSerial crsfSerial(1);
AlfredoCRSF crsf;
Smorphi_single my_robot;
int Channel1 = 1500;
int Channel2 = 1500;
int Channel3 = 0;
int Channel4 = 0;
int Channel6 = 0;
int Channel5 = 0;
int Channel8 = 0;
int lastChannel6 = 0;
int lastChannel5 = 0;
int lastChannel8 = 0;
String data_received = "";
String data_received_servo = "serv_stop";
String data_received_servo_CW = "serv_stop";
String data_received_servo_CCW = "serv_stop";

//Servo Variables/Pins (Do Not Change)
Servo myservo; 
int pos = 0;
int servoPin = 19;

//Setup and initializations (Will run only once when the robot is enabled)
void setup()
{
  Serial.begin(115200);
  my_robot.BeginSmorphi_single();
  Serial.println("COM Serial initialized");
  Serial.println("The device started, now you can pair it with bluetooth!");
  Wire.begin();
  ESP32PWM::allocateTimer(0);
  myservo.setPeriodHertz(50);
  myservo.attach(servoPin);
  
  crsfSerial.begin(CRSF_BAUDRATE, SERIAL_8N1, PIN_RX, PIN_TX);
  if (!crsfSerial) while (1) Serial.println("Invalid crsfSerial configuration");

  crsf.begin(crsfSerial);
}

void loop()
{

  //Continuously look for controller inputs and provide control actions to robots
  while(true){
    crsf.update();
    Channel1 = map(crsf.getChannel(1), 990, 2010, -100, 100);
    Channel2 = map(crsf.getChannel(2), 990, 2010, -100, 100);
    Channel3 = map(crsf.getChannel(3), 990, 2010, -100, 100);
    Channel4 = map(crsf.getChannel(4), 990, 2010, -100, 100);
    // Channel6 = map(crsf.getChannel(6), 990, 2010, -100, 100);
    Channel5 = map(crsf.getChannel(5), 990, 2010, -100, 100);
    Channel8 = map(crsf.getChannel(8), 990, 2010, -100, 100);
    //Channel1=(crsf.getChannel(1)-1500)/5;
    //Channel2=(crsf.getChannel(2)-1500)/5;
    //Serial.println(Channel4);
    //Serial.println(crsf.getChannel(4));
    data_received = mapJoystickDirection(Channel1, Channel2, Channel4);
    // data_received_servo = mapChannelServo(Channel6); 

    if (Channel6 != lastChannel6) {
      lastChannel6 = Channel6;
      data_received_servo = mapChannelServo(Channel6);
      
      if (data_received_servo == "cw"){
        myservo.write(180);
        Serial.println("Servo CW");
      }
      else if (data_received_servo == "ccw"){
        myservo.write(0);
        Serial.println("Servo CCW");
      }
      else if (data_received_servo == "serv_stop"){
        myservo.write(90);
        Serial.println("Servo STOP");
      }
    }
// Servo CCW Direction
    if (Channel5 != lastChannel5) {
      lastChannel5 = Channel5;
      data_received_servo_CCW = mapChannelServo_CCW(Channel5);
      
      if (data_received_servo_CCW == "ccw"){
        myservo.write(0);
        Serial.println("Servo CCW");
      }
      // else if (data_received_servo == "ccw"){
      //   myservo.write(0);
      //   Serial.println("Servo CCW");
      // }
      else if (data_received_servo_CCW == "serv_stop"){
        myservo.write(90);
        Serial.println("Servo STOP");
      }
    }
// Servo CW Direction
    if (Channel8 != lastChannel8) {
      lastChannel8 = Channel8;
      data_received_servo_CW = mapChannelServo_CW(Channel8);
      
      if (data_received_servo_CW == "cw"){
        myservo.write(180);
        Serial.println("Servo CW");
      }
      // else if (data_received_servo == "ccw"){
      //   myservo.write(0);
      //   Serial.println("Servo CCW");
      // }
      else if (data_received_servo_CW == "serv_stop"){
        myservo.write(90);
        Serial.println("Servo STOP");
      }
    }
// Robot Speed Values    
    //Serial.println(data_received);
  if (data_received == "forwardfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveForward(100);
        data_received = "";
        Serial.print("transmission complete!! ");
        Serial.print("Forward ");
        Serial.println(data_received);
        break;
      // }
  }
       else if (data_received == "forwardmidfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveForward(75);
        data_received = "";
        Serial.print("forwardmidfast ");
        Serial.println(data_received);
        break;
      // }
    }

    else if (data_received == "forwardmidslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveForward(50);
        data_received = "";
        Serial.print("forwardmidslow ");
        Serial.println(data_received);
        break;
      // }
    }

    else if (data_received == "forwardslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveForward(25);
        data_received = "";
        Serial.print("forwardslow ");
        Serial.println(data_received);
        break;
      // }
    }

    else if (data_received == "backwardfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveBackward(100);
        data_received = "";
        Serial.print("backwardfast ");
        Serial.println(data_received);
        break;
      // }
    }
    else if (data_received == "backwardmidfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveBackward(75);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "backwardmidslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveBackward(50);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "backwardslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveBackward(25);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "leftfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveLeft(100);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "leftmidfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveLeft(75);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "leftmidslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveLeft(50);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "leftslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveLeft(25);
        data_received = "";
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        break;
      // }
    }

    else if (data_received == "rightfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveRight(100);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "rightmidfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveRight(75);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "rightmidslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveRight(50);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "rightslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveRight(25);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "upleftfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagUpLeft(100);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "upleftmidfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagUpLeft(75);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "upleftmidslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagUpLeft(50);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "upleftslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagUpLeft(25);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "uprightfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagUpRight(100);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "uprightmidfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagUpRight(75);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "uprightmidslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagUpRight(50);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "uprightslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagUpRight(25);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "downleftfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagDownLeft(100);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "downleftmidfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagDownLeft(75);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "downleftmidslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagDownLeft(50);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "downleftslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagDownLeft(25);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "downrightfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagDownRight(100);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "downrightmidfast"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagDownRight(75);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "downrightmidslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagDownRight(50);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "downrightslow"){
      // if(command.substring(11,12) == "#"){
        my_robot.MoveDiagDownRight(25);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }


    else if (data_received == "pivot_left"){
      // if(command.substring(11,12) == "#"){
        my_robot.CenterPivotLeft(300);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "pivot_right"){
      // if(command.substring(11,12) == "#"){
        my_robot.CenterPivotRight(300);
        
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }
  
    else if (data_received == "st"){
      // if(command.substring(5,6) == "#"){
        my_robot.stopSmorphi_single();
        Serial.print("transmission complete!! ");
        Serial.println(data_received);
        data_received = "";
        break;
      // }
    }

    else if (data_received == "shape_o"||data_received == "shape_i"||data_received == "shape_j"||data_received == "shape_z"||data_received == "shape_s"||data_received == "shape_t"||data_received == "shape_l"){
        Serial.print("only for Smorphi2");
        Serial.println(data_received);
        data_received = "";
        break;
    }

    // else if (data_received_servo == "cw"){
    //   myservo.write(180);
    //   Serial.print("transmission complete!! ");
    //   Serial.println(data_received_servo);
    //   data_received_servo = "";
    // }

    // else if (data_received_servo == "ccw"){
    //   myservo.write(0);
    //   Serial.print("transmission complete!! ");
    //   Serial.println(data_received_servo);
    //   data_received_servo = "";
    // }

    // else if (data_received_servo == "serv_stop"){
    //   myservo.write(90);
    //   Serial.print("transmission complete!! ");
    //   Serial.println(data_received_servo);
    //   data_received_servo = "";
    // }

    my_robot.sm_reset_M1();
    }
    // Must call crsf.update() in loop() to process data
    
    // printChannels();
    Serial.print("Ch6 :");
    Serial.println(Channel6);
    Serial.print("Ch6 Data:");
    Serial.println(data_received_servo);
    Serial.print("Ch5:");
    Serial.println(Channel5);
    Serial.print("Ch5 Data_CCW:");
    Serial.println(data_received_servo_CCW);
    Serial.print("Ch8:");
    Serial.println(Channel8);
    Serial.print("Ch8 Data_CW:");
    Serial.println(data_received_servo_CW);
    
    
}

//The assignment/mapping of joystick values to the robot movements
String mapJoystickDirection(int x, int y, int w) 
{

  double rfloat = sqrt(x * x + y * y);
  int r = int(rfloat);
  int omega= w;
  double thetafloat = atan2(y,x);
  const double pi = 3.14159265359;
  double thetadegrees = thetafloat * 180 / pi;
  int theta = int(thetadegrees);
  int alpha;//=theta;

  if ((x==0) && (y==0)) 
  {
  if(omega>=5){
    return "pivot_right";  
  }
  else if(omega<=-5){
    return "pivot_left";  
  }
  else{
    //Serial.println("hello");
    return "st";
  }
  }

  if (x >= 0 && y >= 0) 
  {
    alpha = theta;
  } 
  else if (x < 0 && y >= 0) 
  {
    alpha = theta;
  } 
  else if (x < 0 && y < 0) 
  {
    alpha =  360+theta;
  } 
  else if (x >= 0 && y < 0) 
  {
    alpha = 360 + theta;
  } 
  else 
  {
    alpha = 0;
  }
  //Serial.print("alpha =  ");
  //Serial.println(alpha);
  //Serial.print(" r =  ");
  //Serial.println(r);
  if (r >= 0 && r < 20) 
  {
  if(omega>=15){
    return "pivot_right";  
  }
  else if(omega<=-15){
    return "pivot_left";  
  }
  else{
    //Serial.println("hello");
    return "st";
  }
  }
 
  else if (r >= 20 && r < 40) 
  {
    if (alpha >= 25 && alpha < 65) 
    {
      return "uprightslow";
    } 
    else if (alpha >= 65 && alpha < 115) 
    {
      return "forwardslow";
    } 
    else if (alpha >= 115 && alpha < 155) 
    {
      return "upleftslow";
    } 
    else if (alpha >= 155 && alpha < 205) 
    {
      return "leftslow";
    } 
    else if (alpha >= 205 && alpha < 245) 
    {
      return "downleftslow";
    } 
    else if (alpha >= 245 && alpha < 295) 
    {
      return "backwardslow";
    } 
    
    else if (alpha >= 295 && alpha < 335) 
    {
      return "downrightslow";
    } 
    else if (alpha >= 335 || alpha < 25) 
    {
      return "rightslow";
    } 
    else 
    {
      return "st";
    }
  } 
  else if (r >= 40 && r < 60) 
  {
    if (alpha >= 25 && alpha < 65) 
    {
      return "uprightmidslow";
    } 
    else if (alpha >= 65 && alpha < 115) 
    {
      return "forwardmidslow";
    } 
    else if (alpha >= 115 && alpha < 155) 
    {
      return "upleftmidslow";
    } 
    else if (alpha >= 155 && alpha < 205) 
    {
      return "leftmidslow";
    } 
    else if (alpha >= 205 && alpha < 245) 
    {
      return "downleftmidslow";
    } 
    else if (alpha >= 245 && alpha < 295) 
    {
      return "backwardmidslow";
    } 
    else if (alpha >= 295 && alpha < 335) 
    {
      return "downrightmidslow";
    } 
    else if (alpha >= 335 || alpha < 25) 
    {
      return "rightmidslow";
    } 
    else 
    {
      return "st";
    }
  } 
  else if (r >= 60 && r <80) 
  {
    if (alpha >= 25 && alpha < 65) 
    {
      return "uprightmidfast";
    } 
    else if (alpha >= 65 && alpha < 115) 
    {
      return "forwardmidfast";
    } 
    else if (alpha >= 115 && alpha < 155) 
    {
      return "upleftmidfast";
    } 
    else if (alpha >= 155 && alpha < 205) 
    {
      return "leftmidfast";
    } 
    else if (alpha >= 205 && alpha < 245) 
    {
      return "downleftmidfast";
    } 
    else if (alpha >= 245 && alpha < 295) 
    {
      return "backwardmidfast";
    } 
    else if (alpha >= 295 && alpha < 335) 
    {
      return "downrightmidfast";
    } 
    else if (alpha >= 335 || alpha < 25) 
    {
      return "rightmidfast";
    } 
    else 
    {
      return "st";
    }
  } 
  else if (r >= 80 && r < 140) 
  {
    if (alpha >= 25 && alpha < 65) 
    {
      return "uprightfast";
    } 
    else if (alpha >= 65 && alpha < 115) 
    {
      return "forwardfast";
    } 
    else if (alpha >= 115 && alpha < 155) 
    {
      return "upleftfast";
    } 
    else if (alpha >= 155 && alpha < 205) 
    {
      return "leftfast";
    } 
    else if (alpha >= 205 && alpha < 245) 
    {
      return "downleftfast";
    } 
    else if (alpha >= 245 && alpha < 295) 
    {
      return "backwardfast";
    } 
    else if (alpha >= 295 && alpha < 335) 
    {
      return "downrightfast";
    } 
    else if (alpha >= 335 || alpha < 25) 
    {
      return "rightfast";
    } 
    else 
    {
      return "st";
    }
  } 
  else 
  {
    return "";
  }

  

}


//Adding SERVO CNTRL PART
String mapChannelServo(int sw){
  if(sw == -99){
    // myservo.write(180);
    return "ccw";
  }
  else if(sw == 0){
    // myservo.write(90);
    return "serv_stop";
  }
  else if(sw == 98){
    // myservo.write(0);
    return "cw";
  }
  // else{
  //   return "";
  // }
}
String mapChannelServo_CW(int sw1){
  if(sw1 == 98){
    // myservo.write(180);
    return "cw";
  }
  else if(sw1 == -99){
    // myservo.write(90);
    return "serv_stop";
  }
  // else if(sw == 98){
  //   // myservo.write(0);
  //   return "cw";
  // }
  // else{
  //   return "";
  // }
}

String mapChannelServo_CCW(int sw2){
  if(sw2 == 98){
    // myservo.write(180);
    return "ccw";
  }
  else if(sw2 == -99){
    // myservo.write(90);
    return "serv_stop";
  }
  // else if(sw == 98){
  //   // myservo.write(0);
  //   return "cw";
  // }
  // else{
  //   return "";
  // }
}


//Use crsf.getChannel(x) to get us channel values (1-16).
void printChannels()
{
  for (int ChannelNum = 1; ChannelNum <= 16; ChannelNum++)
  {
    Serial.print(crsf.getChannel(ChannelNum));
    Serial.print(", ");
  }
  Serial.println(" ");
}
