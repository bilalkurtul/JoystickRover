# JoystickRover — İki ESP32 ile Kablosuz Araç

Bir ESP32 joystick ve basılı tutulması gereken emniyet düğmesini okur, komutları ESP-NOW ile ikinci ESP32'ye yollar. Alıcı TB6612FNG sürücüsünü yönetir ve 350 ms yeni komut gelmezse motor çıkışlarını kapatır. Bu, drone uçuş kontrolcüsü değil; tekerlekli araç eğitim prototipidir.

## Gerekenler
- 2 × klasik ESP32 DevKit
- 2 eksenli analog joystick modülü, TB6612FNG çift motor sürücü
- 2 adet düşük gerilimli DC redüktörlü motor ve uygun pil
- Tekerlek/şasi, ortak bağlantı kabloları

## Bağlantılar
**Verici:** joystick X → GPIO34, Y → GPIO35, VCC → 3V3, GND → GND; emniyet butonu GPIO27 ile GND arasına. Buton basılı değilken motor komutu devre dışı kalır.

**Alıcı/TB6612FNG:** AIN1 → GPIO18, AIN2 → GPIO19, PWMA → GPIO23; BIN1 → GPIO16, BIN2 → GPIO17, PWMB → GPIO22; STBY → GPIO21. VCC → 3V3; VM → motorlara uygun düşük gerilim beslemesi; tüm GND'ler ortak.

## Çalıştırma
PlatformIO'da `platformio.ini` bulunan proje klasörünü aç. Verici ve alıcıyı ayrı kartlara yükle. Önce şasiyi havaya kaldırarak yönleri doğrula; motor kabloları tersse yön pinlerini değiştir. Motorların kalkış/kilitlenme akımını sürücü ve pil sınırlarıyla karşılaştır.

## Sınırlar
ESP-NOW yayın paketleri bu örnekte kimlik doğrulamalı değildir; menzil ve parazit performansı doğrulanmadı. Engel algılama yoktur. Gerçek drone/araç güvenlik sistemi olarak kullanma. Donanım testi yapılmadı.
