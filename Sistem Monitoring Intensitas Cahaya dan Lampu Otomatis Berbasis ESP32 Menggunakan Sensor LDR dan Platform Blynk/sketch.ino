#define BLYNK_TEMPLATE_ID "TMPL6K5aIV3_8"
#define BLYNK_TEMPLATE_NAME "Monitoring Cahaya"
#define BLYNK_AUTH_TOKEN "ahzZZuJiRWmlMdQrgTuG2gtrfBi7N9de"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Konfigurasi Pin
#define LDR_PIN 34
#define LED_PIN 2

// Konfigurasi WiFi bawaan Wokwi
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

BlynkTimer timer;

void kirimDataSensor() {
  // --- INI BARIS YANG HARUS DITAMBAHKAN ---
  int nilaiLDR = analogRead(LDR_PIN); 
  // ----------------------------------------
  
  int statusLampu;

  if (nilaiLDR < 2000) {
    digitalWrite(LED_PIN, HIGH);
    statusLampu = 1;
    Serial.println("Kondisi: GELAP -> Lampu NYALA");
  } else {
    digitalWrite(LED_PIN, LOW);
    statusLampu = 0;
    Serial.println("Kondisi: TERANG -> Lampu MATI");
  }

  Serial.print("Nilai LDR saat ini: ");
  Serial.println(nilaiLDR);

  Blynk.virtualWrite(V0, nilaiLDR);
  Blynk.virtualWrite(V1, statusLampu);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  // Menghubungkan ke server Blynk via WiFi Wokwi
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Mengatur agar fungsi kirim data berjalan otomatis setiap 2 detik
  timer.setInterval(2000L, kirimDataSensor);
}

void loop() {
  Blynk.run();
  timer.run();
}