# 📡 2.4 GHz RF & Sinyal Analiz Merkezi (ESP32-C3 + nRF24L01+)
<img width="3024" height="4032" alt="rf1" src="https://github.com/user-attachments/assets/f24cd786-cd0c-48b2-a75d-812ca8842f6f" />
<img width="3024" height="4032" alt="rf2" src="https://github.com/user-attachments/assets/1fcf733b-5842-4764-bfda-896c8e1c9246" />
<img width="1863" height="920" alt="ESP32 1-2" src="https://github.com/user-attachments/assets/729eada9-cde1-4b34-9690-dbbf3136e5ff" />
<img width="1873" height="1048" alt="ESP32 1-1" src="https://github.com/user-attachments/assets/b13b5252-9028-4316-afc4-4c7396550e02" />


**ESP32-C3 Super Mini** ve **nRF24L01+** RF modülü kullanılarak geliştirilmiş; dahili web sunucusu üzerinden gerçek zamanlı 2.4 GHz spektrum analizi, waterfall (şelale) grafiği, Wi-Fi/Bluetooth (BLE) taraması, yakınlık radarı ve istemci stres testi simülasyonu sunan gömülü sistem laboratuvarı.

---

## 🚀 Özellikler

- **Canlı 2.4 GHz Spektrum & Waterfall (Şelale) Grafiği:** nRF24L01+ ile 80 farklı frekans kanalı (2400 MHz – 2479 MHz) üzerinden gerçek zamanlı taşıyıcı sinyali ve parazit yoğunluğu görselleştirmesi.
- **Wi-Fi & Bluetooth (BLE) Tarayıcı:** Çevredeki kablosuz ağların ve BLE cihazlarının tespit edilmesi, şifreleme türlerinin belirlenmesi ve 1–13 arası Wi-Fi kanal yoğunluğu grafiği.
- **OUI Üretici Tespiti & FSPL Mesafe Tahmini:** MAC adresi üzerinden donanım üreticisinin (Apple, Samsung, Espressif, TP-Link, ASUS vb.) belirlenmesi ve RSSI değerine göre yaklaşık mesafe hesabı.
- **Hedef Takip Radarı:** Seçilen tek bir Wi-Fi ağına veya Bluetooth cihazına kilitlenerek anlık sinyal çubuğu ve Web Audio API tabanlı sesli yakınlık uyarısı.
- **Yoğun Bağlantı (Stres Testi) Simülasyonu:** Eğitim ve laboratuvar testleri için seçilen kanal üzerinde sanal istemci trafiği ve spektrum yükü simülasyonu.
- **Canlı Olay Günlüğü & CSV Raporlama:** Ortama yeni giren/ayrılan cihazların anlık kaydı ve tarama sonuçlarının tek tıkla `.csv` formatında dışa aktarılması.

---

## 🛠️ Donanım Bağlantıları

Sistemin kararlı çalışması ve nRF24L01+ modülünün anlık akım çekimlerinde ESP32-C3'ün reset atmaması için **3.3V ile GND arasına 10µF – 47µF elektrolitik ve 100nF seramik kapasitör** bağlanması önerilir.

| nRF24L01+ Pini | ESP32-C3 Super Mini Pini | Kart Konumu | Görevi |
| :--- | :--- | :--- | :--- |
| **1 - GND** | `GND` | Sağ Header - Pin 2 | Ortak Toprak (Şase) |
| **2 - VCC** | `3V3` | Sağ Header - Pin 3 | **3.3V** Besleme *(5V bağlamayınız)* |
| **3 - CE** | `GPIO20` | Sol Header - Pin 7 | Chip Enable |
| **4 - CSN** | `GPIO21` | Sol Header - Pin 8 | SPI Chip Select |
| **5 - SCK** | `GPIO4` | Sağ Header - Pin 4 | SPI Saat Sinyali |
| **6 - MOSI** | `GPIO6` | Sol Header - Pin 2 | SPI Veri Çıkışı |
| **7 - MISO** | `GPIO5` | Sol Header - Pin 1 | SPI Veri Girişi |
| **8 - IRQ** | Bağlı Değil | - | Kullanılmıyor |

Devre Şeması
[ESP32-C3-RF-Scanner-Lab.pdf](https://github.com/user-attachments/files/36347741/ESP32-C3-RF-Scanner-Lab.pdf)



---

## 💻 Kurulum ve Yükleme

1. **Arduino IDE** üzerinde `esp32` kart paketinin kurulu olduğundan emin olun.
2. Kütüphane Yöneticisi'nden (**Library Manager**) aşağıdaki kütüphaneleri yükleyin:
   - `RF24` (TMRh20)
   - `NimBLE-Arduino` (h2zero)
3. `.ino` kaynak kodunu açın ve **Tools** menüsünden şu ayarları seçin:
   - **Board:** `ESP32C3 Dev Module`
   - **USB CDC On Boot:** `Enabled` *(Seri port çıktısı için)*
   - **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)` *(Wi-Fi + BLE birlikte derlemek için zorunludur)*
4. Kodu karta yükleyin ve ardından kart üzerindeki **RST** butonuna bir kez basın.

---

## 🌐 Kullanım

1. Telefon veya bilgisayarınızın Wi-Fi ayarlarından cihazın oluşturduğu erişim noktasına bağlanın:
   - **Ağ Adı (SSID):** `RF_Scanner_Lab`
   - **Şifre:** `12345678`
2. Tarayıcınızı açın ve adres çubuğuna **`http://192.168.4.1`** yazın.
3. **Tam Tarama Başlat** butonuna tıklayarak çevredeki Wi-Fi ve Bluetooth cihazlarını analiz edin.

---

## ⚠️ Yasal Uyarı
Bu proje tamamen **eğitim, kablosuz ağ optimizasyonu ve RF sinyal analizi** amacıyla geliştirilmiştir. Yalnızca kendi ağlarınızda ve izinli laboratuvar ortamlarında kullanınız.
