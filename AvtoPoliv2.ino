#include <Wire.h>


//#include <microLED.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

//#include <Adafruit_NeoPixel.h>

// Налаштування
//#define PIN        5        // Пін підключення до стрічки
//#define NUMPIXELS  5        // Кількість пікселів у стрічці

//Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Адреса I2C для OLED (зазвичай 0x3C)
#define OLED_ADDR 0x3C

#include <EEPROM.h>


Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const uint8_t SOIL1_PIN = A0;
const uint8_t SOIL2_PIN = A1;



#define NUM_LEDS 4     // кількість пікселів у стрічці
#define LED_PIN 5       // пін підключення стрічки

//
//LEDdata pixels[NUM_LEDS];  // буфер пікселів
//microLED strip(pixels, NUM_LEDS, LED_PIN);  // об'єкт


// Налаштування вертикального прогрес-бара
#define VBAR_X 0         // Або 122 — якщо хочеш справа
#define VBAR_W 4         // Ширина 1 символу
#define VBAR_Y 0
#define VBAR_H 64        // Уся висота екрану




#include <GyverButton.h>


#define BTN1_PIN  9
#define BTN2_PIN  8
#define BTN3_PIN  7

GButton butt1(BTN1_PIN);
GButton butt2(BTN2_PIN);
GButton butt3(BTN3_PIN);


//void lightOnOff(boolean value);

unsigned long IntervalWatering = 200;
byte sensorMode = 0;
byte sensorSkipInterval = 0; 
int duringWatering = 8; //second
byte lightMode = 0;
byte lightValue = 0;
boolean lightTroogle = false;
boolean lightTemporary = false;
boolean lightWatering = true;

boolean lightDisplay = true;
byte maxMode = 10;
byte lightValueConv = 0;  

int sensor1Max = 400;
int sensor2Max = 400;

int analog_D1 = 0;
int analog_D2 = 0;
void processWatering();
byte row = 0;
boolean sensorSkipIntervalDo = false;
//
//
//void fillPixels(byte R, byte G, byte B) {
//  for (byte i = 0; i < NUMPIXELS; i++) {
//    pixels.setPixelColor(i, pixels.Color(R, G, B));
//  }
//  pixels.show();
//}
//
//void lightOnOff(bool state){
//
//  if (state) {
//    // Вмикаємо поступово
//    for (byte b = 0; b <= lightValueConv; b++) {
//      pixels.setBrightness(b);
//      pixels.show();
//      delay(15);
//    }
//  } else {
//    // Вимикаємо поступово
//    for (int b = lightValueConv; b >= 0; b--) {
//      pixels.setBrightness(b);
//      pixels.show();
//      delay(15);
//    }
//    // Після повного вимкнення можна очистити:
//
//  }
//  
//}


#include "00_Bitmaps.h"
#include "01_EEPROM.h"
#include "03_AddFunction.h"
#include "04_DrawScreenUI.h"



void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("OLED не знайдено"));
    while (true); // зупинка
  }
  else Serial.println(F("Okey,lets go"));

    butt1.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  butt1.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  butt1.setType(HIGH_PULL);
  butt1.setDirection(NORM_OPEN);

  butt2.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  butt2.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  butt2.setType(HIGH_PULL);
  butt2.setDirection(NORM_OPEN);

  butt3.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  butt3.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  butt3.setType(HIGH_PULL);
  butt3.setDirection(NORM_OPEN);
loadSettingsFromEEPROM();
  
   analog_D1 = constrain(analogRead(A0), 0, 999);
    analog_D2 = constrain(analogRead(A2), 0, 999);
  

  display.clearDisplay();
  display.display();
//
////  strip.clear();             // очистити всі пікселі
////  strip.show();
//   pixels.begin();           // Ініціалізація стрічки
//  
//
//  
//lightValueConv = (byte)map(lightValue, 0, 100, 0, 255);
//pixels.setBrightness(0);  // яскравість 0–255
//lightOnOff(true);
//pixels.show();  
////timerUpdateWateringTimer = millis();

  
}







