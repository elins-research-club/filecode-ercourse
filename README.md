Tentu, ini adalah draf `README.md` yang sangat baik untuk ditempatkan di folder _root_ (keseluruhan) repositori GitHub Anda.

---

```markdown
# 🚀 Starter Code: Pelatihan IoT & Web API (PKM MAN 2 Yogyakarta)

Selamat datang di repositori _starter code_ untuk **Pelatihan Pengembangan Perangkat Lunak dengan Integrasi Internet of Things**!

Repositori ini berisi kode dasar untuk 5 ide proyek yang akan kita gunakan. Tujuannya adalah agar Anda bisa mengeksplorasi dan memahami alur program sebelum kita bertemu di **Sesi Praktik Luring (31 Oktober)**.

## 🏛️ Arsitektur Proyek (3-Tingkat)

Kita akan membangun sistem menggunakan arsitektur 3-Tingkat (3-Tier), yang merupakan standar industri. Ini memisahkan logika menjadi tiga bagian:

1.  **Frontend (Web):** Tampilan yang dilihat pengguna di browser.
2.  **Backend (API):** Otak/jembatan yang menyimpan logika dan status.
3.  **Device (IoT):** Perangkat keras (ESP32) yang berinteraksi dengan dunia nyata.

Alur datanya adalah sebagai berikut:

`[💻 Web Browser] <--> [🐍 Python API Server] <--> [📟 ESP32]`

## 📁 Struktur Folder
```

/
├── 1_web_frontend/ (Berisi 5 file .html untuk dashboard web)
├── 2_esp32_device/ (Berisi 5 file .ino C++ untuk ESP32)
├── 3_api_backend/ (Berisi 1 file 'main.py' sebagai server API)
└── README.md (File yang sedang Anda baca ini)

````

## 📋 5 Ide Proyek

Repositori ini mencakup 5 proyek dasar. Semuanya menggunakan arsitektur 3-Tingkat yang sama:

1.  **Smart Home Mini:** Kontrol Lampu via Web
2.  **Monitoring Ruangan:** Menampilkan Suhu & Kelembaban
3.  **Smart Garden:** Penyiram Tanaman Otomatis
4.  **Sistem Keamanan:** Notifikasi Pendeteksi Gerakan (PIR)
5.  **Tempat Sampah Pintar:** Monitoring Kapasitas & Buka Tutup

---

## 🔧 Cara Menjalankan (Eksplorasi Mandiri)

Ini adalah panduan untuk menjalankan proyek secara **lokal** di laptop Anda.

**Prasyarat:**
* Jaringan WiFi yang sama untuk Laptop dan ESP32.
* Software: [Arduino IDE](https://www.arduino.cc/en/software), [Python 3.8+](https://www.python.org/), [Visual Studio Code](https://code.visualstudio.com/) (Direkomendasikan).

### Langkah 1: Jalankan Backend (API Python)

Ini adalah "otak" dari sistem.

1.  Buka terminal (CMD atau PowerShell).
2.  Masuk ke folder API: `cd 3_api_backend`
3.  (Sangat Disarankan) Buat dan aktifkan *virtual environment*:
    ```bash
    # Buat virtual environment
    python -m venv venv

    # Aktifkan (Windows)
    .\venv\Scripts\activate

    # Aktifkan (Mac/Linux)
    source venv/bin/activate
    ```
4.  Instal library yang dibutuhkan:
    ```bash
    pip install fastapi "uvicorn[standard]"
    ```
5.  Jalankan server API:
    ```bash
    uvicorn main:app --host 0.0.0.0 --reload
    ```
6.  Server akan berjalan. Sekarang, **cari tahu IP Address lokal laptop Anda**.
    * Di Windows: Buka terminal baru, ketik `ipconfig` (Cari `IPv4 Address`).
    * Di Mac/Linux: Buka terminal baru, ketik `ifconfig` atau `ip addr` (Cari `inet`).
7.  Catat IP Anda (Contoh: `192.168.1.10`).

### Langkah 2: Siapkan Device (ESP32)

Ini adalah "tangan dan mata" dari sistem.

1.  Buka salah satu file `.ino` dari folder `2_esp32_device/` menggunakan Arduino IDE.
2.  **WAJIB DIUBAH:** Sesuaikan tiga variabel di bagian atas kode:
    ```cpp
    // --- GANTI INI ---
    const char* ssid = "NAMA_WIFI_ANDA";       // WiFi Anda
    const char* password = "PASSWORD_WIFI_ANDA"; // Password WiFi

    // Masukkan IP Laptop dari Langkah 1
    const char* api_host = "[http://192.168.1.10:8000](http://192.168.1.10:8000)";
    // -----------------
    ```
3.  Pastikan *board* ESP32 dan *port* COM sudah benar di Arduino IDE.
4.  Colokkan ESP32 dan klik **Upload**.
5.  Setelah selesai, buka **Serial Monitor** (Baud rate 115200) untuk melihat log.

### Langkah 3: Buka Frontend (Web)

Ini adalah "wajah" dari sistem.

1.  Buka salah satu file `.html` dari folder `1_web_frontend/` di browser (Chrome/Firefox).
2.  **Jika tidak berfungsi**, klik kanan dan edit file HTML.
3.  **WAJIB DIUBAH:** Sesuaikan variabel `api_ip` agar sama dengan IP Laptop Anda:
    ```javascript
    <script>
        // --- GANTI INI DENGAN IP LAPTOP (yg menjalankan Python) ---
        const api_ip = "[http://192.168.1.10:8000](http://192.168.1.10:8000)";
        // --------------------------------------------------------
    </script>
    ```
4.  Simpan file dan *refresh* halaman browser.
5.  Selesai! Sekarang Anda bisa menekan tombol di Web, yang akan mengirim perintah ke API Python, yang kemudian akan diambil oleh ESP32 untuk menyalakan lampu (atau sebaliknya).

## 🎯 Tujuan

Jangan khawatir jika ada bagian yang bingung. Tujuan dari kode ini adalah:
* Memahami alur data: `Web -> API -> ESP32` dan `ESP32 -> API -> Web`.
* Melihat bagaimana Python (FastAPI) bisa menjadi jembatan.
* Menyiapkan *software* Anda sebelum hari-H.

Kita akan membahas ini secara rinci dan merakit sensor/alatnya bersama-sama di **Sesi Luring (31 Oktober)**.

Selamat mencoba!
````
