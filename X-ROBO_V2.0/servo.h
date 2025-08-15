// Servo servo[3];
// #define capit_kanan 0   //A0
// #define capit_kiri  1   //A1
// #define capit       1   //A1
// #define lengan      2   //A2

// int servo_pin[3]={A0,A1,A2};
// int val_old[3],val_new[3],Xspeed;
// unsigned char max_address=3;    // max addres chanel servo=3

// const int gathering_0=500;              //gathering standby
// const int gathering_1=1960;             //gathering open objek large
// const int gathering_2=2060;             //gathering open objek small
// const int gathering_3=2200;             //gathering close

// const int transporter_lengan_0=950;     //transporter close
// const int transporter_lengan_1=1650;    //transporter close 1580
// const int transporter_lengan_2=1800;    //transporter close 1650
// const int transporter_lengan_3=1850;    //transporter close 1750
// // const int transporter_lengan_0=900;     //transporter close
// // const int transporter_lengan_1=1600;    //transporter close 1580
// // const int transporter_lengan_2=1750;    //transporter close 1650
// // const int transporter_lengan_3=1800;    //transporter close 1750

// const int transporter_capit_L0=1680;    //transporter capit kiri open
// const int transporter_capit_R0=850;     //transporter capit kanan open
// const int transporter_capit_L1=980;    //transporter capit kiri close
// const int transporter_capit_R1=1580;    //transporter capit kanan close

// const int griper_lengan_0=2200;         //gathering close
// const int griper_lengan_1=1720;         //gathering close 1750
// const int griper_lengan_2=1100;         //gathering close
// const int griper_lengan_3=750;          //gathering close  500
// const int griper_lengan_4=1900;         //gathering close  500
// const int griper_capit_0=900;           //gathering close
// const int griper_capit_1=1700;          //gathering close

// int val_capit_kanan,val_capit_kiri,val_lengan;

// void write_A0(byte speed_servo) {
//   if(speed_servo>=20){speed_servo=20;}
//   Xspeed=map(speed_servo,0,20,1500,50);
//   if(val_old[0]<val_new[0]) {
//     for(val_old[0];val_old[0]<=val_new[0];val_old[0]++) {
//       servo[0].writeMicroseconds(val_old[0]);
//       delayMicroseconds(Xspeed);
//     }
//   }
//   else if(val_old[0]>val_new[0]) {
//     for(val_old[0];val_old[0]>=val_new[0];val_old[0]--) {
//       servo[0].writeMicroseconds(val_old[0]);
//       delayMicroseconds(Xspeed);
//     }
//   }
// }
// void write_A1(byte speed_servo) {
//   if(speed_servo>=20){speed_servo=20;}
//   Xspeed=map(speed_servo,0,20,1500,50);
//   if(val_old[1]<val_new[1]) {
//     for(val_old[1];val_old[1]<=val_new[1];val_old[1]++) {
//       servo[1].writeMicroseconds(val_old[1]);
//       delayMicroseconds(Xspeed);
//     }
//   }
//   else if(val_old[1]>val_new[1]) {
//     for(val_old[1];val_old[1]>=val_new[1];val_old[1]--) {
//       servo[1].writeMicroseconds(val_old[1]);
//       delayMicroseconds(Xspeed);
//     }
//   }
// }
// void write_A2(byte speed_servo) {
//   if(speed_servo>=20){speed_servo=20;}
//   Xspeed=map(speed_servo,0,20,1500,50);
//   if(val_old[2]<val_new[2]) {
//     for(val_old[2];val_old[2]<=val_new[2];val_old[2]++) {
//       servo[2].writeMicroseconds(val_old[2]);
//       delayMicroseconds(Xspeed);
//     }
//   }
//   else if(val_old[2]>val_new[2]) {
//     for(val_old[2];val_old[2]>=val_new[2];val_old[2]--) {
//       servo[2].writeMicroseconds(val_old[2]);
//       delayMicroseconds(Xspeed);
//     }
//   }
// }
// void gathering_lengan(byte kondisi, byte speed_servo) {
//   if(kondisi==1) {val_new[lengan]=gathering_1;}
//   else if(kondisi==2){val_new[lengan]=gathering_2;}
//   else if(kondisi==3){val_new[lengan]=gathering_3;}
//   else{val_new[lengan]=gathering_0;}
//   write_A2(speed_servo);
// }
// void transporter_lengan(byte kondisi, byte speed_servo) {
//   if(kondisi==1){val_new[lengan]=transporter_lengan_1;}
//   else if(kondisi==2){val_new[lengan]=transporter_lengan_2;}
//   else if(kondisi==3){val_new[lengan]=transporter_lengan_3;}
//   else{val_new[lengan]=transporter_lengan_0;}
//   write_A2(speed_servo);
// }
// void transporter_capit(byte kondisi) {
//   if(kondisi==1) {
//     servo[capit_kiri].writeMicroseconds(transporter_capit_L1);
//     servo[capit_kanan].writeMicroseconds(transporter_capit_R1);
//   }
//   else {
//     servo[capit_kiri].writeMicroseconds(transporter_capit_L0);
//     servo[capit_kanan].writeMicroseconds(transporter_capit_R0);
//   }
// }
// void griper_lengan(byte kondisi, byte speed_servo) {
//   if(kondisi==1){val_new[lengan]=griper_lengan_1;}
//   else if(kondisi==2){val_new[lengan]=griper_lengan_2;}
//   else if(kondisi==3){val_new[lengan]=griper_lengan_3;}
//   else if(kondisi==4){val_new[lengan]=griper_lengan_4;}
//   else{val_new[lengan]=griper_lengan_0;}
//   write_A2(speed_servo);
// }
// void griper_capit(byte kondisi,byte speed_servo) {
//   if(kondisi==1){val_new[capit]=griper_capit_1;}
//   else{val_new[capit]=griper_capit_0;}
//   write_A1(speed_servo);
// }

// bool gathering_init() {
//   servo[lengan].attach(servo_pin[lengan]);
//   gathering_lengan(0,20);
// }
// bool transporter_init() {
//   for (int i=0;i<max_address;i++)
//   {
//     servo[i].attach(servo_pin[i]);
//   }
//   // start awal
//   transporter_capit(1);
//   delay(200);
//   transporter_lengan(0,20);
//   transporter_capit(0);
// }
// bool griper_init() {
//   for (int i=0;i<max_address;i++)
//   {
//     servo[i].attach(servo_pin[i]);
//   }
//   // start awal
//   griper_lengan(0,20);
//   griper_capit(0,20);
// }
