#include <Wire.h>



#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>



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
#define MOTOR_PIN  3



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



unsigned long IntervalWatering = 200;
byte sensorMode = 0;
byte sensorSkipInterval = 0; 
int duringWatering = 8; //second
byte lightMode = 0;
byte lightValue = 0;
boolean lightTroogle = false;
boolean displayTemporary = false;
boolean lightWatering = true;

boolean lightDisplay = true;
byte maxMode = 10;
byte lightValueConv = 0;  

int displayTimeWorking = 400;
int timeSensorLog = 1;

int analog_D1 = 0;
int analog_D2 = 0;
void processWatering();
int row = -1;
boolean sensorSkipIntervalDo = false;
boolean graphDisplayOn = false;

bool isWatering = false;
unsigned long wateringStartTime = 0;


#define COUNT_ARR_ELEMENT 24
int arrValueSensor[COUNT_ARR_ELEMENT] = {-1};  // решта ініціалізується -1 автоматично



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

  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, LOW);
  
loadSettingsFromEEPROM();
  
   analog_D1 = constrain(analogRead(A0), 0, 999);
    analog_D2 = constrain(analogRead(A2), 0, 999);
  

  display.clearDisplay();
  display.display();
}







void loop() {
   butt1.tick();
  butt2.tick();
  butt3.tick();
   displayWorking();  

 if(graphDisplayOn == false && !isWatering){
  buttonRowCheck();
  if (butt2.isSingle() && row < 7 + (displayTemporary ? 1 : 0)) row++;
  if (butt1.isSingle() && row > -1) row--;
  drawScreenUI(); 
 } 

  handleWateringScreen(butt3);
 if(isWatering) digitalWrite(MOTOR_PIN,HIGH);
 else digitalWrite(MOTOR_PIN,LOW);
 
  
  static unsigned long timerUpdateAnalogD = millis();    
  if(millis() - timerUpdateAnalogD > 15000){ 
    analog_D1 = constrain(analogRead(A0), 0, 999);
    analog_D2 = constrain(analogRead(A2), 0, 999); 
    timerUpdateAnalogD = millis();
}



  if(sensorMode!=0) updateSensorLog();
 if(graphDisplayOn == true) drawSensorGraph(arrValueSensor);
 if(graphDisplayOn == true && (butt1.isDouble() || butt2.isDouble() || butt2.isSingle() || butt1.isSingle() )) graphDisplayOn = false;
  display.display();
  
  
}








