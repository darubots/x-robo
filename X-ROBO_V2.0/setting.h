setMode(mazesolving);         //pengaturan jenis mode yg digunakan (mazesolving / transporter / fire_fighting)
setTeamName(" X-ROBO V2");      //tulis nama tim anda disini dan akan ditampilkan di lcd (nama Tim maksimal 10 huruf)
setMotorType(motor_pro);             //pengaturan jenis motor yang digunakan (motor_pro / motor_profast)
linecolor(black);               //pengaturan warna garis pada track (black / white)
sensor(front);                   //pengaturan sensor yg digunakan (full / front)
PID(3);                         //pengaturan nomer PID yg digunakan. jika PID=0 adalah autoPID, PID=1-5 adalah sesuai settingan pada menu PID pada robot
setLineFailure(ON,50);          //pengaturan nilai line failure untuk proteksi ketika terjadi robot error mengikuti garis. (OFF / ON, timer keluar garis)
setMaxTurnSpeed(150);           //pengaturan max speed saat belok left/right
setDiameterRoda(4.55);          //pengaruean panjang diameter roda robot yang digunakan. satuan centimeter
setSpeedRem(150);               //pengaturan speed rem / backbreak
setKalibrasiBelok(9.9,10.1);     //pengaturan kalibrasi program belok with sensor encoder (Speed Kiri,Speed Kanan)
setKalibrasiBelok2(1.38,1.365); //pengaturan kalibrasi program belok2 tanpa sensor encoder (Speed Kiri,Speed Kanan)
ffspeed(0,0);                   //pengaturan robot bergerak maju cenderung ke kiri/kanan. jika robot cenderung kekiri maka nilai speed kanan > 0 dan sebaliknya. ffspeed(Speed Kiri, Speed Kanan);
bbspeed(0,0);                   //pengaturan robot bergerak mundur cenderung ke kiri/kanan. jika robot cenderung kekiri maka nilai speed kanan > 0 dan sebaliknya. bbspeed(Speed Kiri, Speed Kanan);