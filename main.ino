#include <DHT11.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_GFX.h>
#include <Wire.h>

#define BUTTON_Pin 3
#define BUZZER_Pin 4

// RGB LED PINLERI
#define RED_Pin 5
#define GREEN_Pin 6
#define BLUE_Pin 7

DHT11 dht11(2);
Adafruit_SH1106G display(128, 64, &Wire, -1);

int mod = 0; // 0 : Ayar, 1 : Çalışma, 2 : Bitiş
int ayarlananDakika = 25;
int pot_deger = 0;

// millis() ile zaman kontrolü
long kalanSaniye = 0;
unsigned long sonZaman = 0;
unsigned long sonSensorOkuma = 0;

int temperature = 0;
int humidity = 0;
int result = -1;

// --- ORTAK ANOT RGB RENK FONKSİYONU ---
// Ortak Anot olduğu için LOW (0) LED'i yakar, HIGH (1) söndürür.
void rgbRenk(bool red, bool green, bool blue) 
{
  digitalWrite(RED_Pin, !red);     // red = true ise pin LOW olur (YANAR)
  digitalWrite(GREEN_Pin, !green); // green = true ise pin LOW olur (YANAR)
  digitalWrite(BLUE_Pin, !blue);   // blue = true ise pin LOW olur (YANAR)
}

void setup()
{
  Serial.begin(9600);
  pinMode(BUTTON_Pin, INPUT_PULLUP); 
  pinMode(BUZZER_Pin, OUTPUT);

  // RGB PIN CIKISLARI
  pinMode(RED_Pin, OUTPUT);
  pinMode(GREEN_Pin, OUTPUT);
  pinMode(BLUE_Pin, OUTPUT);

  display.begin(0x3C, true);
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
}

void loop()
{
  unsigned long suankiZaman = millis();

  // --- 1. DHT11 SENSÖR OKUMA ---
  if(suankiZaman - sonSensorOkuma >= 2000)
  {
    sonSensorOkuma = suankiZaman;
    result = dht11.readTemperatureHumidity(temperature, humidity);
  }

  // --- 2. BUTON OKUMA VE MOD GEÇİŞLERİ ---
  if (digitalRead(BUTTON_Pin) == LOW) 
  {
    delay(50); // Sıçrama (Debounce) önleme
    if (digitalRead(BUTTON_Pin) == LOW) 
    {
      if (mod == 0) 
      {
        kalanSaniye = (long)ayarlananDakika * 60;
        sonZaman = millis();
        mod = 1; 
      }
      else if (mod == 1)
      {
        mod = 0; 
      }
      else if (mod == 2)
      {
        noTone(BUZZER_Pin);
        mod = 0; 
      }

      while(digitalRead(BUTTON_Pin) == LOW); 
    }
  }

  // --- 3. EKRAN TEMİZLEME VE ÜST BAŞLIK ---
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(32, 0);
  display.print("SMART DESK");

  // --- 4. SWITCH-CASE MOD LİSTESİ ---
  switch(mod)
  {
    case 0:
    {
      // AYAR MODU: MAVİ LED 🔵
      rgbRenk(false, false, true);

      pot_deger = analogRead(A0);
      int dilim = map(pot_deger, 0, 1020, 1, 12); 
      
      if (dilim == 1) {
        ayarlananDakika = 1; 
      } else {
        ayarlananDakika = (dilim - 1) * 5; 
      }

      display.setTextSize(2);
      display.setCursor(32, 18);
      display.print(ayarlananDakika);
      display.print(" Dk");
      break;
    }

    case 1:
    {
      // ÇALIŞMA MODU: KIRMIZI LED 🔴
      rgbRenk(true, false, false);

      if (suankiZaman - sonZaman >= 1000) 
      {
        sonZaman = suankiZaman;
        kalanSaniye--;

        if (kalanSaniye <= 0) 
        {
          mod = 2; 
        }A
      }

      int d = kalanSaniye / 60;
      int s = kalanSaniye % 60;

      display.setTextSize(2);
      display.setCursor(34, 18);
      if (d < 10) display.print("0");
      display.print(d);
      display.print(":");
      if (s < 10) display.print("0");
      display.print(s);

      break;
    }

    case 2:
    {
      // BİTİŞ MODU: YEŞİL LED 🟢 (Bip yaparken flaşör şeklinde yanıp sönsün)
      display.setTextSize(2);
      display.setCursor(8, 18);
      display.print("SURE DOLDU");

      if ((millis() / 500) % 2 == 0) {
        tone(BUZZER_Pin, 1000);
        rgbRenk(false, true, false); // Yeşil Yan
      } else {
        noTone(BUZZER_Pin);
        rgbRenk(false, false, false); // Sön
      }
      break;
    }
  }

  // --- 5. SICAKLIK VE NEM ÖLÇÜMÜ ---
  display.setTextSize(1);
  if(result == 0) 
  {
    display.setCursor(64, 52);
    display.print(temperature);
    display.print((char)247); 
    display.print("C %");
    display.print(humidity);
  } 
  else 
  {
    display.setCursor(64, 52);
    display.print("--");
    display.print((char)247);
    display.print("C %--");
  }

  display.display();
}
