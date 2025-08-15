// #include <Servo.h>
#include <EEPROM.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_SSD1306.h>
#include "Logo.h"
#include "servo.h"

#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

#define OLED_SDA 19
#define OLED_SCL 18
#define WHITE SH110X_WHITE
#define BLACK SH110X_BLACK
#define i2c_Address 0x3C  //initialize with the I2C addr 0x3C Typically eBay OLED's

//////////////////////////////////// LCD SH1106G ////////////////////////////////////
// #define OLED_RESET 4     //   QT-PY / XIAO
// Adafruit_SH1106G lcd = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
//////////////////////////////////// LCD SSD1306 ////////////////////////////////////
#define OLED_RESET -1     //   QT-PY / XIAO
Adafruit_SSD1306 lcd(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define PIN_ADC_BUTTON  A0
#define led_ok          44
#define led_up          43
#define led_down        42
#define led_fr          16
#define led_fl          8
#define buzz            A6
// #define PIN_EN_SENSOR   17
#define led_encL        5
#define led_encR        6
#define encL            4
#define encR            7

#define PIN_PWM_L       14
#define PIN_MOTOR_L     9
#define PIN_PWM_R       15
#define PIN_MOTOR_R     11
#define PIN_PWM_FAN     12
#define PIN_MOTOR_FAN   10

#define PID_0 0
#define PID_1 1
#define PID_2 2
#define PID_3 3
#define PID_4 4
#define PID_5 5

#define next  step()
#define HITAM 0
#define hitam 0
#define BLACK 0
#define black 0
#define PUTIH 1
#define putih 1
#define WHITE 1
#define white 1
#define FRONT 0
#define front 0
#define REAR  1
#define rear  1
#define OFF   0
#define ON    1

#define motor_pro     0
#define motor_profast 1

#define mazesolving   0
#define transporter   1
#define gathering     2
#define fire_fighting 3

#define sl1         10
#define sl          11
#define sl2         11
#define sl3         12
#define sl4         13
#define slx         14

#define sr1         15
#define sr          16
#define sr2         16
#define sr3         17
#define sr4         18
#define srx         19

#define sf1         20
#define sf          21
#define sf2         21
#define sf3         22
#define sfx         23

#define ss1         24
#define ss2         25
#define ss3         26
#define ss4         27
#define ss5         28
#define ss6         29
#define ss7         30
#define ss8         31

#define fl1         32
#define fl          33
#define fl2         33
#define fl3         34
#define fl4         35
#define flx         36

#define fr1         37
#define fr          38
#define fr2         38
#define fr3         39
#define fr4         40
#define frx         41

#define ff1         42
#define ff          43
#define ff2         43
#define ff3         44
#define ffx         45

#define fs1         46
#define fs2         47
#define fs3         48
#define fs4         49
#define fs5         50
#define fs6         51
#define fs7         52
#define fs8         53

const int sens_front[8]={40,39,41,22,23,25,24,38};
const int sens_rear[8]={36,30,31,32,35,34,33,37};

char buff[100];
char* team_name;
char set=0;
float volt_baterai,volt_stepup,keliling_roda;
unsigned int btn_adc,counter_enc[2];
int counterL,counterR,cmL=0,cmR=0;
bool data_sens[8],sens[4],data_enc[4],data_enc_new[4],Line,motor_type,flag_sensor=0,set_ok=0,flag_ok=0;

byte NUM_PID,sensbelok,SpeedRem,fwdL,fwdR,bwdL,bwdR,max_turn_speed;
byte mode,menu=0;
int spd,first_Speed,speed_Throttle,time_Throttle,counter_Throttle=1,flag_start=0,flag_step=0,flag_stop=0;
int spd_ki,spd_ka;
double P=0,D=0,Err=0,lastError=0;
unsigned long lastmillis,lastProcess=0;
int timers=0,period=1,old_time=0,reset_timer,lastmsg_finish;

//Kalibrasi Belok
float belok_kiri,belok_kanan,belok2_kiri,belok2_kanan;

//Error dari garis
int Error,time_error;
bool kondisi_error;

struct dataEEPROM {
  unsigned int LIMIT_VALUE_SENSOR[14];
  int I;
  byte Kp[6];
  byte Kd[6];
  byte Ki[6];
  byte DT[6];
  byte PMax[6];
  byte PMin[6];
};
dataEEPROM eep;

//TIMER
void run_timer() {
  if (reset_timer == 1) {
    old_time = millis();
    reset_timer = 0;
  }
  timers = (millis() - old_time) / period;
}
void tampil_logo_xrobo(int lama_tampil) {
  lcd.drawBitmap(0, 0, xrobo, 128, 64, 1);
  lcd.display();
  delay(lama_tampil);
  lcd.clearDisplay();
}
void setTeamName(char* name) {
  team_name=name;
}
void setMotorType(bool type) {
  motor_type=type;
}
void setLineFailure(bool mode,int err) {
  kondisi_error=mode;
  Error=err;
}
void setMaxTurnSpeed(byte Speed) {
  max_turn_speed=Speed;
}
void setDiameterRoda(float diameter) {
  keliling_roda=(3.14*diameter)/22; //16 / 48
}
void setSpeedRem(byte Speed) {
  SpeedRem=Speed;
}
void setKalibrasiBelok(float Speed_kiri,float Speed_kanan) {
  belok_kiri=Speed_kiri;
  belok_kanan=Speed_kanan;
}
void setKalibrasiBelok2(float Speed_kiri,float Speed_kanan) {
  belok2_kiri=Speed_kiri;
  belok2_kanan=Speed_kanan;
}
void ffspeed(unsigned char motorkiri,unsigned char motorkanan) {
  fwdL=motorkiri;
  fwdR=motorkanan;
}
void bbspeed(unsigned char motorkiri,unsigned char motorkanan) {
  bwdL=motorkiri;
  bwdR=motorkanan;
}
void setMode(byte opsi) {
  if(opsi==0) {}//Mazesolving
  else if(opsi==1) {}//Transporter
  else if(opsi==2) {}//Gathering
  else if(opsi==3) {}//Fire Fighting
}
void setMotorFan(byte FF) {
  if (FF == 0) {
    digitalWrite(PIN_PWM_FAN, HIGH);
    digitalWrite(PIN_MOTOR_FAN, HIGH);
  }
  else {
    analogWrite(PIN_PWM_FAN, 255 - FF);
    digitalWrite(PIN_MOTOR_FAN, HIGH);
  }
}
void setMotor(int Speed_kiri, int Speed_kanan) {
  int LL,RR;
  if(flag_sensor==FRONT) {LL=Speed_kiri;RR=Speed_kanan;}
  else {LL=-Speed_kanan;RR=-Speed_kiri;}
  int fwdLL=map(LL,0,255,0,255-fwdL);
  int bwdLL=map(LL,-255,0,-255+bwdL,0);
  int fwdRR=map(RR,0,255,0,255-fwdR);
  int bwdRR=map(RR,-255,0,-255+bwdR,0);
  if(LL == 0) {
    digitalWrite(PIN_PWM_L, HIGH);
    digitalWrite(PIN_MOTOR_L, HIGH);
  }
  else if(LL > 0) {
    analogWrite(PIN_PWM_L, 255 - fwdLL);
    digitalWrite(PIN_MOTOR_L, LOW);
  }
  else {
    analogWrite(PIN_PWM_L, 255 + bwdLL);
    digitalWrite(PIN_MOTOR_L, HIGH);
  }
  if(RR == 0) {
    digitalWrite(PIN_PWM_R, HIGH);
    digitalWrite(PIN_MOTOR_R, HIGH);
  }
  else if(RR > 0) {
    analogWrite(PIN_PWM_R, 255 - fwdRR);
    digitalWrite(PIN_MOTOR_R, HIGH);
  }
  else{
    analogWrite(PIN_PWM_R, 255 + bwdRR);
    digitalWrite(PIN_MOTOR_R, LOW);
  }
}
void readEncoder() {
  sens[0]=digitalRead(encL);
  sens[1]=digitalRead(encR);
  // sens[2]=digitalRead(enc_rl);
  // sens[3]=digitalRead(enc_rr);
  for(byte i=0;i<2;i++) {
    if(sens[i]==HIGH) {data_enc[i]=1;}
    else {data_enc[i]=0;}
    
    if(data_enc_new[i]!=data_enc[i]) {
      if(data_enc_new[i]==1) {counter_enc[i]++;}
      data_enc_new[i]=data_enc[i];
    }
  }
}
int readSensor() {
  int dataSensorBit = 0b00000000;
  for(byte i = 0; i < 8; i++) {
    if(flag_sensor==FRONT) {  //Front
      if(digitalRead(sens_front[i]) == LOW) {
        dataSensorBit = dataSensorBit + (0b10000000 >> i);
        data_sens[i]=0;
      }
      else {data_sens[i]=1;}
      if(Line == PUTIH) {data_sens[i]=1-data_sens[i];}
    }
    else {                    //Rear
      if(digitalRead(sens_rear[i]) == LOW) {
        dataSensorBit = dataSensorBit + (0b10000000 >> i);
        data_sens[i]=0;
      }
      else {data_sens[i]=1;}
      if(Line == PUTIH) {data_sens[i]=1-data_sens[i];}
    }
  }
  int bufBitSensor = 0b11111111;
  if(Line == PUTIH) {bufBitSensor = 0b11111111 - dataSensorBit;}
  else {bufBitSensor = dataSensorBit;}
  return bufBitSensor;
}
void displaySensor() {
  int sensFront = 0b00000000;
  int sensRear = 0b00000000;
  for(byte i = 0; i < 8; i++) {
    if(digitalRead(sens_front[i]) == LOW) {
      sensFront = sensFront + (0b10000000 >> i);
    }
    if(digitalRead(sens_rear[i]) == LOW) {
      sensRear = sensRear + (0b00000001 << i);
    }
  }
  // int sensFront = readSensorFront();
  // int sensRear = readSensorRear();
  for(byte i = 0; i < 4; i++) {
    if((sensFront << i) & 0b10000000) {lcd.fillRoundRect(39 + (6 * i), 0, 5, 11, 0, WHITE);}  //Front
    else {
      lcd.fillRoundRect(39 + (6 * i), 0, 5, 11, 0, BLACK);
      lcd.fillRoundRect(39 + (6 * i), 0 + 11 - 1, 5, 1, 0, WHITE);
    }
    if((sensRear << i) & 0b10000000) {lcd.fillRoundRect(39 + (6 * i), 53, 5, 11, 0, WHITE);}  //Rear
    else {
      lcd.fillRoundRect(39 + (6 * i), 53, 5, 11, 0, BLACK);
      lcd.fillRoundRect(39 + (6 * i), 53 + 11 - 1, 5, 1, 0, WHITE);
    }
  }
  for(byte i = 4; i < 8; i++) {
    if((sensFront << i) & 0b10000000) {lcd.fillRoundRect(41 + (6 * i), 0, 5, 11, 0, WHITE);}  //Front
    else {
      lcd.fillRoundRect(41 + (6 * i), 0, 5, 11, 0, BLACK);
      lcd.fillRoundRect(41 + (6 * i), 0 + 11 - 1, 5, 1, 0, WHITE);
    }
    if((sensRear << i) & 0b10000000) {lcd.fillRoundRect(41 + (6 * i), 53, 5, 11, 0, WHITE);}  //Rear
    else {
      lcd.fillRoundRect(41 + (6 * i), 53, 5, 11, 0, BLACK);
      lcd.fillRoundRect(41 + (6 * i), 53 + 11 - 1, 5, 1, 0, WHITE);
    }
  }
}
void PID(byte num) {
    NUM_PID=num;
}
void readEEPROM() {
  EEPROM.get(0, eep);
}
void writeEEPROM() {
  EEPROM.put(0, eep);
}
void followLine(int Speed) {
  unsigned long current_millis = millis();
  if(current_millis - lastProcess > eep.DT[NUM_PID]) {
    double deltaTime = (current_millis - lastProcess) / 1000.000;
    lastProcess = millis();
    switch (readSensor()) {
      case 0b00011000:  Err = 0;  time_error=0; break;

      case 0b00010000:  Err=1;    time_error=0; break;
      case 0b00110000:  Err=2;    time_error=0; break;
      case 0b00100000:  Err=3;    time_error=0; break;
      case 0b01100000:  Err=5;    time_error=0; break;
      case 0b01000000:  Err=8;    time_error=0; break;
      case 0b11000000:  Err=11;   time_error=0; break;
      case 0b10000000:  Err=13;   time_error=0; break;

      case 0b00001000:  Err=-1;   time_error=0; break;
      case 0b00001100:  Err=-2;   time_error=0; break;
      case 0b00000100:  Err=-3;   time_error=0; break;
      case 0b00000110:  Err=-5;   time_error=0; break;
      case 0b00000010:  Err=-8;   time_error=0; break;
      case 0b00000011:  Err=-11;  time_error=0; break;
      case 0b00000001:  Err=-13;  time_error=0; break;

      case 0b00000000:            time_error++; break;
    }
    P = Err * (double)eep.Kp[NUM_PID] * (-eep.I);
    D = ((Err - lastError) * (double)eep.Kd[NUM_PID]) / deltaTime * (-eep.I);

    lastError = Err;
    int moveVal = (int)P + (int)D;
    int moveLeft = Speed - moveVal;
    int moveRight = Speed + moveVal;
    if(moveLeft < -eep.PMin[NUM_PID]) moveLeft = -eep.PMin[NUM_PID];
    if(moveLeft > eep.PMax[NUM_PID]) moveLeft = eep.PMax[NUM_PID];
    if(moveRight < -eep.PMin[NUM_PID]) moveRight = -eep.PMin[NUM_PID];
    if(moveRight > eep.PMax[NUM_PID]) moveRight = eep.PMax[NUM_PID];
    setMotor(moveLeft, moveRight);
    if(kondisi_error==ON){if(time_error>Error){setMotor(0,0);digitalWrite(buzz,HIGH);delay(100);digitalWrite(buzz,LOW);delay(100);}}
  }
}

void motor(int Speed_kiri, int Speed_kanan, long timer) {
  if(flag_step==2){next;}
  if(Speed_kiri>200) {Speed_kiri=200;}
  else if(Speed_kiri<-200) {Speed_kiri=-200;}
  if(Speed_kanan>200) {Speed_kanan=200;}
  else if(Speed_kanan<-200) {Speed_kanan=-200;}
  
  setMotor(Speed_kiri, Speed_kanan);
  delay(timer);
  // if(StepDelay>0){motor(0,0,StepDelay);}
}
void motorcm(int Speed_kiri, int Speed_kanan, int distance) {  
  if(flag_step==2){next;}
  if(Speed_kiri>200) {Speed_kiri=200;}
  else if(Speed_kiri<-200) {Speed_kiri=-200;}
  if(Speed_kanan>200) {Speed_kanan=200;}
  else if(Speed_kanan<-200) {Speed_kanan=-200;}
  int jarak=distance/keliling_roda;
  readSensor();
  counter_enc[0]=0;counter_enc[1]=0;
  setMotor(Speed_kiri, Speed_kanan);
  while (1) {    
    readEncoder();
    if((counter_enc[0] > jarak) || (counter_enc[1] > jarak)){break;}
  }
  // if(StepDelay>0) {motor(0,0,StepDelay);}
}
void belok(int degree) {
  if(flag_step==2){next;}
  int jarak,Speed=150;
  if(degree>180) degree=180;
  else if(degree<-180) degree=-180;
  if(degree>0 && degree<=180) {jarak=degree/keliling_roda/belok_kanan;}
  else if(degree<0 && degree>=-180) {jarak=(degree*-1)/keliling_roda/belok_kiri;}
  counter_enc[0]=0;counter_enc[1]=0;

  if(degree>0){setMotor(150,-150);flag_stop=1;}
  else{setMotor(-150,150);flag_stop=2;}
  while (1) {
    readEncoder();
    if((counter_enc[0] > jarak) || (counter_enc[1] > jarak)) {break;}
  }
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void belok2(int degree) {
  if(flag_step==2){next;}
  if(degree>180) degree=180;
  else if(degree<-180) degree=-180;
  
  if(degree>0){setMotor(150,-150);delay(degree*belok2_kanan);flag_stop=1;}
  else{setMotor(-150,150);delay(degree*(-belok2_kiri));flag_stop=2;}
}
void test_belok() {
  delay(500);
  belok(90);motor(-100,100,2);motor(0,0,2000);
  belok(90);motor(-100,100,2);motor(0,0,2000);
  belok(-90);motor(100,-100,2);motor(0,0,2000);
  belok(-90);motor(100,-100,2);setMotor(0,0);
}
void test_belok2() {
  delay(500);
  belok2(90);motor(-100,100,2);motor(0,0,2000);
  belok2(90);motor(-100,100,2);motor(0,0,2000);
  belok2(-90);motor(100,-100,2);motor(0,0,2000);
  belok2(-90);motor(100,-100,2);setMotor(0,0);
}
void sensor(bool pilih_sensor) {
  if(flag_step==2){next;}
  flag_sensor=pilih_sensor;
}
void linecolor(bool color) {
  if(flag_step==2){next;}
  Line=color;
}
void Ssensor(unsigned char ssensor,byte Speed) {
  readSensor();
  if(ssensor==sl1 || ssensor==fl1 || ssensor==ss1 || ssensor==fs1) {
    while(data_sens[0]==0){followLine(Speed);}
    while(data_sens[0]==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fl1 || ssensor==fs1){while(data_sens[0]==0){followLine(Speed);}}
  }
  else if(ssensor==sl2 || ssensor==fl2) {
    while(data_sens[0]==0){followLine(Speed);}
    while((data_sens[0] || data_sens[1])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fl2){while((data_sens[0] || data_sens[1])==0){followLine(Speed);}}
  }
  else if(ssensor==sl3 || ssensor==fl3) {
    while(data_sens[0]==0){followLine(Speed);}
    while((data_sens[0] || data_sens[1] || data_sens[2])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fl3){while((data_sens[0] || data_sens[1] || data_sens[2])==0){followLine(Speed);}}
  }
  else if(ssensor==sl4 || ssensor==fl4) {
    while(data_sens[0]==0){followLine(Speed);}
    while((data_sens[0] || (data_sens[2] && data_sens[3] && data_sens[4]))==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fl4){while((data_sens[0] && (data_sens[2] || data_sens[3] || data_sens[4]))==0){followLine(Speed);}}
  }
  else if(ssensor==slx || ssensor==flx) {
    while(data_sens[0]==0){followLine(Speed);}
    while((data_sens[0] && data_sens[1])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==flx){while((data_sens[0] || data_sens[1])==0){followLine(Speed);}}
  }
  else if(ssensor==sr1 || ssensor==fr1 || ssensor==ss8 || ssensor==fs8) {
    while(data_sens[7]==0){followLine(Speed);}
    while(data_sens[7]==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fr1 || ssensor==fs8){while(data_sens[7]==0){followLine(Speed);}}
  }
  else if(ssensor==sr2 || ssensor==fr2) {
    while(data_sens[7]==0){followLine(Speed);}
    while((data_sens[6] || data_sens[7])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fr2){while((data_sens[6] || data_sens[7])==0){followLine(Speed);}}
  }
  else if(ssensor==sr3 || ssensor==fr3) {
    while(data_sens[7]==0){followLine(Speed);}
    while((data_sens[5] || data_sens[6] || data_sens[7])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fr3){while((data_sens[5] || data_sens[6] || data_sens[7])==0){followLine(Speed);}}
  }
  else if(ssensor==sr4 || ssensor==fr4) {
    while(data_sens[7]==0){followLine(Speed);}
    while((data_sens[7] || (data_sens[3] && data_sens[4] && data_sens[5]))==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fr4){while((data_sens[7] && (data_sens[3] || data_sens[4] || data_sens[5]))==0){followLine(Speed);}}
  }
  else if(ssensor==srx || ssensor==frx) {
    while(data_sens[7]==0){followLine(Speed);}
    while((data_sens[6] && data_sens[7])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==frx){while((data_sens[6] || data_sens[7])==0){followLine(Speed);}}
  }
  else if(ssensor==sf1 || ssensor==ff1) {
    while((data_sens[0] && data_sens[7])==0){followLine(Speed);}
    while((data_sens[0] || data_sens[7])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==ff1){while((data_sens[0] && data_sens[7])==0){followLine(Speed);}}
  }
  else if(ssensor==sf2 || ssensor==ff2) {
    while((data_sens[0] && data_sens[7])==0){followLine(Speed);}
    while((data_sens[1] || data_sens[6])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==ff2){while((data_sens[1] && data_sens[6])==0){followLine(Speed);}}
  }
  else if(ssensor==sf3 || ssensor==ff3) {
    while((data_sens[0] && data_sens[7])==0){followLine(Speed);}
    while((data_sens[0] || data_sens[1] || data_sens[6] || data_sens[7])==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==ff3){while((data_sens[0] && data_sens[1] && data_sens[6] && data_sens[7])==0){followLine(Speed);}}
  }
  else if(ssensor==sfx || ssensor==ffx) {
    while((data_sens[0] && data_sens[7])==0){followLine(Speed);}
    while(((data_sens[0] && data_sens[1]) || (data_sens[6] && data_sens[7]))==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==ffx){while(((data_sens[0] || data_sens[1]) && (data_sens[6] || data_sens[7]))==0){followLine(Speed);}}
  }
  else if(ssensor==ss2 || ssensor==fs2) {
    while(data_sens[1]==0){followLine(Speed);}
    while(data_sens[1]==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fs2){while(data_sens[1]==0){followLine(Speed);}}
  }
  else if(ssensor==ss3 || ssensor==fs3) {
    while(data_sens[2]==0){followLine(Speed);}
    while(data_sens[2]==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fs3){while(data_sens[2]==0){followLine(Speed);}}
  }
  else if(ssensor==ss4 || ssensor==fs4) {
    while(data_sens[3]==0){followLine(Speed);}
    while(data_sens[3]==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fs4){while(data_sens[3]==0){followLine(Speed);}}
  }
  else if(ssensor==ss5 || ssensor==fs5) {
    while(data_sens[4]==0){followLine(Speed);}
    while(data_sens[4]==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fs5){while(data_sens[4]==0){followLine(Speed);}}
  }
  else if(ssensor==ss6 || ssensor==fs6) {
    while(data_sens[5]==0){followLine(Speed);}
    while(data_sens[5]==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fs6){while(data_sens[5]==0){followLine(Speed);}}
  }
  else if(ssensor==ss7 || ssensor==fs7) {
    while(data_sens[6]==0){followLine(Speed);}
    while(data_sens[6]==1){followLine(Speed);}digitalWrite(buzz,HIGH);
    if(ssensor==fs7){while(data_sens[6]==0){followLine(Speed);}}
  }
}
void linedelay(byte Speed, long timer, int remm) {
  if(flag_step==2){next;}
  long lastmsg = millis();
  while (1) {
    followLine(Speed);
    if ((millis() - lastmsg) > timer) break;
  }
  if(remm>0) {setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0) {setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void linecm(byte Speed,int distance,int remm) {
  if(flag_step==2){next;}
  int jarak=distance/keliling_roda;
  readSensor();
  counter_enc[0]=0;counter_enc[1]=0;
  while (1) {
    readEncoder();
    followLine(Speed);
    if((counter_enc[0] > jarak) || (counter_enc[1] > jarak)) {break;}
  }
  if(remm>0) {flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0) {flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
}
void linecm2(byte Speed,int distance,int remm) {
  if(flag_step==2){next;}
  float jarak;
  long timer_akhir=0,lastmsg = millis();
  if(Speed>=0 && Speed<=50){timer_akhir=map(Speed,0,50,54200,18800);}          //50
  else if(Speed>=51 && Speed<=100){timer_akhir=map(Speed,51,100,18800,9700);}  //100
  else if(Speed>=101 && Speed<=150){timer_akhir=map(Speed,101,150,9700,6700);} //150
  else if(Speed>=151 && Speed<=200){timer_akhir=map(Speed,151,200,6700,5500);} //200
  else if(Speed>=201 && Speed<=255){timer_akhir=map(Speed,201,255,5500,5000);} //255
  jarak=map(distance,0,1000,0,timer_akhir);
  
  while (1) {
    followLine(Speed);
    if((millis() - lastmsg) > jarak) break;
  }
  if(remm>0){setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
  
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void lostline(byte Speed,int remm) {
  if(flag_step==2){next;}
  int datasensor;
  datasensor=readSensor();
  while(datasensor != 0b00000000) {datasensor=readSensor();followLine(Speed);}digitalWrite(buzz,HIGH);

  if(remm>0) {motor(-SpeedRem,-SpeedRem,remm);}
  else if(remm<0) {motor(SpeedRem,SpeedRem,remm*-1);}
  digitalWrite(buzz,LOW);
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void lostline2(byte Speed,int remm,int missing) {
  if(flag_step==2){next;}
  int datasensor;
  
  datasensor=readSensor();
  while(datasensor != 0b00000000) {datasensor=readSensor();followLine(Speed);}digitalWrite(buzz,HIGH);
  motor(Speed,Speed,missing);

  if(remm>0) {setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0) {setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
  digitalWrite(buzz,LOW);
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void findline(int Speed_kiri,int Speed_kanan,int remm) {
  if(flag_step==2){next;}
  if(Speed_kiri>200) {Speed_kiri=200;}
  else if(Speed_kiri<-200) {Speed_kiri=-200;}
  if(Speed_kanan>200) {Speed_kanan=200;}
  else if(Speed_kanan<-200) {Speed_kanan=-200;}

  if(flag_step==2){next;}
  readSensor();
  while(data_sens[0]==1 && data_sens[1]==1 && data_sens[2]==1 && data_sens[3]==1 && data_sens[4]==1 && data_sens[5]==1 && data_sens[6]==1 && data_sens[7]==1) {readSensor();setMotor(Speed_kiri,Speed_kanan);}
  digitalWrite(buzz,HIGH);

  if(remm>0) {setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0) {setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
  digitalWrite(buzz,LOW);
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void line(unsigned char ssensor,byte Speed,int remm) {
  if(flag_step==2){next;}
  Ssensor(ssensor,Speed);

  if(remm>0) {setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0) {setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
  digitalWrite(buzz,LOW);
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void linecount(byte count,unsigned char ssensor,byte Speed,int remm) {
  if(flag_step==2){next;}
  byte Xcount=0;
  while(Xcount<count) {
    Ssensor(ssensor,Speed);
    digitalWrite(buzz,LOW);
    Xcount++;
  }
  if(remm>0) {setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0 ){setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  digitalWrite(buzz,LOW);
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void linesoft(unsigned char ssensor,byte Speedfast,int remm,int distance) {
  linecm(Speedfast,distance,0);
  Ssensor(ssensor,Speedfast/2);

  if(remm>0) {setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0) {setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
  digitalWrite(buzz,LOW);
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void linesoft2(unsigned char ssensor,byte Speedfast,int remm,int distance,byte Speedslow) {
  linecm(Speedfast,distance,0);
  Ssensor(ssensor,Speedslow);

  if(remm>0) {setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0) {setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
  digitalWrite(buzz,LOW);
  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}

void left_normal(byte Speed_kiri,byte Speed_kanan,int remm) {
  if(flag_step==2){next;}
  byte flag_err=0;
  if(Speed_kiri>max_turn_speed){Speed_kiri=max_turn_speed;}
  if(Speed_kanan>max_turn_speed){Speed_kanan=max_turn_speed;}

  readSensor();
  while(data_sens[0]==0) {readSensor();setMotor(-Speed_kiri,Speed_kanan);}                                //0 == baground
  while(1) {
    readSensor();
    if(flag_err==0) {
      setMotor(-Speed_kiri,Speed_kanan);
      if((data_sens[0] || data_sens[sensbelok])==0) {flag_err=1;}                                         //0 dan sensbelok == line
      else if(data_sens[0]==0) {setMotor(-Speed_kiri/2,Speed_kanan/2);break;}                             //0 == line
    }
    else if(flag_err==1) {
      setMotor(-Speed_kiri/10,Speed_kanan/10);
      if((data_sens[0] && data_sens[sensbelok])==1) {flag_err=2;}                                         //0 dan sensbelok == baground
      else if(data_sens[0]==0 && data_sens[sensbelok]==1) {setMotor(-Speed_kiri/2,Speed_kanan/2);break;}  //0 == line dan sensbelok == baground
    }
    else if(flag_err==2) {
      if(data_sens[0]==0) {setMotor(-Speed_kiri/2,Speed_kanan/2);break;}                                  //0 == line
      else if(data_sens[sensbelok]==0) {break;}                                                           //sensbelok == line
    }
  }
  readSensor();
  while(data_sens[sensbelok]==1) {readSensor();}

  if(remm>0) {setMotor(SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0) {setMotor(-SpeedRem,SpeedRem);delay(remm*-1);}

  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void right_normal(byte Speed_kiri,byte Speed_kanan,int remm) {
  if(flag_step==2){next;}
  byte flag_err=0;
  if(Speed_kiri>max_turn_speed){Speed_kiri=max_turn_speed;}
  if(Speed_kanan>max_turn_speed){Speed_kanan=max_turn_speed;}

  readSensor();
  while(data_sens[7]==0) {readSensor();setMotor(Speed_kiri,-Speed_kanan);}                                //0 == baground
  readSensor();
  while(1) {
    readSensor();
    if(flag_err==0) {
      setMotor(Speed_kiri,-Speed_kanan);
      if((data_sens[7] || data_sens[sensbelok])==0) {flag_err=1;}                                         //0 dan sensbelok == line
      else if(data_sens[7]==0) {setMotor(Speed_kiri/2,-Speed_kanan/2);break;}                             //0 == line
    }
    else if(flag_err==1) {
      setMotor(Speed_kiri/10,-Speed_kanan/10);
      if((data_sens[7] && data_sens[sensbelok])==1) {flag_err=2;}                                         //0 dan sensbelok == baground
      else if(data_sens[7]==0 && data_sens[sensbelok]==1) {setMotor(Speed_kiri/2,-Speed_kanan/2);break;}  //0 == line dan sensbelok == baground
    }
    else if(flag_err==2) {
      if(data_sens[7]==0) {setMotor(Speed_kiri/2,-Speed_kanan/2);break;}                                  //0 == line
      else if(data_sens[sensbelok]==0) {break;}                                                           //sensbelok == line
    }
  }
  readSensor();
  while(data_sens[sensbelok]==1) {readSensor();}

  if(remm>0) {setMotor(-SpeedRem,SpeedRem);delay(remm);}
  else if(remm<0) {setMotor(SpeedRem,-SpeedRem);delay(remm*-1);}

  // if(StepDelay>0){setMotor(0,0);delay(StepDelay);}
}
void left(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=1;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left1(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=0;
  left_normal(Speed_kiri,Speed_kanan,remm); 
}
void left2(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=1;
  left_normal(Speed_kiri,Speed_kanan,remm); 
}
void left3(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=2;
  left_normal(Speed_kiri,Speed_kanan,remm); 
}
void left4(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=3;
  left_normal(Speed_kiri,Speed_kanan,remm); 
}
void left5(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=4;
  left_normal(Speed_kiri,Speed_kanan,remm); 
}
void left6(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=5;
  left_normal(Speed_kiri,Speed_kanan,remm); 
}
void left7(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=6;
  left_normal(Speed_kiri,Speed_kanan,remm); 
}
void left8(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=7;
  left_normal(Speed_kiri,Speed_kanan,remm); 
}
void right(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=6;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void right1(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=0;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void right2(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=1;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void right3(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=2;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void right4(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=3;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void right5(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=4;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void right6(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=5;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void right7(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=6;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void right8(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=7;
  right_normal(Speed_kiri,Speed_kanan,remm); 
}
void centerline() {
  if(flag_step==2){next;}
  int datasensor,waktu=0;
  while(1) {
    datasensor=readSensor();
    if(data_sens[3]==0 && data_sens[4]==0){break;}
    else if(data_sens[3]==0){setMotor(-25,25);waktu=0;}
    else if(data_sens[4]==0){setMotor(25,-25);waktu=0;}

    else if(data_sens[2]==0){setMotor(-50,50);waktu=0;}
    else if(data_sens[5]==0){setMotor(50,-50);waktu=0;}

    else if(data_sens[1]==0){setMotor(-100,100);waktu=0;}
    else if(data_sens[6]==0){setMotor(100,-100);waktu=0;}

    else if(data_sens[0]==0){setMotor(-200,200);waktu=0;}
    else if(data_sens[7]==0){setMotor(200,-200);waktu=0;}
    else if(datasensor == 0b00000000){waktu++;}
    if(waktu>200){break;}
  }
}

void rem(int timer) {
  setMotor(0,0);
  delay(timer);
}
void step() {
  if(flag_step==0 || flag_step==2) {
    digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
    digitalWrite(buzz,LOW);
    setMotor(0,0);
    while(1) {
      btn_adc = analogRead(PIN_ADC_BUTTON);
      displaySensor();

      if(btn_adc > 650 && btn_adc < 750) {
        digitalWrite(led_ok, HIGH);
        while(btn_adc > 650 && btn_adc < 750) {
          btn_adc = analogRead(PIN_ADC_BUTTON);
          lcd.setCursor(22, 10);
          lcd.print("Ready Position");
          lcd.setCursor(22, 35);
          lcd.print("Release button");
          lcd.setCursor(28, 45);
          lcd.print("to RUN Robot");

          lcd.display();
          lcd.clearDisplay();
        }
        digitalWrite(led_ok, LOW);
        lcd.clearDisplay();
        lcd.drawBitmap(0, 0, xrobo, 128, 64, 1);
        lcd.display();
        break;
      }
      lcd.display();
      lcd.clearDisplay();
    }
    


  // if(flag_step==0 || flag_step==2) {
  //   setMotorFan(0);
  //   flag_start=1;
  //   digitalWrite(buzz,LOW);
  //   if(flag_stop==1){setMotor(-150,150);delay(6);}
  //   else if(flag_stop==2){setMotor(150,-150);delay(6);}
  //   flag_stop=0;
  //   setMotor(0,0);
  //   while (1) {
  //     btn_adcR = analogRead(PIN_ADC_BUTTON_R);
  //     displaySensor();
  //     lcd.drawRoundRect(50, 0, 78, 13, 3, WHITE);
  //     lcd.setCursor(89, 0 + 3);
  //     lcd.print("CANCEL");
  //     lcd.fillTriangle(
  //       85, 51 + 3,
  //       85, 51 + 3 + 6,
  //       85 - 3, 51 + 3 + 3, WHITE);
  //     lcd.setCursor(62, 0 + 3);
  //     lcd.print("Run");

  //     if (btn_adcR > 450) {
  //       while (btn_adcR > 450) {
  //         btn_adcR = analogRead(PIN_ADC_BUTTON_R);
  //         lcd.setCursor(22, 10);
  //         lcd.print("Ready Position");
  //         lcd.setCursor(22, 35);
  //         lcd.print("Release button");
  //         lcd.setCursor(28, 45);
  //         lcd.print("to RUN Robot");
  //         digitalWrite(led_timer, HIGH);

  //         lcd.display();
  //         lcd.clearDisplay();
  //       }
  //       lcd.clearDisplay();
  //       lcd.drawBitmap(0, 0, xmega_pro, 128, 64, 1);
  //       lcd.display();
  //       digitalWrite(led_timer,LOW);digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
  //       break;
  //     }
  //     lcd.display();
  //     lcd.clearDisplay();
  //   }
  //   lastmillis=millis();counter_Throttle=1;flag_start=0;
  // }
  }
}
void encoderL() {  
  sens[0]=digitalRead(encL);
  if(sens[0]==HIGH){digitalWrite(led_encL,HIGH);counterL++;}
  else {digitalWrite(led_encL,LOW);}
  cmL=keliling_roda*counterL;
}
void encoderR() {
  sens[1]=digitalRead(encR);
  if(sens[1]==HIGH){digitalWrite(led_encR,HIGH);counterR++;}
  else {digitalWrite(led_encR,LOW);}
  cmR=keliling_roda*counterR;
}

void setup() {
  pinMode(PIN_PWM_L, OUTPUT);
  pinMode(PIN_MOTOR_L, OUTPUT);
  pinMode(PIN_PWM_R, OUTPUT);
  pinMode(PIN_MOTOR_R, OUTPUT);
  pinMode(PIN_PWM_FAN, OUTPUT);
  pinMode(PIN_MOTOR_FAN, OUTPUT);
  pinMode(led_ok, OUTPUT);
  pinMode(led_up, OUTPUT);
  pinMode(led_down, OUTPUT);
  pinMode(led_fl, OUTPUT);
  pinMode(led_fr, OUTPUT);
  pinMode(led_encL, OUTPUT);
  pinMode(led_encR, OUTPUT);
  pinMode(buzz,OUTPUT);
  pinMode(PIN_ADC_BUTTON, INPUT);
  pinMode(encL, INPUT);
  pinMode(encR, INPUT);
  attachInterrupt(encL,encoderL,CHANGE);
  attachInterrupt(encR,encoderR,CHANGE);
  for(int i=0; i<8;i++) {
    pinMode(sens_front[i],INPUT);
    pinMode(sens_rear[i],INPUT);
  }
  setMotor(0,0);
  setMotorFan(0);

  readEEPROM();
  #include "setting.h"

  //////////////////////////////////// LCD SH1106G ////////////////////////////////////
  // lcd.begin(i2c_Address, true);  // Address 0x3C default
  //////////////////////////////////// LCD SSD1306 ////////////////////////////////////
  lcd.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  
  lcd.clearDisplay();
  lcd.setRotation(0);
  lcd.setTextColor(WHITE);
  tampil_logo_xrobo(250);
  lcd.clearDisplay();

  for (int i = 0; i < 7; i++) {
    if(i==0){tone(buzz,800);digitalWrite(led_fl, HIGH);digitalWrite(led_fr, HIGH);}
    if(i==3){tone(buzz,1300);digitalWrite(led_fl, HIGH);digitalWrite(led_fr, HIGH);}
    if(i==6){tone(buzz,1800);digitalWrite(led_fl, HIGH);digitalWrite(led_fr, HIGH);}
    else{digitalWrite(led_fl, LOW);digitalWrite(led_fr, LOW);}
    delay(40);
  }
  for (int i = 0; i < 7; i++) {
    if(i==1){tone(buzz,2300);digitalWrite(led_fl, HIGH);digitalWrite(led_fr, HIGH);}
    if(i==3){tone(buzz,2500);digitalWrite(led_fl, HIGH);digitalWrite(led_fr, HIGH);}
    if(i==5){tone(buzz,3000);digitalWrite(led_fl, HIGH);digitalWrite(led_fr, HIGH);}
    else{digitalWrite(led_fl, LOW);digitalWrite(led_fr, LOW);}
    delay(40);
  }
  noTone(buzz);digitalWrite(led_fl, LOW);digitalWrite(led_fr, LOW);
  
  volt_baterai = analogRead(A1) / 68.2;
}
void loop() {
  while (1) {
    volt_baterai = analogRead(A1) / 68.2;
    // volt_stepup = analogRead(A2) / 68.2;
    btn_adc = analogRead(PIN_ADC_BUTTON);
    if(menu==0) {
      displaySensor();
      lcd.drawRoundRect(93, 0, 35, 11, 2, WHITE);
      if(volt_baterai<10) {
        lcd.setCursor(99, 2);
        lcd.print(volt_baterai, 2);
      }
      else {
        lcd.setCursor(96, 2);
        lcd.print(volt_baterai, 2);
      }
      lcd.drawRoundRect(93, 53, 35, 11, 2, WHITE);
      if(cmL<10 && cmR<10) {lcd.setCursor(102,55);}
      else if(cmL<100 && cmR<100) {lcd.setCursor(99,55);}
      else {lcd.setCursor(96,55);}
      if(cmL>=cmR) {lcd.print(cmL);lcd.print("cm");}
      else {lcd.print(cmR);lcd.print("cm");}

      if(btn_adc > 1000) {                       //up
        digitalWrite(led_up, HIGH);
        while(btn_adc > 1000){btn_adc = analogRead(PIN_ADC_BUTTON);}
        digitalWrite(led_up, LOW);
        set--;
      }
      else if(btn_adc > 450 && btn_adc < 650) {   //down
        digitalWrite(led_down, HIGH);
        while(btn_adc > 450 && btn_adc < 650){btn_adc = analogRead(PIN_ADC_BUTTON);}
        digitalWrite(led_down, LOW);
        set++;
      }
      if(set>4) set=0;
      else if(set<0) set=4;
      switch(set) {
        case 0: lcd.fillRoundRect(33, 14, 63, 11, 0, WHITE);lcd.setTextColor(BLACK);lcd.setCursor(35,16);lcd.print("Lintasan 1");lcd.setTextColor(WHITE);lcd.drawRoundRect(33, 26, 63, 11, 0, WHITE);lcd.setCursor(35,28);lcd.print("Lintasan 2");lcd.drawRoundRect(33, 38, 63, 11, 0, WHITE);lcd.setCursor(35,40);lcd.print("Lintasan 3");lcd.drawRoundRect(0, 53, 35, 11, 2, WHITE);lcd.setCursor(9,55);lcd.print("PID");lcd.drawRoundRect(0, 0, 35, 11, 2, WHITE); break;
        case 1: lcd.drawRoundRect(33, 14, 63, 11, 0, WHITE);lcd.setCursor(35,16);lcd.print("Lintasan 1");lcd.fillRoundRect(33, 26, 63, 11, 0, WHITE);lcd.setTextColor(BLACK);lcd.setCursor(35,28);lcd.print("Lintasan 2");lcd.setTextColor(WHITE);lcd.drawRoundRect(33, 38, 63, 11, 0, WHITE);lcd.setCursor(35,40);lcd.print("Lintasan 3");lcd.drawRoundRect(0, 53, 35, 11, 2, WHITE);lcd.setCursor(9,55);lcd.print("PID");lcd.drawRoundRect(0, 0, 35, 11, 2, WHITE); break;
        case 2: lcd.drawRoundRect(33, 14, 63, 11, 0, WHITE);lcd.setCursor(35,16);lcd.print("Lintasan 1");lcd.drawRoundRect(33, 26, 63, 11, 0, WHITE);lcd.setCursor(35,28);lcd.print("Lintasan 2");lcd.fillRoundRect(33, 38, 63, 11, 0, WHITE);lcd.setTextColor(BLACK);lcd.setCursor(35,40);lcd.print("Lintasan 3");lcd.setTextColor(WHITE);lcd.drawRoundRect(0, 53, 35, 11, 2, WHITE);lcd.setCursor(9,55);lcd.print("PID");lcd.drawRoundRect(0, 0, 35, 11, 2, WHITE); break;
        case 3: lcd.drawRoundRect(33, 14, 63, 11, 0, WHITE);lcd.setCursor(35,16);lcd.print("Lintasan 1");lcd.drawRoundRect(33, 26, 63, 11, 0, WHITE);lcd.setCursor(35,28);lcd.print("Lintasan 2");lcd.drawRoundRect(33, 38, 63, 11, 0, WHITE);lcd.setCursor(35,40);lcd.print("Lintasan 3");lcd.fillRoundRect(0, 53, 35, 11, 2, WHITE);lcd.setTextColor(BLACK);lcd.setCursor(9,55);lcd.print("PID");lcd.setTextColor(WHITE);lcd.drawRoundRect(0, 0, 35, 11, 2, WHITE); break;
        case 4: lcd.drawRoundRect(33, 14, 63, 11, 0, WHITE);lcd.setCursor(35,16);lcd.print("Lintasan 1");lcd.drawRoundRect(33, 26, 63, 11, 0, WHITE);lcd.setCursor(35,28);lcd.print("Lintasan 2");lcd.drawRoundRect(33, 38, 63, 11, 0, WHITE);lcd.setCursor(35,40);lcd.print("Lintasan 3");lcd.drawRoundRect(0, 53, 35, 11, 2, WHITE);lcd.setCursor(9,55);lcd.print("PID");lcd.fillRoundRect(0, 0, 35, 11, 2, WHITE); break;
      }
      if(flag_step==0){lcd.setCursor(6,2);lcd.print("MODE");}
      else if(flag_step==1){lcd.setCursor(6,2);lcd.print("SKIP");}
      else if(flag_step==2){lcd.setCursor(10,2);lcd.print("ALL");}
      if(set==0) {        //Lintasan 1
        if(btn_adc > 650 && btn_adc < 750) {
          digitalWrite(led_ok, HIGH);
          while(btn_adc > 650 && btn_adc < 750) {
            btn_adc = analogRead(PIN_ADC_BUTTON);
            lcd.setCursor(22, 10);
            lcd.print("Ready Position");
            lcd.setCursor(22, 35);
            lcd.print("Release button");
            lcd.setCursor(28, 45);
            lcd.print("to RUN Robot");

            lcd.display();
            lcd.clearDisplay();
          }
          digitalWrite(led_ok, LOW);
          lcd.clearDisplay();
          lcd.drawBitmap(0, 0, xrobo, 128, 64, 1);
          lcd.display();
          digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
          lastmsg_finish = millis();
          // lastmillis=millis();counter_Throttle=1;flag_start=0;
          readSensor();
          #include "Lintasan_1.h"
          break;
        }
      }
      else if(set==1) {   //Lintasan 2
        if(btn_adc > 650 && btn_adc < 750) {
          digitalWrite(led_ok, HIGH);
          while(btn_adc > 650 && btn_adc < 750) {
            btn_adc = analogRead(PIN_ADC_BUTTON);
            lcd.setCursor(22, 10);
            lcd.print("Ready Position");
            lcd.setCursor(22, 35);
            lcd.print("Release button");
            lcd.setCursor(28, 45);
            lcd.print("to RUN Robot");

            lcd.display();
            lcd.clearDisplay();
          }
          digitalWrite(led_ok, LOW);
          lcd.clearDisplay();
          lcd.drawBitmap(0, 0, xrobo, 128, 64, 1);
          lcd.display();
          digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
          lastmsg_finish = millis();
          // lastmillis=millis();counter_Throttle=1;flag_start=0;
          readSensor();
          #include "Lintasan_2.h"
          break;
        }
      }
      else if(set==2) {   //Lintasan 3
        if(btn_adc > 650 && btn_adc < 750) {
          digitalWrite(led_ok, HIGH);
          while(btn_adc > 650 && btn_adc < 750) {
            btn_adc = analogRead(PIN_ADC_BUTTON);
            lcd.setCursor(22, 10);
            lcd.print("Ready Position");
            lcd.setCursor(22, 35);
            lcd.print("Release button");
            lcd.setCursor(28, 45);
            lcd.print("to RUN Robot");

            lcd.display();
            lcd.clearDisplay();
          }
          digitalWrite(led_ok, LOW);
          lcd.clearDisplay();
          lcd.drawBitmap(0, 0, xrobo, 128, 64, 1);
          lcd.display();
          digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
          lastmsg_finish = millis();
          // lastmillis=millis();counter_Throttle=1;flag_start=0;
          readSensor();
          #include "Lintasan_3.h"
          break;
        }
      }
      else if(set==3) {   //PID
        if(btn_adc > 650 && btn_adc < 750) {
          digitalWrite(led_ok, HIGH);
          while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
          digitalWrite(led_ok, LOW);
          lcd.clearDisplay();
          menu=1;set=0;
        }
      }
      else if(set==4) {   //MODE
        if(flag_step==0) {        //Mode Normal
          lcd.setTextColor(BLACK);
          lcd.setCursor(6,2);
          lcd.print("MODE");
          lcd.setTextColor(WHITE);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            lcd.setCursor(38,25);
            lcd.print("STEP SKIP");
            lcd.display();
            for(int i=0;i<2;i++) {
              digitalWrite(buzz,HIGH);
              digitalWrite(led_fl,HIGH);digitalWrite(led_fr,HIGH);
              delay(100);
              digitalWrite(buzz,LOW);
              digitalWrite(led_fl, LOW);digitalWrite(led_fr, LOW);
              delay(50);
            }
            lcd.clearDisplay();
            flag_step=1;
          }
        }
        else if(flag_step==1) {   //Mode Step Skip
          lcd.setTextColor(BLACK);
          lcd.setCursor(6,2);
          lcd.print("SKIP");
          lcd.setTextColor(WHITE);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            lcd.setCursor(42,25);
            lcd.print("STEP ALL");
            lcd.display();
            for(int i=0;i<3;i++) {
              digitalWrite(buzz,HIGH);
              digitalWrite(led_fl,HIGH);digitalWrite(led_fr,HIGH);
              delay(100);
              digitalWrite(buzz,LOW);
              digitalWrite(led_fl, LOW);digitalWrite(led_fr, LOW);
              delay(50);
            }
            lcd.clearDisplay();
            flag_step=2;
          }
        }
        else if(flag_step==2) {   //Step All
          lcd.setTextColor(BLACK);
          lcd.setCursor(10,2);
          lcd.print("ALL");
          lcd.setTextColor(WHITE);
          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            lcd.setCursor(31,25);
            lcd.print("STEP NORMAL");
            lcd.display();
            digitalWrite(buzz,HIGH);
            digitalWrite(led_fl,HIGH);digitalWrite(led_fr,HIGH);
            delay(100);
            digitalWrite(buzz,LOW);
            digitalWrite(led_fl, LOW);digitalWrite(led_fr, LOW);
            delay(200);
            lcd.clearDisplay();
            flag_step=0;
          }
        }
      }
    }
    else if(menu==1) {
      lcd.setTextColor(WHITE);
      if(set!=0) {
        lcd.setCursor(50, 2);
        sprintf(buff, "PID:%.1d", NUM_PID);
        lcd.print(buff);
      }
      if(set!=1) {
        lcd.setCursor(6, 15);
        sprintf(buff, "KP:%.3d", eep.Kp[NUM_PID]);
        lcd.print(buff);
      }
      if(set!=2) {
        lcd.setCursor(6, 25);
        sprintf(buff, "KI:%.3d", eep.Ki[NUM_PID]);
        lcd.print(buff);
      }
      if(set!=3) {
        lcd.setCursor(6, 35);
        sprintf(buff, "KD:%.3d", eep.Kd[NUM_PID]);
        lcd.print(buff);
      }
      if(set!=4) {
        lcd.setCursor(70, 15);
        sprintf(buff, "DT:%.3d", eep.DT[NUM_PID]);
        lcd.print(buff);
      }
      if(set!=5) {
        lcd.setCursor(70, 25);
        sprintf(buff, "MAX:%.3d", eep.PMax[NUM_PID]);
        lcd.print(buff);
      }
      if(set!=6) {
        lcd.setCursor(70, 35);
        sprintf(buff, "MIN:%.3d", eep.PMin[NUM_PID]);
        lcd.print(buff);
      }

      if(set_ok==0) {
        if(btn_adc > 1000) {                       //up
          digitalWrite(led_up, HIGH);
          while(btn_adc > 1000){btn_adc = analogRead(PIN_ADC_BUTTON);}
          digitalWrite(led_up, LOW);
          set--;
        }
        else if(btn_adc > 450 && btn_adc < 650) {   //down
          digitalWrite(led_down, HIGH);
          while(btn_adc > 450 && btn_adc < 650){btn_adc = analogRead(PIN_ADC_BUTTON);}
          digitalWrite(led_down, LOW);
          set++;
        }
      }
      if(set>7) set=0;
      else if(set<0) set=7;
      switch(set) {
        case 0: lcd.fillRoundRect(0, 0, 128, 11, 2, WHITE);lcd.drawRoundRect(93, 53, 35, 11, 2, WHITE);lcd.setCursor(99, 55);lcd.print("BACK");   break;
        case 1: lcd.drawRoundRect(0, 0, 128, 11, 2, WHITE);lcd.setCursor(0,15);lcd.print(">");lcd.drawRoundRect(93, 53, 35, 11, 2, WHITE);lcd.setCursor(99, 55);lcd.print("BACK");   break;
        case 2: lcd.drawRoundRect(0, 0, 128, 11, 2, WHITE);lcd.setCursor(0,25);lcd.print(">");lcd.drawRoundRect(93, 53, 35, 11, 2, WHITE);lcd.setCursor(99, 55);lcd.print("BACK");   break;
        case 3: lcd.drawRoundRect(0, 0, 128, 11, 2, WHITE);lcd.setCursor(0,35);lcd.print(">");lcd.drawRoundRect(93, 53, 35, 11, 2, WHITE);lcd.setCursor(99, 55);lcd.print("BACK");   break;
        case 4: lcd.drawRoundRect(0, 0, 128, 11, 2, WHITE);lcd.setCursor(64,15);lcd.print(">");lcd.drawRoundRect(93, 53, 35, 11, 2, WHITE);lcd.setCursor(99, 55);lcd.print("BACK");  break;
        case 5: lcd.drawRoundRect(0, 0, 128, 11, 2, WHITE);lcd.setCursor(64,25);lcd.print(">");lcd.drawRoundRect(93, 53, 35, 11, 2, WHITE);lcd.setCursor(99, 55);lcd.print("BACK");  break;
        case 6: lcd.drawRoundRect(0, 0, 128, 11, 2, WHITE);lcd.setCursor(64,35);lcd.print(">");lcd.drawRoundRect(93, 53, 35, 11, 2, WHITE);lcd.setCursor(99, 55);lcd.print("BACK");  break;
        case 7: lcd.drawRoundRect(0, 0, 128, 11, 2, WHITE);lcd.fillRoundRect(93, 53, 35, 11, 2, WHITE);lcd.setTextColor(BLACK);lcd.setCursor(99, 55);lcd.print("BACK");  break;
      }
      if(set==0) {        //set PID Number
        lcd.setTextColor(BLACK);
        if(set_ok==0) {
          lcd.setCursor(50, 2);
          sprintf(buff, "PID:%.1d", NUM_PID);
          lcd.print(buff);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=1;
          }
        }
        else {
          if(flag_ok==0) {
            lcd.setCursor(50, 2);
            sprintf(buff, "PID:%.1d", NUM_PID);
            lcd.print(buff);
            lcd.display();
            flag_ok=1;
          }
          else {
            lcd.setCursor(50, 2);
            lcd.print("PID:");
            lcd.display();
            flag_ok=0;
          }
          
          if(btn_adc > 1000) {                       //up
            digitalWrite(led_up, HIGH);
            while(btn_adc > 1000) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_up, LOW);
            NUM_PID--;
          }
          else if(btn_adc > 450 && btn_adc < 650) {   //down
            digitalWrite(led_down, HIGH);
            while(btn_adc > 450 && btn_adc < 650) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_up, LOW);
            NUM_PID++;
          }
          if(NUM_PID>5) NUM_PID=1;
          else if(NUM_PID<1) NUM_PID=5;
          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=0;
          }
        }
      }
      else if(set==1) {   //set KP
        if(set_ok==0) {
          lcd.setCursor(6, 15);
          sprintf(buff, "KP:%.3d", eep.Kp[NUM_PID]);
          lcd.print(buff);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=1;
          }
        }
        else {
          if(flag_ok==0) {
            lcd.setCursor(6, 15);
            sprintf(buff, "KP:%.3d", eep.Kp[NUM_PID]);
            lcd.print(buff);
            lcd.display();
            flag_ok=1;
          }
          else {
            lcd.setCursor(6, 15);
            lcd.print("KP:");
            lcd.display();
            digitalWrite(led_up, LOW);
            digitalWrite(led_down, LOW);
            flag_ok=0;
          }
          
          if(btn_adc > 1000) {                       //up
            digitalWrite(led_up, HIGH);
            eep.Kp[NUM_PID]--;
            delay(20);
          }
          else if(btn_adc > 450 && btn_adc < 650) {   //down
            digitalWrite(led_down, HIGH);
            eep.Kp[NUM_PID]++;
            delay(20);
          }
          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=0;
          }
        }
      }
      else if(set==2) {   //set KI
        if(set_ok==0) {
          lcd.setCursor(6, 25);
          sprintf(buff, "KI:%.3d", eep.Ki[NUM_PID]);
          lcd.print(buff);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=1;
          }
        }
        else {
          if(flag_ok==0) {
            lcd.setCursor(6, 25);
            sprintf(buff, "KI:%.3d", eep.Ki[NUM_PID]);
            lcd.print(buff);
            lcd.display();
            flag_ok=1;
          }
          else {
            lcd.setCursor(6, 25);
            lcd.print("KI:");
            lcd.display();
            digitalWrite(led_up, LOW);
            digitalWrite(led_down, LOW);
            flag_ok=0;
          }
          
          if(btn_adc > 1000) {                       //up
            digitalWrite(led_up, HIGH);
            eep.Ki[NUM_PID]--;
            delay(20);
          }
          else if(btn_adc > 450 && btn_adc < 650) {   //down
            digitalWrite(led_down, HIGH);
            eep.Ki[NUM_PID]++;
            delay(20);
          }
          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=0;
          }
        }
      }
      else if(set==3) {   //set KD
        if(set_ok==0) {
          lcd.setCursor(6, 35);
          sprintf(buff, "KD:%.3d", eep.Kd[NUM_PID]);
          lcd.print(buff);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=1;
          }
        }
        else {
          if(flag_ok==0) {
            lcd.setCursor(6, 35);
            sprintf(buff, "KD:%.3d", eep.Kd[NUM_PID]);
            lcd.print(buff);
            lcd.display();
            flag_ok=1;
          }
          else {
            lcd.setCursor(6, 35);
            lcd.print("KD:");
            lcd.display();
            digitalWrite(led_up, LOW);
            digitalWrite(led_down, LOW);
            flag_ok=0;
          }
          
          if(btn_adc > 1000) {                       //up
            digitalWrite(led_up, HIGH);
            eep.Kd[NUM_PID]--;
            delay(20);
          }
          else if(btn_adc > 450 && btn_adc < 650) {   //down
            digitalWrite(led_down, HIGH);
            eep.Kd[NUM_PID]++;
            delay(20);
          }
          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=0;
          }
        }
      }
      else if(set==4) {   //set DT
        if(set_ok==0) {
          lcd.setCursor(70, 15);
          sprintf(buff, "DT:%.3d", eep.DT[NUM_PID]);
          lcd.print(buff);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=1;
          }
        }
        else {
          if(flag_ok==0) {
            lcd.setCursor(70, 15);
            sprintf(buff, "DT:%.3d", eep.DT[NUM_PID]);
            lcd.print(buff);
            lcd.display();
            flag_ok=1;
          }
          else {
            lcd.setCursor(70, 15);
            lcd.print("DT:");
            lcd.display();
            digitalWrite(led_up, LOW);
            digitalWrite(led_down, LOW);
            flag_ok=0;
          }
          
          if(btn_adc > 1000) {                       //up
            digitalWrite(led_up, HIGH);
            eep.DT[NUM_PID]--;
            delay(20);
          }
          else if(btn_adc > 450 && btn_adc < 650) {   //down
            digitalWrite(led_down, HIGH);
            eep.DT[NUM_PID]++;
            delay(20);
          }
          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=0;
          }
        }
      }
      else if(set==5) {   //set Max
        if(set_ok==0) {
          lcd.setCursor(70, 25);
          sprintf(buff, "MAX:%.3d", eep.PMax[NUM_PID]);
          lcd.print(buff);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=1;
          }
        }
        else {
          if(flag_ok==0) {
            lcd.setCursor(70, 25);
            sprintf(buff, "MAX:%.3d", eep.PMax[NUM_PID]);
            lcd.print(buff);
            lcd.display();
            flag_ok=1;
          }
          else {
            lcd.setCursor(70, 25);
            lcd.print("MAX:");
            lcd.display();
            digitalWrite(led_up, LOW);
            digitalWrite(led_down, LOW);
            flag_ok=0;
          }
          
          if(btn_adc > 1000) {                       //up
            digitalWrite(led_up, HIGH);
            eep.PMax[NUM_PID]--;
            delay(20);
          }
          else if(btn_adc > 450 && btn_adc < 650) {   //down
            digitalWrite(led_down, HIGH);
            eep.PMax[NUM_PID]++;
            delay(20);
          }
          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=0;
          }
        }
      }
      else if(set==6) {   //set Min
        if(set_ok==0) {
          lcd.setCursor(70, 35);
          sprintf(buff, "MIN:%.3d", eep.PMin[NUM_PID]);
          lcd.print(buff);

          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=1;
          }
        }
        else {
          if(flag_ok==0) {
            lcd.setCursor(70, 35);
            sprintf(buff, "MIN:%.3d", eep.PMin[NUM_PID]);
            lcd.print(buff);
            lcd.display();
            flag_ok=1;
          }
          else {
            lcd.setCursor(70, 35);
            lcd.print("MIN:");
            lcd.display();
            digitalWrite(led_up, LOW);
            digitalWrite(led_down, LOW);
            flag_ok=0;
          }
          
          if(btn_adc > 1000) {                       //up
            digitalWrite(led_up, HIGH);
            eep.PMin[NUM_PID]--;
            delay(20);
          }
          else if(btn_adc > 450 && btn_adc < 650) {   //down
            digitalWrite(led_down, HIGH);
            eep.PMin[NUM_PID]++;
            delay(20);
          }
          if(btn_adc > 650 && btn_adc < 750) {
            digitalWrite(led_ok, HIGH);
            while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
            digitalWrite(led_ok, LOW);
            lcd.clearDisplay();
            set_ok=0;
          }
        }
      }
      else if(set==7) {   //Kembali Menu Utama
        if(btn_adc > 650 && btn_adc < 750) {
          digitalWrite(led_ok, HIGH);
          while(btn_adc > 650 && btn_adc < 750) {btn_adc = analogRead(PIN_ADC_BUTTON);}
          digitalWrite(led_ok, LOW);
          lcd.clearDisplay();
          menu=0;set=3;
          #include "setting.h"
        }
      }
      writeEEPROM();
    }
    lcd.display();
    lcd.clearDisplay();
  }

  lastmsg_finish = millis() - lastmsg_finish;
  unsigned long over = lastmsg_finish % 3600000;
  float menit = int(over / 60000);
  over = over % 60000;
  float detik = int(over / 1000);
  float miliDetik = over % 1000;

  flag_start=1;
  if(flag_stop==1){setMotor(-150,150);delay(6);}
  else if(flag_stop==2){setMotor(150,-150);delay(6);}
  
  setMotor(0,0);
  setMotorFan(0);
  tone(buzz,587);delay(50);
  tone(buzz,659);delay(50);
  tone(buzz,698);delay(100);
  tone(buzz,784);delay(100);
  tone(buzz,880);delay(100);
  tone(buzz,988);delay(100);
  noTone(buzz);
  Line=black;
  linecolor(black);
  sensor(front);

  while (1) {
    lcd.clearDisplay();
    lcd.drawBitmap(0, 0, finish_xrobo, 127, 35, 1);
    lcd.fillRect(13, 38, 100, 2, WHITE);
    lcd.fillRect(13, 60, 100, 2, WHITE);
    lcd.setTextSize(2);
    lcd.setCursor(16, 43);
    lcd.print(menit,0);
    lcd.print(":");
    if(detik<10){ lcd.print("0"); }
    lcd.print(detik,0);
    lcd.print(",");
    lcd.print(miliDetik,0);
    lcd.setTextSize(1);

    lcd.display();
    btn_adc = analogRead(PIN_ADC_BUTTON);
    if (btn_adc > 650 && btn_adc < 750) {
      digitalWrite(led_ok, HIGH);
      while (btn_adc > 650 && btn_adc < 750) {
        btn_adc = analogRead(PIN_ADC_BUTTON);
        delay(100);
      }
      digitalWrite(led_ok, LOW);
      counterL=0;counterR=0;cmL=0;cmR=0;
      break;
    }
  }
}