void drawSensorGraph(int* data) {
  const int labelWidth = 24;      // відступ зліва для підписів
  const int timeHeight = 8;       // нижній відступ для шкали часу
  const int graphX = labelWidth;  // старт X
  const int graphY = 0;           // верхній край графіка
  const int graphWidth = 128 - labelWidth;
  const int graphHeight = 64 - timeHeight;
  static int dinamicCountArrElement = COUNT_ARR_ELEMENT;

  dinamicCountArrElement = handleAcceleratedButton(butt2, dinamicCountArrElement, 3, COUNT_ARR_ELEMENT, true);
  dinamicCountArrElement = handleAcceleratedButton(butt1, dinamicCountArrElement, 3, COUNT_ARR_ELEMENT, false);

  int startIndex = COUNT_ARR_ELEMENT - dinamicCountArrElement;
  

  // Знаходимо мін, макс, середнє
  int minVal = 10000, maxVal = -10000, sum = 0, count = 0;
  for (int i = startIndex; i < COUNT_ARR_ELEMENT; i++) {
    if (data[i] != -1) {
      if (data[i] < minVal) minVal = data[i];
      if (data[i] > maxVal) maxVal = data[i];
      sum += data[i];
      count++;
    }
  }
  if (count == 0) return;
  int avgVal = sum / count;
  if (minVal == maxVal) maxVal += 1;

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Горизонтальні лінії та підписи
  int yTop = graphY;
  int yBot = graphY + graphHeight - 5;  // піднято на 4 пікселі

  display.drawLine(graphX, yTop, graphX + graphWidth - 1, yTop, SSD1306_WHITE);
  display.drawLine(graphX, yBot, graphX + graphWidth - 1, yBot, SSD1306_WHITE);

  // Вертикальні межі
  display.drawLine(graphX, yTop, graphX, yBot, SSD1306_WHITE);
  display.drawLine(graphX + graphWidth - 1, yTop, graphX + graphWidth - 1, yBot, SSD1306_WHITE);

  // Підписи зліва
  display.setCursor(0, yTop);
  display.print(maxVal);
  display.setCursor(0, (yTop + yBot) / 2 - 3);
  display.print(avgVal);
  display.setCursor(0, yBot - 6);
  display.print(minVal);

  // Графік
  int prevX = -1, prevY = -1;

for (int i = 0; i < dinamicCountArrElement; i++) {
  if (data[i] == -1) continue;

  int x = map(i, 0, dinamicCountArrElement - 1, graphX, graphX + graphWidth - 1);
  int y = map(data[i+startIndex], minVal, maxVal, yBot, yTop);

  // Основна точка графіка
  display.drawPixel(x, y, SSD1306_WHITE);
  if (prevX != -1) {
    display.drawLine(prevX, prevY, x, y, SSD1306_WHITE);
  }

  prevX = x;
  prevY = y;
//
  // Штрихпунктир вниз
  for (int yy = y + 1; yy <= yBot; yy += 4) {
    display.drawPixel(x, yy, SSD1306_WHITE);
  }
//}
}
  
    
    


  // Часова шкала знизу (3 підписи: 0, 24, 48)

  
display.drawLine(graphX-2, graphY, graphX+ 2, graphY, SSD1306_WHITE);
display.drawLine(graphX-2, graphY + yBot/2, graphX+2, graphY + yBot/2, SSD1306_WHITE);
display.drawLine(graphX-2, graphY + yBot, graphX+2, graphY + yBot, SSD1306_WHITE);
  
  for (int i = 0; i < 3; i++) {
  int pointIndex = (2 - i) * (dinamicCountArrElement/2);  // Зворотній порядок: 48, 24, 0
  int x = map(i*(dinamicCountArrElement/2), 0, dinamicCountArrElement, graphX, graphX + graphWidth - 1);

  // Короткі засічки на вертикальній шкалі (Y-ось)

  int yMax = map(maxVal, minVal, maxVal, graphY + graphHeight - 1, graphY);
int yAvg = map(avgVal, minVal, maxVal, graphY + graphHeight - 1, graphY);
int yMin = map(minVal, minVal, maxVal, graphY + graphHeight - 1, graphY);


////////////////////////////////



//int intervalPixel = int(graphWidth/(COUNT_ARR_ELEMENT/2));
//for(byte i = 0; i< int(graphHeight/intervalPixel);i++){
//for(byte b=0; b<COUNT_ARR_ELEMENT/2 + 2;b++){
//  display.drawPixel(graphX + b*intervalPixel, graphY + intervalPixel*i, SSD1306_WHITE);
// display.drawLine(graphX + b*intervalPixel -1, graphY + intervalPixel*i, graphX + b*intervalPixel +1, graphY + intervalPixel*i, SSD1306_WHITE);
//}
//}  

  // Засічка вниз
  display.drawLine(x, yBot -2, x, yBot + 2, SSD1306_WHITE);

  // Обчислення часу
  unsigned long totalMinutes = timeSensorLog * pointIndex;
  float timeValue;
  const char* unit;

  if (totalMinutes < 60) {
    timeValue = totalMinutes;
    unit = "m";
  } else if (totalMinutes < 60 * 48) {
    timeValue = totalMinutes / 60.0;
    unit = "h";
  } else {
    timeValue = totalMinutes / 1440.0;
    unit = "d";
  }

  // Вивід часу — без ".0", якщо воно ціле
  char buf[8];
  if (fmod(timeValue, 1.0) == 0.0) {
    sprintf(buf, "%d", (int)timeValue);
  } else {
    dtostrf(timeValue, 4, 1, buf);  // до десятої
  }

  // Підпис — піднятий на ~4 пікселі
  display.setCursor(x - 14, yBot + 4);
  display.print(buf);
  display.print(unit);
}


  display.display();
}











void updateSensorLog() {
  static unsigned long timerSpeed = 0;
  if(sensorMode != 0){
    if (millis() - timerSpeed >= timeSensorLog*1000) {  // раз на годину  * 60 * 60
    timerSpeed = millis();  // оновлюємо таймер

    bool added = false;
    for (byte i = 0; i < COUNT_ARR_ELEMENT; i++) {
      if (arrValueSensor[i] == -1) {
        if(sensorMode == 1) arrValueSensor[i] = map(analog_D1 + analog_D2, 0, 999 + 999, 0, 999);  
        else if(sensorMode == 2)arrValueSensor[i] = map(analog_D1, 0, 999, 0, 255);  
        else if(sensorMode == 3)arrValueSensor[i] = map(analog_D2, 0, 999, 1, 255);    
        
        added = true;
        break;
      }
    }

    if (!added) {
      // Масив заповнений – зсуваємо вліво
      for (byte i = 0; i < COUNT_ARR_ELEMENT; i++) {
        arrValueSensor[i] = arrValueSensor[i + 1];
      }
      // Записуємо нові значення в останній елемент
         if(sensorMode == 1 ) arrValueSensor[COUNT_ARR_ELEMENT-1] = map(analog_D1 + analog_D2, 0, 999 + 999, 0, 999);  
        else if(sensorMode == 2)arrValueSensor[COUNT_ARR_ELEMENT-1] = analog_D1;
        else if(sensorMode == 3)arrValueSensor[COUNT_ARR_ELEMENT-1] = analog_D2; 
    }
   

    
  }
  }

  
}
