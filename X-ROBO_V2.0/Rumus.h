/******************************************************************************************
 linecolor(black); //black or white

 sensor(front); //front :use front sensor
                //rear: :use rear sensor

 SENSOR ROBOT  |  o   o   o   o   o   o   o   o  |
 NUMBER SENSOR |  1   2   3   4   5   6   7   8  |

 sensor diisi:
       fl1    |  o   _   _   _   _   _   _   _  | : stop when sensors 1 passes the line after sensor 1 detects the line at the intersection
       fl=fl2 |  o   o   _   _   _   _   _   _  | : stop when sensors 1/2 passes the line after sensor 1 and 2 detects the line at the intersection
       fl3    |  o   o   o   _   _   _   _   _  | : stop when sensors 1/2/3 passes the line after sensor 1,2 and 3 detects the line at the intersection
       fl4    |  o   _   o / o / o   _   _   _  | : stop when sensors 1 and 3/4/5 passes the line after sensor 1 and 3/4/5 detects the line at the intersection
       flx    |  o / o   _   _   _   _   _   _  | : stop when sensors 1 and 2 passes the line after sensor 1/2 detects the line at the intersection
       fr1    |  _   _   _   _   _   _   _   o  | : stop when sensors 8 passes the line after sensor 8 detects the line at the intersection
       fr=fr2 |  _   _   _   _   _   _   o   o  | : stop when sensors 7/8 passes the line after sensor 7 and 8 detects the line at the intersection
       fr3    |  _   _   _   _   _   o   o   o  | : stop when sensors 6/7/8 passes the line after sensor 6,7 and 8 detects the line at the intersection
       fr4    |  _   _   _   o / o / o   _   o  | : stop when sensors 4/5/6 and 8 passes the line after sensor 4/5/6 and 8 detects the line at the intersection
       frx    |  _   _   _   _   _   _   o / o  | : stop when sensors 7 and 8 passes the line after sensor 7/8 detects the line at the intersection
       ff1    |  o   _   _   _   _   _   _   o  | : stop when sensors 1 and 8 passes the line after sensor 1 and 8 detects the line at the intersection
       ff=ff2 |  _   o   _   _   _   _   o   _  | : stop when sensors 2 and 7 passes the line after sensor 2 and 7 detects the line at the intersection
       ff3    |  o   o   _   _   _   _   o   o  | : stop when sensors 1,2,7 and 8 passes the line after sensor 1,2,7 and 8 detects the line at the intersection
       ffx    |  o / o   _   _   _   _   o / o  | : stop when sensors 1/2 and 7/8 passes the line after sensor 1/2 and 7/8 detects the line at the intersection

       fs1    |  o   _   _   _   _   _   _   _  | : stop when sensors 1 passes the line after sensor 1 detects the line at the intersection
       fs2    |  _   o   _   _   _   _   _   _  | : stop when sensors 2 passes the line after sensor 2 detects the line at the intersection
       fs3    |  _   _   o   _   _   _   _   _  | : stop when sensors 3 passes the line after sensor 3 detects the line at the intersection
       fs4    |  _   _   _   o   _   _   _   _  | : stop when sensors 4 passes the line after sensor 4 detects the line at the intersection
       fs5    |  _   _   _   _   o   _   _   _  | : stop when sensors 5 passes the line after sensor 5 detects the line at the intersection
       fs6    |  _   _   _   _   _   o   _   _  | : stop when sensors 6 passes the line after sensor 6 detects the line at the intersection
       fs7    |  _   _   _   _   _   _   o   _  | : stop when sensors 7 passes the line after sensor 7 detects the line at the intersection
       fs8    |  _   _   _   _   _   _   _   o  | : stop when sensors 8 passes the line after sensor 8 detects the line at the intersection

       sl1    |  o   _   _   _   _   _   _   _  | : stop when sensors 1 detects the line
       sl=sl2 |  o   o   _   _   _   _   _   _  | : stop when sensors 1 and 2 detect the line
       sl3    |  o   o   o   _   _   _   _   _  | : stop when sensors 1,2, and 3 detect the line
       sl4    |  o   _   o / o / o   _   _   _  | : stop when sensors 1 and 3/4/5 detect the line
       slx    |  o / o   _   _   _   _   _   _  | : stop when sensors 1/2 detect the line
       sr1    |  _   _   _   _   _   _   _   o  | : stop when sensors 8 detects the line
       sr=sr2 |  _   _   _   _   _   _   o   o  | : stop when sensors 7 and 8 detect the line
       sr3    |  _   _   _   _   _   o   o   o  | : stop when sensors 6,7, and 8 detect the line
       sr4    |  _   _   _   o / o / o   _   o  | : stop when sensors 4/5/6 and 8 detect the line
       srx    |  _   _   _   _   _   _   o / o  | : stop when sensors 7/8 detect the line
       sf1    |  o   _   _   _   _   _   _   o  | : stop when sensors 1 and 8 detect the line
       sf=sf2 |  _   o   _   _   _   _   o   _  | : stop when sensors 2 and 7 detect the line
       sf3    |  o   o   _   _   _   _   o   o  | : stop when sensors 1,2,7 dan 8 detect the line
       sfx    |  o / o   _   _   _   _   o / o  | : stop when sensors 1/2 and 7/8 detect the line
      
       ss1    |  o   _   _   _   _   _   _   _  | : stop when sensors 1 detects the line
       ss2    |  _   o   _   _   _   _   _   _  | : stop when sensors 2 detects the line
       ss3    |  _   _   o   _   _   _   _   _  | : stop when sensors 3 detects the line
       ss4    |  _   _   _   o   _   _   _   _  | : stop when sensors 4 detects the line
       ss5    |  _   _   _   _   o   _   _   _  | : stop when sensors 5 detects the line
       ss6    |  _   _   _   _   _   o   _   _  | : stop when sensors 6 detects the line
       ss7    |  _   _   _   _   _   _   o   _  | : stop when sensors 7 detects the line
       ss8    |  _   _   _   _   _   _   _   o  | : stop when sensors 8 detects the line
      
 line(sensor,speed,backbrake);  //the robot follows the line and stops until the sensor detects the line
      speed 0~255
      backbrake -500~500

 linecount(counter,sensor,speed,backbrake); //the robot follows the line and stops until the number of branches is detected by the robot's sensor.
      counter 0~100       (counter adalah banyaknya percabangan yang akan di deteksi oleh sensor robot)
      speed 0~255
      backbrake -500~500

 linesoft(sensor,speedfast,backbrake,distance); //the robot follows the line (max speed) for a specified distance and stops until the sensor detects the line (low speed) (with sensor encoder)
      speedfast 0~255
      backbrake -500~500
      distance 0~1000 cm (with sensor encoder)

 linesoft2(sensor,speedfast,backbrake,distance,speedslow); //the robot follows the line (fast speed) for a specified distance and stops until the sensor detects the line (low speed) (with sensor encoder)
      speedfast 0~255
      backbrake -500~500
      distance 0~1000 cm (with sensor encoder)
      speedlow 0~255

 left(left speed,right speed,backbrake); //After detecting the Sensor 2, it stops (same as left2)
       left1 -> After detecting the Sensor 1, it stops
       left2 -> After detecting the Sensor 2, it stops (same as left)
       left3 -> After detecting the Sensor 3, it stops
       left4 -> After detecting the Sensor 4, it stops
       left5 -> After detecting the Sensor 5, it stops
       left6 -> After detecting the Sensor 6, it stops
       left7 -> After detecting the Sensor 7, it stops
       left8 -> After detecting the Sensor 8, it stops

      left speed 0~255
      right speed 0~255
      backbrake -500~500

 right(left speed,right speed,backbrake); //After detecting the Sensor 7, it stops (same as right7)
       right8 -> After detecting the Sensor 8, it stops
       right7 -> After detecting the Sensor 7, it stops (same as right)
       right6 -> After detecting the Sensor 6, it stops
       right5 -> After detecting the Sensor 5, it stops
       right4 -> After detecting the Sensor 4, it stops
       right3 -> After detecting the Sensor 3, it stops
       right2 -> After detecting the Sensor 2, it stops
       right1 -> After detecting the Sensor 1, it stops

      left speed 0~255
      right speed 0~255
      backbrake -500~500

 belok(degree);   //turn with timer
       -45 -> Robot turn left at an angle 45 degrees
       -90 -> Robot turn left at an angle 90 degrees
       45  -> Robot turn right at an angle 45 degrees
       90  -> Robot turn right at an angle 90 degrees

      degree -180~180

 belok2(degree);   //turn with sensor encoder
       -45 -> Robot turn left at an angle 45 degrees
       -90 -> Robot turn left at an angle 90 degrees
       45  -> Robot turn right at an angle 45 degrees
       90  -> Robot turn right at an angle 90 degrees

      degree -360~360

 linecm(speed,distance,backbrake);  //the robot follows the line as long as the distance is input (with timer)
      speed 0~255
      distance 0~1000 cm
      backbrake -500~500

 linecm2(speed,distance,backbrake);  //the robot follows the line as long as the distance is input (with sensor encoder)
      speed 0~255
      distance 0~1000 cm
      backbrake -500~500

 linedelay(speed,timer,backbrake);  //the robot follows the line as long as the timer is input
      speed 0~255
      timer 0~35000 ms  
      backbrake -500~500

 lostline(speed,backbrake); //the robot follows the line until the sensor detects a white background
      speed 0~255
      backbrake -500~500
      
 lostline2(speed,backbrake,missing line time); //the robot follows the line until the sensor detects a white background and the robot forward no follows the line as long the timer is input
      missinglinetime 0~200
      speed 0~255
      backbrake -500~500

 findline(left speed,right speed,backbrake); //robot from a white background until the sensor detects a line
      speed 0~255
      backbrake -500~500

 motor(left speed,right speed,timer); //robot moves forward/backward/left/right for a specific time without detecting line (with timer)
      left speed -255~255
      right speed -255~255
      timer 0~35000 ms

 motorcm(left speed,right speed,timer); //robot moves forward/backward/left/right for a specific time without detecting line (with sensor encoder)
      left speed -255~255
      right speed -255~255
      timer 0~35000 ms
 
 centerline();  //memposisikan garis di tengah robot.

 next; //pause the robot operation, The robot operates again after pressing the START button. (Stop as BRAKE mode)

 rem(timer);  //robot berhenti sesaat sampai timer yang ditentukan

 cal_encoder(); //robot mengkalibrasi sensor encoder dengan bergerak maju.

 test_belok();  //untuk mengkalibrasi belok timer (settingan ada di setting.h)


 ////////////////////////////////////////////////////////////////////UPGRATE GATHERING////////////////////////////////////////////////////////////////////
 get_small(speed);  //robot standby mengambil objek small dan berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus
      speed 0~255

 get_smalltime(speed,timer);  //robot standby mengambil objek small dan berjalan mengikuti garis hingga timer yang ditentukan
      speed 0~255
      timer 0~1000 ms

 get_smalltime2(left speed,right speed,timer);  //robot standby mengambil objek small dan berjalan mengikuti garis hingga timer yang ditentukan
      left speed -255~255
      right speed -255~255
      timer 0~1000 ms

 get_smallcm(speed,distance);  //robot standby mengambil objek small dan berjalan mengikuti garis hingga timer yang ditentukan (with timer)
      speed 0~255
      distance 0~1000 cm

 get_smallcm2(speed,distance);  //robot standby mengambil objek small dan berjalan mengikuti garis hingga timer yang ditentukan (with sensor encoder)
      speed 0~255
      distance 0~1000 cm

 get_smallcm3(left speed,right speed,distance);  //robot standby mengambil objek small dan berjalan mengikuti garis hingga timer yang ditentukan (with sensor encoder)
      left speed -255~255
      right speed -255~255
      distance 0~1000 cm

 get_large(speed);    //robot standby mengambil objek large dan berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus
      speed 0~255

 get_largetime(speed,timer);  //robot standby mengambil objek large dan berjalan mengikuti garis hingga timer yang ditentukan
      speed 0~255
      time 0~1000 ms
      
 get_largecm(speed,distance);  //robot standby mengambil objek large dan berjalan mengikuti garis hingga timer yang ditentukan (with timer)
      speed 0~255
      distance 0~1000 cm

 get_largecm2(speed,distance);  //robot standby mengambil objek large dan berjalan mengikuti garis hingga timer yang ditentukan (with sensor encoder)
      speed 0~255
      distance 0~1000 cm

 get_largecm3(left speed,right speed,distance);  //robot standby mengambil objek large dan berjalan mengikuti garis hingga timer yang ditentukan (with sensor encoder)
      left speed -255~255
      right speed -255~255
      distance 0~1000 cm

 get_largetime2(left speed,right speed,timer);  //robot standby mengambil objek large dan berjalan mengikuti garis hingga timer yang ditentukan
      left speed -255~255
      right speed -255~255
      timer 0~1000 ms

 up();  //robot ready to put object in dropzone
 /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

 ////////////////////////////////////////////////////////////////////UPGRATE TRANSPORTER////////////////////////////////////////////////////////////////////
 pick(speed,level);   //robot standby mengambil objek dan berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus
      speed 0~255
      level 1~3       //tingkatan pada objek

 picktime(speed,timer);   //robot standby mengambil objek dan berjalan mengikuti garis hingga timer yang ditentukan
      speed 0~255
      timer 0~1000 ms

 picktime2(speed left,speed right,timer); //robot standby mengambil objek dan berjalan menggunakan motor tanpa mendeteksi garis hingga timer yang ditentukan
      speed left  -255~255
      speed right -255~255
      timer 0~1000 ms

 pickcm(speed,distance);  //robot standby mengambil objek dan berjalan mengikuti garis hingga jarak yang ditentukan (with timer)
      speed 0~255
      distance 0~1000 cm

 pickcm2(speed,distance); //robot standby mengambil objek dan berjalan mengikuti garis hingga jarak yang ditentukan (with sensor encoder)
      speed 0~255
      distance 0~1000 cm

 pickcm3(speed left,speed right,distance); //robot standby mengambil objek dan berjalan menggunakan motor tanpa mendeteksi garis hingga jarak yang ditentukan (with sensor encoder)
      speed left  -255~255
      speed right -255~255
      distance 0~1000 cm

 pickbalok(speed);  //robot standby mengambil objek balok dan berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus
      speed  0~255

 pickbaloktime(speed,timer);   //robot standby mengambil objek balok dan berjalan mengikuti garis hingga timer yang ditentukan
      speed 0~255
      timer 0~1000 ms

 pickbaloktime2(speed left,speed right,timer); //robot standby mengambil objek balok dan berjalan menggunakan motor tanpa mendeteksi garis hingga timer yang ditentukan
      speed left  -255~255
      speed right -255~255
      timer 0~1000 ms

 pickbalokcm(speed,distance);  //robot standby mengambil objek balok dan berjalan mengikuti garis hingga jarak yang ditentukan (with timer)
      speed 0~255
      distance 0~1000 cm

 pickbalokcm2(speed,distance); //robot standby mengambil objek balok dan berjalan mengikuti garis hingga jarak yang ditentukan (with sensor encoder)
      speed 0~255
      distance 0~1000 cm

 pickbalokcm3(speed left,speed right,distance); //robot standby mengambil objek balok dan berjalan menggunakan motor tanpa mendeteksi garis hingga jarak yang ditentukan (with sensor encoder)
      speed left  -255~255
      speed right -255~255
      distance 0~1000 cm

 drop(speed,level,posisi);  //robot berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus kemudian objek diletakkan di dropzone
      speed 0~255
      level 1~3       //tingkatan pada objek
      posisi -10~10   //semakin kecil nilai posisi maka meletakkan objeknya semakin melebihi dari target tengah
                      //semakin besar nilai posisi maka meletakkan objeknya semakin dibelakang dari target tengah

 drop2(level);        //robot berhenti dan meletakkan objek ke dropzone
      level 1~3       //tingkatan pada objek
 /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

 ////////////////////////////////////////////////////////////////////UPGRATE GRIPER////////////////////////////////////////////////////////////////////
 ambil_roket_bawah(speed);  //robot standby mengambil objek roket bagian bawah dan berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus
      speed 0~255

 ambil_roket_atas(speed);   //robot standby mengambil objek roket bagian atas dan berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus
      speed 0~255

 ambil_astronot(speed);     //robot standby mengambil objek astronot dan berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus
      speed 0~255

 tumpuk_roket_bawah(speed servo)  //robot berhenti dan meletakkan objek roket bagian bawah
      speed servo 0~20

 tumpuk_roket_atas(speed servo)   //robot berhenti dan meletakkan objek roket bagian atas
      speed servo 0~20

 tumpuk_astronot(speed servo)     //robot berhenti dan meletakkan objek astronot
      speed servo 0~20
 /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 *********************************************  X-ROBO V 1.10 UPGRADE *********************************************/