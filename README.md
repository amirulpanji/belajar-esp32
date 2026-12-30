# ESP32 Smart Home (3-LED Web Controller)

Proyek kontrol 3 lampu LED berbasis **ESP32** melalui jaringan Wi-Fi lokal menggunakan antarmuka web responsif (*dark mode*) yang disimpan langsung di memori flash ESP32 (`PROGMEM`).

## Fitur Utama
- Antarmuka web responsif (*mobile-friendly*) yang bisa diakses langsung lewat `http://<IP_ESP32>/` tanpa file HTML terpisah.
- Kontrol toggle 3 ruangan secara independen via REST API (`GET` untuk baca status, `POST` untuk ubah status).
- Sinkronisasi status awal otomatis secara berurutan agar `WebServer` ESP32 tidak kewalahan.
- Indikator status koneksi (**Online / Offline**) dan tombol **Sinkron Status**.
- Kredensial Wi-Fi dipisahkan ke file `secrets.h` (diabaikan oleh `.gitignore`) agar aman saat di-push ke GitHub.
- `WiFi.setSleep(false)` diaktifkan untuk membantu menjaga respons jaringan lokal tetap stabil.

## Alat & Bahan
- 1× **ESP32 DOIT DEVKIT V1** (dan kabel USB data)
- 3× **LED indikator**
- 3× **Resistor** pembatas arus (**220 Ω** atau **330 Ω** disarankan; umumnya rentang **100 Ω – 1 kΩ** masih aman)
- 1× **Breadboard**
- Kabel jumper secukupnya

## Skema Pin (Wiring)

| Komponen | Pin ESP32 | Endpoint API | Keterangan |
| :--- | :--- | :--- | :--- |
| LED Onboard | `GPIO 2` (`D2`) | - | Berkedip saat menghubungkan Wi-Fi, menyala stabil setelah tersambung |
| Lampu Dapur | `GPIO 4` (`D4`) | `/dapur` | Anoda (+) → Resistor → `D4` |
| Lampu Ruang Tamu | `GPIO 5` (`D5`) | `/tamu` | Anoda (+) → Resistor → `D5` (*strapping pin*, kadang berkedip sekilas saat boot) |
| Lampu Ruang Makan | `GPIO 19` (`D19`) | `/makan` | Anoda (+) → Resistor → `D19` |
| Ground | `GND` | - | Terhubung ke kaki katoda (−) ketiga LED di *rail* negatif breadboard |

> **Catatan rangkaian:** Pin `3V3` tidak perlu dihubungkan ke breadboard karena ketiga LED sudah mendapat daya langsung dari pin GPIO. Jangan menyambungkan LED ke GPIO tanpa resistor.

## Struktur Folder

```text
esp32/
├── esp32.ino            # Kode utama ESP32 + HTML/CSS/JS (PROGMEM)
├── secrets.h            # Kredensial Wi-Fi asli (tidak ikut di-push)
├── secrets.h.example    # Template kredensial Wi-Fi
├── .gitignore           # Mengabaikan secrets.h
└── README.md            # Dokumentasi proyek
```

## Cara Menjalankan

### 1. Siapkan file `secrets.h`
Salin file `secrets.h.example`, ubah namanya menjadi `secrets.h`, lalu isi nama dan password Wi-Fi **2,4 GHz** kamu:

```cpp
#pragma once

const char* WIFI_SSID = "NAMA_WIFI_KAMU";
const char* WIFI_PASSWORD = "PASSWORD_WIFI_KAMU";
```

### 2. Upload ke ESP32
1. Buka `esp32.ino` di **Arduino IDE** (pastikan nama folder sama dengan nama file `.ino`, dan `secrets.h` berada di folder yang sama).
2. Pilih board yang sesuai (misalnya **DOIT ESP32 DEVKIT V1**) dan **Port** USB yang terdeteksi.
3. Klik **Upload**.
4. Buka **Serial Monitor** di baud rate **`115200`**, lalu tekan tombol **`EN`/`RST`** jika diperlukan untuk melihat alamat IP lokal yang didapat ESP32.

### 3. Akses Web Dashboard
Pastikan HP atau laptop terhubung ke jaringan Wi-Fi yang sama dengan ESP32, lalu buka alamat yang tampil di Serial Monitor dengan awalan **`http://`** (bukan `https://`):

```text
http://<IP_ESP32>/
```

## Daftar Endpoint API

Semua endpoint dilengkapi header `Access-Control-Allow-Origin: *`.

| Method | Path | Respons | Fungsi |
| :--- | :--- | :--- | :--- |
| `GET` | `/` | `text/html` | Membuka halaman web dashboard Smart Home |
| `GET` | `/dapur` | `ON` / `OFF` | Membaca status Lampu Dapur |
| `POST` | `/dapur` | `ON` / `OFF` | Membalik (*toggle*) status Lampu Dapur |
| `GET` | `/tamu` | `ON` / `OFF` | Membaca status Lampu Ruang Tamu |
| `POST` | `/tamu` | `ON` / `OFF` | Membalik (*toggle*) status Lampu Ruang Tamu |
| `GET` | `/makan` | `ON` / `OFF` | Membaca status Lampu Ruang Makan |
| `POST` | `/makan` | `ON` / `OFF` | Membalik (*toggle*) status Lampu Ruang Makan |

Contoh tes cepat lewat Terminal/CMD:
```bash
curl -X POST http://<IP_ESP32>/dapur
```

## Troubleshooting Singkat
- **LED tidak menyala padahal rangkaian benar:** Cek ulang polaritas LED (kaki pendek ke `GND`) dan pastikan gelang warna resistor benar—misalnya **330 Ω** (4 gelang: *oranye – oranye – cokelat – emas*), bukan **330 kΩ** (*oranye – oranye – kuning – emas*).
- **Gagal upload (`No serial data received`):** Tahan tombol **`BOOT`** saat mulai proses *Connecting...* dan/atau turunkan *Upload Speed* di menu **Tools** Arduino IDE.
- **Browser *timed out* atau `Destination host unreachable`:** Cek apakah IP ESP32 berubah di Serial Monitor, pastikan perangkat berada di jaringan Wi-Fi 2,4 GHz yang sama, gunakan `http://` bukan `https://`, dan pastikan fitur *AP/Client Isolation* tidak aktif di router (sebagai alternatif, bisa uji lewat hotspot HP atau mode SoftAP ESP32).

## Ide Pengembangan Berikutnya
- [ ] Menambahkan **IP statis** agar alamat akses tidak berubah saat router di-restart
- [ ] Menambahkan tombol **Semua Nyala / Semua Mati** di dashboard
- [ ] Mengganti LED indikator dengan modul **relay** untuk beban sebenarnya *(pastikan selalu berhati-hati dan didampingi orang yang paham instalasi listrik saat bermain dengan tegangan tinggi)*