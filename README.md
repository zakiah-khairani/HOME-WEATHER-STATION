# Home Weather Station | IoT Dashboard

Dashboard monitoring cuaca berbasis web secara *real-time* yang terhubung dengan mikrokontroler **ESP32** (simulasi **Wokwi** maupun perangkat fisik) melalui protokol **MQTT over WebSocket (WSS)**.

---

## ✨ Fitur Utama

- **Monitoring Real-Time**: Memantau **suhu (°C)**, **kelembapan (%)**, dan **kecepatan angin (km/h)** secara langsung dari broker MQTT.
- **Grafik & Indikator Interaktif**: Dilengkapi *sparkline*, *speedometer gauge* kelembapan, indikator tekanan udara/AQI/UV, serta grafik tren 24 jam menggunakan **Chart.js**.
- **Manajemen Perangkat (`Devices`)**: Menampilkan status online/offline, baterai, kekuatan sinyal, versi firmware, dan topik MQTT tiap sensor.
- **Laporan & Ekspor Data (`Reports`)**: Ringkasan data cuaca per 24 jam, 7 hari, atau 30 hari dengan fitur **Ekspor CSV**.
- **Pengaturan Fleksibel (`Settings`)**: Ubah nama stasiun, broker MQTT, port, SSL, dan topik langsung dari browser (tersimpan di `localStorage`).
- **Peringatan Otomatis (`Alerts`)**: Notifikasi otomatis ketika nilai sensor melewati ambang batas yang ditentukan.

---

## 🛠️ Teknologi & Library

- **Frontend**: HTML5, CSS3, JavaScript (Single-File Dashboard)
- **MQTT Client**: [Paho MQTT](https://eclipse.dev/paho/) (`mqttws31.min.js`)
- **Visualisasi Grafik**: [Chart.js](https://www.chartjs.org/)
- **Perangkat Keras / Simulasi**: ESP32 & [Wokwi](https://wokwi.com/) (`sketch.ino`, `diagram.json`, `libraries.txt`)

---

## 📂 Struktur File

```text
├── index.html              # Dashboard web utama (siap di-host di GitHub Pages)
├── sketch.ino              # Kode program ESP32 untuk membaca sensor & kirim MQTT
├── diagram.json            # Skema rangkaian simulasi Wokwi
├── libraries.txt           # Daftar library Arduino/ESP32 yang dibutuhkan
├── wokwi-project.txt       # Informasi proyek Wokwi
└── README.md               # Dokumentasi repository
```

---

## 📡 Konfigurasi MQTT Default

| Parameter | Nilai Default |
| :--- | :--- |
| **Broker Host** | `broker.emqx.io` |
| **Port (WebSocket SSL)** | `8084` (`useSSL: true`) |
| **Topik Suhu** | `weather/suhu` |
| **Topik Kelembapan** | `weather/kelembapan` |
| **Topik Angin** | `weather/angin` |

> **Tips:** Jika ingin menghindari bentrok data di broker publik `broker.emqx.io`, ganti topik pada `sketch.ino` dan `index.html` dengan awalan unik milik Anda (contoh: `hws-anda/weather/suhu`).

---

## 🚀 Cara Menjalankan

### 1. Menjalankan Pengirim Data (Wokwi / ESP32)
1. Buka proyek di [Wokwi](https://wokwi.com/) menggunakan file `sketch.ino`, `diagram.json`, dan `libraries.txt`.
2. Klik **Start Simulation**.
3. Pastikan Serial Monitor menampilkan pesan bahwa koneksi ke broker MQTT berhasil.

### 2. Meng-host Dashboard di GitHub Pages (Agar Bisa Diakses Orang Lain)
1. Upload `index.html` dan `README.md` ke repository GitHub ini.
2. Buka tab **Settings → Pages**.
3. Pada bagian **Build and deployment**, pilih branch `main` dan folder `/ (root)`, lalu klik **Save**.
4. Tunggu beberapa saat hingga URL HTTPS GitHub Pages aktif:
   ```text
   https://<username>.github.io/<nama-repo>/
   ```
5. *(Opsional)* Tampilkan URL tersebut di bagian **About** repository dengan mengklik ikon **⚙️ (Settings)** di sebelah kanan atas **About**, lalu tempel URL pada kolom **Website** dan klik **Save changes**.

---

## 📄 Lisensi

Proyek ini dibuat untuk keperluan pembelajaran dan monitoring IoT. Silakan digunakan dan dimodifikasi sesuai kebutuhan.