
# Dokumentasi Proyek X-ROBO V2.0

Dokumen ini menjelaskan cara kerja, konfigurasi, dan penggunaan kode untuk robot X-ROBO V2.0. Berdasarkan analisis kode, robot ini adalah sebuah **Line Follower** yang menggunakan sensor garis untuk mengikuti jalur yang telah ditentukan.

## Deskripsi Umum

X-ROBO V2.0 dirancang untuk mengikuti garis hitam di atas permukaan putih. Robot ini memiliki beberapa pilihan "Lintasan" atau jalur yang bisa dipilih. Pengendalian gerak robot menggunakan logika PID (Proportional, Integral, Derivative) untuk menghasilkan pergerakan yang halus dan akurat saat mengikuti garis.

## Kebutuhan Hardware

Berdasarkan kode, berikut adalah komponen hardware yang kemungkinan besar digunakan:

*   **Mikrokontroler:** Arduino (kemungkinan besar Arduino Nano atau Uno).
*   **Sensor Garis:** 8 buah sensor infrared (IR) atau sejenisnya, yang terhubung ke pin analog `A0` hingga `A7`.
*   **Motor/Servo:** 2 buah Continuous Servo sebagai penggerak roda kiri dan kanan.
*   **Tombol:** 3 buah tombol (Tombol Kiri, Tombol Kanan, Tombol Start) untuk navigasi menu dan memulai robot.
*   **Buzzer:** 1 buah buzzer untuk indikator suara.
*   **LCD Display:** Sebuah layar LCD I2C untuk menampilkan menu dan status.

## Struktur File

Proyek ini dibagi menjadi beberapa file header (`.h`) untuk mempermudah pengelolaan kode.

*   `X-ROBO_V2.0.ino`: File utama yang berisi logika program, fungsi `setup()`, dan `loop()`.
*   `setting.h`: Berisi semua konstanta dan variabel untuk kalibrasi dan pengaturan robot, seperti nilai PID, kecepatan motor, dan pin hardware. **Ini adalah file terpenting untuk diubah saat melakukan kalibrasi.**
*   `Lintasan_1.h`, `Lintasan_2.h`, `Lintasan_3.h`: Berisi data array yang mendefinisikan urutan gerakan robot untuk setiap jalur yang berbeda.
*   `Rumus.h`: Berisi fungsi-fungsi inti untuk logika robot, seperti `baca_sensor()` untuk membaca data sensor dan `PID()` untuk kalkulasi error.
*   `servo.h`: Berisi fungsi untuk mengontrol pergerakan servo/motor (`maju()`, `mundur()`, `belok()`, dll).
*   `Logo.h`: Berisi data untuk menampilkan logo saat robot pertama kali dinyalakan.

## Konfigurasi & Kalibrasi (`setting.h`)

Semua pengaturan utama dilakukan di dalam file `setting.h`.

1.  **Pin Hardware:** Pastikan semua pin untuk `SERVO_L`, `SERVO_R`, `TOMBOL_S`, `TOMBOL_L`, `TOMBOL_R`, dan `BUZZER` sesuai dengan koneksi fisik pada robot Anda.
2.  **Kecepatan Motor (`speed_motor`):** Nilai ini menentukan kecepatan dasar robot. Sesuaikan nilainya (0-255) untuk mendapatkan kecepatan yang diinginkan.
3.  **Nilai PID:**
    *   `Kp`: Konstanta Proportional. Menaikkan nilai ini akan membuat robot bereaksi lebih cepat terhadap perubahan garis, tapi jika terlalu tinggi bisa menyebabkan osilasi (goyang).
    *   `Ki`: Konstanta Integral. Membantu mengoreksi error kecil yang terakumulasi.
    *   `Kd`: Konstanta Derivative. Membantu meredam osilasi dan membuat robot lebih stabil saat mendekati garis.
    *   Sesuaikan ketiga nilai ini secara bertahap untuk mendapatkan performa line following yang paling stabil dan cepat.
4.  **Batas Sensor (`batas_sensor`):** Ini adalah nilai ambang batas (threshold) untuk sensor membaca garis hitam atau permukaan putih. Untuk mengaturnya:
    *   Letakkan semua sensor di atas permukaan putih dan catat nilainya.
    *   Letakkan semua sensor di atas garis hitam dan catat nilainya.
    *   Nilai `batas_sensor` idealnya adalah nilai tengah di antara kedua hasil pembacaan tersebut.

## Cara Penggunaan

1.  **Kompilasi dan Upload:**
    *   Buka file `X-ROBO_V2.0.ino` menggunakan Arduino IDE.
    *   Pastikan semua file `.h` berada dalam satu folder yang sama.
    *   Pilih Board dan Port yang sesuai di menu `Tools`.
    *   Klik `Upload` untuk memprogram mikrokontroler.

2.  **Operasi Robot:**
    *   **Nyalakan Robot:** Saat pertama kali dinyalakan, robot akan menampilkan logo dan masuk ke menu pemilihan lintasan.
    *   **Pilih Lintasan:** Gunakan `TOMBOL_L` (Kiri) dan `TOMBOL_R` (Kanan) untuk memilih antara `Lintasan 1`, `Lintasan 2`, atau `Lintasan 3` yang ditampilkan di LCD.
    *   **Mulai Mengikuti Garis:** Letakkan robot di posisi awal pada garis. Tekan `TOMBOL_S` (Start) untuk memulai. Robot akan mulai bergerak mengikuti garis sesuai dengan data lintasan yang dipilih.
    *   **Berhenti:** Robot akan berhenti secara otomatis setelah menyelesaikan lintasan.

## Penjelasan Logika Kode

*   **`setup()`:** Menginisialisasi semua komponen: LCD, pin-pin, dan menampilkan menu awal.
*   **`loop()`:**
    1.  Membaca kondisi tombol untuk navigasi menu.
    2.  Jika tombol Start ditekan, program akan memanggil fungsi `jalankan()` dari file `Rumus.h`.
*   **`jalankan()` (`Rumus.h`):** Ini adalah loop utama saat robot berjalan.
    1.  Secara terus-menerus memanggil `baca_sensor()` untuk mendapatkan posisi garis.
    2.  Menghitung error berdasarkan posisi garis.
    3.  Memasukkan nilai error ke dalam fungsi `PID()` untuk mendapatkan nilai koreksi.
    4.  Menggunakan nilai koreksi dari PID untuk mengatur kecepatan motor kiri dan kanan melalui fungsi di `servo.h`, sehingga robot tetap berada di jalurnya.
*   **Data Lintasan (`Lintasan_*.h`):** Data di dalam file-file ini kemungkinan besar adalah serangkaian perintah yang harus dieksekusi di persimpangan (misalnya: `lurus`, `belok_kiri`, `belok_kanan`). Fungsi `baca_sensor()` akan mendeteksi persimpangan dan program akan membaca array lintasan untuk menentukan gerakan selanjutnya.