void loop() {
   butt1.tick();
  butt2.tick();
  butt3.tick();
//  pixels.clear();
//  
//  if(lightTroogle)pixels.setBrightness(lightValueConv);
//  else pixels.setBrightness(0);
////  Serial.print(millis());
//  Serial.print("OOOOOOA  ");
//  Serial.println(lightTroogle);
  
  
  
  

//  
//    switch (lightMode) {
//    case 0: fillPixels(255, 0, 0);   break; // Червоний
//    case 1: fillPixels(0, 255, 0);   break; // Зелений
//    case 2: fillPixels(0, 0, 255);   break; // Синій
//    case 3: fillPixels(255, 255, 0); break; // Жовтий
//    case 4: fillPixels(0, 255, 255); break; // Блакитний
//    case 5: fillPixels(255, 0, 255); break; // Фіолетовий
//    default: fillPixels(255, 255, 255);     // Білий (на випадок помилки)
//  }


  if(!lightDisplay) display.ssd1306_command(SSD1306_DISPLAYOFF);
  else display.ssd1306_command(SSD1306_DISPLAYON);  // Увімкнути дисплей
  
  

  
  static unsigned long timeDisplayOn = 0;
  if (butt2.isSingle() && row < 7) row++;
  if (butt1.isSingle() && row > 0) row--;

    if (butt1.isPress() || butt1.isRelease() || butt1.isClick() || butt1.isDouble() || butt1.isHolded() || butt1.isHold() ||
    butt2.isPress() || butt2.isRelease() || butt2.isClick() || butt2.isDouble() || butt2.isHolded() || butt2.isHold()) {
     timeDisplayOn = millis();  // Запам’ятовуємо час увімкнення
     lightDisplay = true;
     display.ssd1306_command(SSD1306_DISPLAYON);  // Увімкнути дисплей
    }

  if (butt3.isDouble()) lightTroogle= !lightTroogle;
  
 if (butt3.isSingle()) {
    lightDisplay = !lightDisplay;
    if (lightDisplay) {
      timeDisplayOn = millis();  // Запам’ятовуємо час увімкнення
      display.ssd1306_command(SSD1306_DISPLAYON);  // Увімкнути дисплей
//       if(lightTemporary){
//      lightOnOff(true);
//      lightTroogle = true;
//    }
    
    } else {
      display.ssd1306_command(SSD1306_DISPLAYOFF); // Вимкнути дисплей
//        if(lightTemporary){
//      lightOnOff(false);
//      lightTroogle = false;
//    }
    }

    
  }

  // Якщо дисплей увімкнено — перевіряємо, чи минуло 3 хвилини
  if (lightDisplay && (millis() - timeDisplayOn >= 30000 )) { //180000
    lightDisplay = false;
   // display.ssd1306_command(SSD1306_DISPLAYOFF);  // Вимикаємо дисплей
//    if(lightTemporary){
//      lightOnOff(false);
//      lightTroogle = false;
//    }
  }
  
  
  static unsigned long timerUpdateAnalogD = millis();    
  if(millis() - timerUpdateAnalogD > 15000){ 
    analog_D1 = constrain(analogRead(A0), 0, 999);
    analog_D2 = constrain(analogRead(A2), 0, 999); 
    timerUpdateAnalogD = millis();
}



  
  drawScreenUI();  
//  pixels.show();
}





//void lightOnOff(boolean value){
//    if(value){
//      for(byte i = 0; i < lightValueConv; i++){
//           strip.setBrightness(i);  
//          delay(2);
//      }
//    }
//    else{
//      for(byte i = lightValueConv; i > 0; i--){
//           strip.setBrightness(i);  
//          delay(2);
//      }
//    }
//    
//}


//#define COUNT_ARR_ELEMENT 17
//
//float getAverageChange(int* data) {
//  int sum = 0;
//  int count = 0;
//
//  for (int i = 1; i < 24; i++) {
//    if (data[i] != -1 && data[i - 1] != -1) {
//      sum += abs(data[i] - data[i - 1]);
//      count++;
//    }
//  }
//
//  if (count == 0) return 0;
//  return (float)sum / count;
//}
//
//
//void drawSensorGraph(int* data) {
//  const int graphX = 0;
//  const int graphY = 0;
//  const int graphWidth = 128;
//  const int graphHeight = 32;
//
//  int prevX = -1;
//  int prevY = -1;
//
//  for (int i = 0; i < COUNT_ARR_ELEMENT; i++) {
//    if (data[i] == -1) continue;  // пропускаємо пусті
//
//    int x = map(i, 0, COUNT_ARR_ELEMENT-1, graphX, graphX + graphWidth - 1);
//    int y = map(data[i], 0, 1023, graphY + graphHeight, graphY);  // інвертуємо вісь Y
//
//    display.drawCircle(x, y, 1, SSD1306_WHITE);
//
//    if (prevX != -1) {
//      display.drawLine(prevX, prevY, x, y, SSD1306_WHITE);
//    }
//
//    prevX = x;
//    prevY = y;
//  }
//}



//byte arrValueSensor[COUNT_ARR_ELEMENT] = {0};  // решта ініціалізується -1 автоматично
//
//void updateSensorLog() {
//  static unsigned long timerSpeed = 0;
//  if(sensorMode != 0){
//    if (millis() - timerSpeed >= 1000UL) {  // раз на годину  * 60 * 60
//    timerSpeed = millis();  // оновлюємо таймер
//
//    bool added = false;
//    for (byte i = 0; i < COUNT_ARR_ELEMENT; i++) {
//      if (arrValueSensor[i] == 0) {
//        if(sensorMode == 1 || sensorMode == 2) arrValueSensor[i] = (byte)map(analog_D1 + analog_D2, 0, 999 + 999, 1, 255);  
//        else if(sensorMode == 3)arrValueSensor[i] = (byte)map(analog_D1, 0, 999, 1, 255);  
//        else if(sensorMode == 4)arrValueSensor[i] = (byte)map(analog_D2, 0, 999, 1, 255);    
//        
//        added = true;
//        break;
//      }
//    }
//
//    if (!added) {
//      // Масив заповнений – зсуваємо вліво
//      for (byte i = 0; i < COUNT_ARR_ELEMENT; i++) {
//        arrValueSensor[i] = arrValueSensor[i + 1];
//      }
//      // Записуємо нові значення в останній елемент
//         if(sensorMode == 1 || sensorMode == 2) arrValueSensor[COUNT_ARR_ELEMENT-1] = (byte)map(analog_D1 + analog_D2, 0, 999 + 999, 1, 255);  
//        else if(sensorMode == 3)arrValueSensor[COUNT_ARR_ELEMENT-1] = (byte)map(analog_D1, 0, 999, 1, 255);  
//        else if(sensorMode == 4)arrValueSensor[COUNT_ARR_ELEMENT-1] = (byte)map(analog_D2, 0, 999, 1, 255);  
//    }
//    for(int i=0;i<COUNT_ARR_ELEMENT;i++){
//      Serial.print(arrValueSensor[i]);
//      Serial.print(" ");
//    }
//    Serial.println("");
//
//    
//  }
//  }
//
//  
//}
//
