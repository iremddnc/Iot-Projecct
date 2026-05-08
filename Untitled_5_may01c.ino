#include "arduino_secrets.h"
#include <pgmspace.h>
#include "thingProperties.h"
#include <U8g2lib.h> 
#include <Wire.h>
#include <DHT.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

#define ROLE_PIN 13    
#define BUZZER_PIN 12  
#define SIZINTI_PIN 34 
#define DHTPIN 15
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
bool alarmCalindi = false;

void setup() {
  Serial.begin(115200);
  pinMode(ROLE_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  digitalWrite(ROLE_PIN, HIGH); 
  digitalWrite(BUZZER_PIN, LOW); 
  
  u8g2.begin();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  dht.begin();

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection, false); 
}

void loop() {
  ArduinoCloud.update(); 
  
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  int sizintiVal = analogRead(SIZINTI_PIN); 

  if (!isnan(h) && !isnan(t)) {
    sicaklik = t;
    nem = h;
  }

  u8g2.clearBuffer(); 

  // --- KRİTİK SENKRONİZASYON MANTIĞI ---
  if (sizintiVal < 3000 || vana_kontrol == 1) { 
    
    // Eğer sızıntıdan dolayı kapandıysa
    if(sizintiVal < 3000) {
        u8g2.drawStr(0, 15, "!!! SIZINTI !!!");
        digitalWrite(ROLE_PIN, LOW); 
        vanaDurum = 0; 
        
        if (!alarmCalindi) {
          // --- MESAJ GÜNCELLEME ---
          mesaj = "TEHLIKE: Sızıntı algılandı! Valf tahliye moduna alındı.";
          
          tone(BUZZER_PIN, 1000); 
          delay(300); 
          noTone(BUZZER_PIN); 
          alarmCalindi = true; 
        }
    } 
    // Eğer Dashboard'dan manuel kapatıldıysa
    else {
        u8g2.drawStr(0, 15, "MANUEL KONTROL");
        digitalWrite(ROLE_PIN, HIGH); 
        vanaDurum = 1;
    }
    
    u8g2.drawStr(0, 30, vanaDurum == 0 ? "VALF: ACIK" : "VALF: KAPALI");
  } 
  else {
    // STABİL DURUM
    if(alarmCalindi) {
       mesaj = "Sistem normale döndü, sızıntı kesildi.";
    }
    alarmCalindi = false;
    noTone(BUZZER_PIN); 
    digitalWrite(ROLE_PIN, HIGH); 
    vanaDurum = 1; 
    
    u8g2.drawStr(0, 15, "Sistem: STABIL");
    u8g2.drawStr(0, 30, "Vana: KAPALI");
  }

  // Nem ve Sıcaklık Sabit Ekran
  u8g2.drawLine(0, 35, 128, 35); 
  char tempBuf[25], humBuf[25];
  sprintf(tempBuf, "Sicaklik: %.1f C", t);
  sprintf(humBuf, "Nem: %%%.1f", h);
  u8g2.drawStr(0, 50, tempBuf);
  u8g2.drawStr(0, 64, humBuf);
  
  u8g2.sendBuffer(); 
}

// Bulut fonksiyonları (Anlık tepki için)
void onVanaDurumChange() { }

void onVanaKontrolChange() {
  // Dashboard'dan Switch çekildiğinde anında röleyi tetikle
  digitalWrite(ROLE_PIN, vana_kontrol ? HIGH : LOW);
  
  // --- MESAJ GÜNCELLEME ---
  if(vana_kontrol == 1) {
    mesaj = "Bilgi: Valf manuel olarak kapatıldı.";
  } else {
    mesaj = "Bilgi: Valf manuel olarak açıldı.";
  }
}

void onNemChange() {}
void onSicaklikChange() {}
void onMesajChange() {}