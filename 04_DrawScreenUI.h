


const int barX = (SCREEN_WIDTH - 100) / 2;
const int barY = (SCREEN_HEIGHT - 10) / 2;




void drawScreenUI(){
      
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
 // if(row ==0)display.drawBitmap(5, 1, arrowBitmap, 5, 5, SSD1306_WHITE);
  display.print("  S1-");
  display.print(analog_D1);
//if(sensorMode == 0 || sensorMode == 3) 
//display.drawBitmap(51,0, sensorBitmapOff, 5, 8, SSD1306_WHITE);
//else
display.drawBitmap(53,0, sensorBitmapOn, 5, 8, SSD1306_WHITE);
  display.setCursor(67, 0);
  display.print("S2-");
  display.print(analog_D2);
//  display.print(analog_D1);
 //if(sensorMode == 0 || sensorMode == 4)  
 //display.drawBitmap(99, 0, sensorBitmapOff, 5, 8, SSD1306_WHITE);
 //else
 display.drawBitmap(108, 0, sensorBitmapOn, 5, 8, SSD1306_WHITE);
  
//display.setCursor(106, 0);
//if(sensorMode == 0)display.print("x "); // датчики не застосовуються
//else if(sensorMode == 1)display.print("& "); // це якщо 2 датчика дійдуть до заданого значення ( у кожного окреме)
//else if(sensorMode == 2)display.print("|| "); //це якщо 1 датчик дійде до якогось значення - то включаєм
//else if(sensorMode == 3)display.print("|- "); //перевіряємо тільки 1 датчик
//else if(sensorMode == 4)display.print("-| "); // перевіряємо тільки 2 датчик

//static unsigned long timerSensorCheck = millis();
//Serial.println(millis() - timerSensorCheck);
//if(millis() - timerSensorCheck >  60UL * 1000){ //20UL *
//  Serial.print("YEEEEA");
//    boolean addTime = false;
//    if( (analog_D1 > sensor1Max && analog_D2 > sensor2Max) && sensorMode == 1) { processWatering(); addTime = true;}
//    else if( (analog_D1 > sensor1Max || analog_D2 > sensor2Max) && sensorMode == 2) { processWatering(); addTime = true;}
//    else if(analog_D1 > sensor1Max && sensorMode == 2) { processWatering(); addTime = true;}
//    else if(analog_D2 > sensor2Max && sensorMode == 2) { processWatering();addTime = true;}
//    if(addTime && sensorSkipInterval == 1) sensorSkipIntervalDo = true;
//    timerSensorCheck = millis();
//}






//  display.setCursor(77, 0);
//  display.println(analog_D2);

  

 unsigned int days = IntervalWatering / 1440;
  unsigned int hours = (IntervalWatering % 1440) / 60;
  unsigned int minutes = IntervalWatering % 60;
  unsigned long lostTime = timerMode(); // в секундах

// Розрахунок часу, що минув у хвилинах
unsigned long totalMinutes = IntervalWatering - lostTime / 60000UL;

unsigned int daysLost = totalMinutes / 1440;
unsigned int hoursLost = (totalMinutes % 1440) / 60;
unsigned int minutesLost = totalMinutes % 60;

// Відсоток часу, що минув
 float percent = ((float)lostTime / ((unsigned long)IntervalWatering * 60UL * 1000UL)) * 100.0;
//Serial.print(" lostTime: ");
//Serial.println(lostTime);



//if (row == 0) {
//  byte oldSensorMode = sensorMode;
//  sensorMode = handleAcceleratedButton(butt2, sensorMode, 0, 4, true);
//  sensorMode = handleAcceleratedButton(butt1, sensorMode, 0, 4, false);
//  if (oldSensorMode != sensorMode) EEPROM.update(EEPROM_ADDR_sensorMode, sensorMode);
//   if (butt2.isDouble()){
//    if(sensorMode<4)sensorMode++; 
//    else sensorMode = 0;
//   }
//   if (butt1.isDouble()){
//    if(sensorMode>0)sensorMode--; 
//    else sensorMode = 4;
//   }
//}

//
//else if (row == 2) {
//    
//  if (butt2.isStep()) {
//    sensorSkipInterval++;
//    if (sensorSkipInterval > 2) sensorSkipInterval = 0;
//   
//    delay(300);  // антидребезг + затримка для затиску
//    EEPROM.update(EEPROM_ADDR_sensorSkipInterval, sensorSkipInterval);
//  }
//
//  if (butt1.isStep()) {
//    if (sensorSkipInterval == 0) sensorSkipInterval = 2;
//    else sensorSkipInterval--;
//    
//    delay(300);  // аналогічна затримка
//    EEPROM.update(EEPROM_ADDR_sensorSkipInterval, sensorSkipInterval);
//  }
//
//  
//
//     if (butt2.isDouble()){
//    if(sensorSkipInterval<2)sensorSkipInterval++; 
//    else sensorSkipInterval = 0;
//   }
//   if (butt1.isDouble()){
//    if(sensorMode>0)sensorSkipInterval--; 
//    else sensorSkipInterval = 2;
//   }
//
//}

 if (row == 0) {
  //Serial.println(IntervalWatering);
  unsigned int oldInterval = IntervalWatering;
  IntervalWatering = handleAcceleratedButton(butt2, IntervalWatering, 1, 9999, true);
  IntervalWatering = handleAcceleratedButton(butt1, IntervalWatering, 1, 9999, false);
  if (oldInterval != IntervalWatering) EEPROM.put(EEPROM_ADDR_IntervalWatering, IntervalWatering);
  
  if (butt1.isDouble() || butt2.isDouble()) {
    IntervalWatering = 0;
    EEPROM.put(EEPROM_ADDR_IntervalWatering, IntervalWatering);
  }
}

else if (row == 1) {
  int oldDuring = duringWatering;
  duringWatering = handleAcceleratedButton(butt2, duringWatering, 1, 9999, true);
  duringWatering = handleAcceleratedButton(butt1, duringWatering, 1, 9999, false);
  if (oldDuring != duringWatering) EEPROM.put(EEPROM_ADDR_duringWatering, duringWatering);

  if (butt1.isDouble() || butt2.isDouble()) {
    duringWatering = 0;
    EEPROM.put(EEPROM_ADDR_duringWatering, duringWatering);
  }
}

//else if (row == 2) {
//  if (butt1.isDouble() || butt2.isDouble() || butt1.isHolded() || butt2.isHolded()) {
//    lightTroogle = !lightTroogle;
//    EEPROM.update(EEPROM_ADDR_lightTroogle, lightTroogle);
////    if(lightTroogle)lightOnOff(true);
////    else lightOnOff(false);
//  }
//}

else if (row == 2) {
  if(butt1.isDouble())Serial.println("Yea");
  if(butt2.isDouble())Serial.println("Yea");
  if( butt1.isHolded()) Serial.println("Yea");
  if( butt1.isDouble()) Serial.println("Yea");
  
  if (butt1.isDouble() || butt2.isDouble() || butt1.isHolded() || butt2.isHolded()) {
     Serial.println(lightTemporary);
    lightTemporary = !lightTemporary;
    EEPROM.update(EEPROM_ADDR_lightTemporary, lightTemporary);
  }
 
}

//else if (row == 4) {
//  if (butt1.isDouble() || butt2.isDouble() || butt1.isHolded() || butt2.isHolded()) {
//    lightWatering = !lightWatering;
//    EEPROM.update(EEPROM_ADDR_lightWatering, lightWatering);
//  }
//}
//
//else if (row == 5) {
//  byte oldLightMode = lightMode;
//  lightMode = handleAcceleratedButton(butt2, lightMode, 0, maxMode, true);
//  lightMode = handleAcceleratedButton(butt1, lightMode, 0, maxMode, false);
//  if (oldLightMode != lightMode) EEPROM.update(EEPROM_ADDR_lightMode, lightMode);
//
//  if (butt1.isDouble() || butt2.isDouble()) {
//    lightMode = 0;
//    EEPROM.update(EEPROM_ADDR_lightMode, lightMode);
//  }
//}
//
//else if (row == 6) {
//  byte oldLightVal = lightValue;
////  
////  lightValue = handleAcceleratedButton(butt2, lightValue, 0, 100, true);
////  lightValue = handleAcceleratedButton(butt1, lightValue, 0, 100, false);
//  if (oldLightVal != lightValue) EEPROM.update(EEPROM_ADDR_lightValue, lightValue);
//
//  if (butt1.isDouble() || butt2.isDouble()) {
//    lightValue = 0;
//    EEPROM.update(EEPROM_ADDR_lightValue, lightValue);
//  }
//  lightValueConv = (byte)map(lightValue, 0, 100, 0, 255);
//}


else if (row == 3) {
  int oldS1 = sensor1Max;
  sensor1Max = handleAcceleratedButton(butt2, sensor1Max, 0, 9999, true); // замінив sensor1Max на те скільки буде світитися екранчик.
  sensor1Max = handleAcceleratedButton(butt1, sensor1Max, 0, 9999, false);
  if (oldS1 != sensor1Max) EEPROM.put(EEPROM_ADDR_sensor1Max, sensor1Max);

  if (butt1.isDouble() || butt2.isDouble()) {
    sensor1Max = 0;
    EEPROM.put(EEPROM_ADDR_sensor1Max, sensor1Max);
  }
}


//else if (row == 9 && sensorMode != 0) {
//  int oldS1 = sensor1Max;
//  sensor1Max = handleAcceleratedButton(butt2, sensor1Max, 0, 999, true);
//  sensor1Max = handleAcceleratedButton(butt1, sensor1Max, 0, 999, false);
//  if (oldS1 != sensor1Max) EEPROM.put(EEPROM_ADDR_sensor1Max, sensor1Max);
//
//  if (butt1.isDouble() || butt2.isDouble()) {
//    sensor1Max = 0;
//    EEPROM.put(EEPROM_ADDR_sensor1Max, sensor1Max);
//  }
//}
//
//else if (row == 10 && sensorMode != 0) {
//  int oldS2 = sensor2Max;
//  sensor2Max = handleAcceleratedButton(butt2, sensor2Max, 0, 999, true);
//  sensor2Max = handleAcceleratedButton(butt1, sensor2Max, 0, 999, false);
//  if (oldS2 != sensor2Max) EEPROM.put(EEPROM_ADDR_sensor2Max, sensor2Max);
//
//  if (butt1.isDouble() || butt2.isDouble()) {
//    sensor2Max = 0;
//    EEPROM.put(EEPROM_ADDR_sensor2Max, sensor2Max);
//  }
//}



  
  if(row == 0)display.drawBitmap(5, 10, arrowBitmap, 5, 5, SSD1306_WHITE); 
  

  // Встановлення курсору
display.setCursor(12, 8);
display.print("Intv: ");

// Побудова інтервального рядка

if (days > 0) {
    display.print(days); display.print("d ");
  }
  if (hours > 0) {
    display.print(hours); display.print("h ");
  }
  if (minutes > 0 || (days == 0 && hours == 0)) {
    display.print(minutes); display.println("m");
  }
  


//  byte totalWidth = 0;
//
//if (days > 99) totalWidth += 3;
//else if (days > 9) totalWidth += 2;
//else if (days > 0) totalWidth += 1;
//if (days > 0) totalWidth += 2;  // 'd '
//
//if (hours > 9) totalWidth += 2;
//else if (hours > 0) totalWidth += 1;
//if (hours > 0) totalWidth += 2; // 'h '
//
//if (minutes > 9) totalWidth += 2;
//else if (minutes > 0) totalWidth += 1;
//if (minutes > 0) totalWidth += 1; // 'm'
//
//// Якщо всі нулі, все одно виводимо "0m"
//if (days == 0 && hours == 0 && minutes == 0) {
//  totalWidth = 2; // "0m"
//}
//
//// Підкреслення динамічного рядка часу (координата починається з x = 36)
//if (row == 1) {
//  display.drawLine(44, 15, 36 + (totalWidth * 6) - 1, 17, SSD1306_WHITE);
//}

//int baseX = 45; // Наприклад, після "Intv:"
//
//// 🔸 Обчислення ширини в пікселях (OLED шрифт 6 пікселів/символ)
//int timePixelWidth = totalWidth * 6;
//
//// 🔸 Координата X, з якої починається суфікс
//int suffixX = baseX + timePixelWidth + 2;
//
//display.setCursor(suffixX, 8);
//if (sensorSkipInterval == 0 && sensorMode != 0) display.print("s");
//else if (sensorSkipInterval == 0 && sensorMode == 0) display.print("s-");
//else if (sensorSkipInterval == 1 && sensorMode == 0) display.print("s-");
//else if (sensorSkipInterval == 1 && sensorMode != 0) display.print("s+");
//else if (sensorSkipInterval == 2) display.print("i-");
//display.println("");
//// 🔸 Підкреслення, якщо row == 2
//if (row == 2) {
//  byte suffixLen = 0;
//  if (sensorSkipInterval == 0 && sensorMode != 0) suffixLen = 1;
//  else suffixLen = 2;
//
//  byte lineLen = suffixLen * 6;
//  display.drawLine(suffixX, 16, suffixX + lineLen - 1, 16, SSD1306_WHITE);
//}

  


  

  // Відсоток часу, що пройшов
  display.print("  Left: ");
  
   if(IntervalWatering != 0 ){ //|| sensorSkipInterval != 2
   if (daysLost > 0) {
    display.print(daysLost); display.print("d ");
  }
  if (hoursLost > 0) {
    display.print(hoursLost); display.print("h ");
  }
  if (minutesLost > 0 || (daysLost==0  && hoursLost ==0)) {
    display.print(minutesLost); display.print("m ");
  }
  
  display.print(byte(percent)); display.println("%");
  }
  else display.println("none");

  if(row ==1){
  display.drawBitmap(5, 26, arrowBitmap, 5, 5, SSD1306_WHITE);
  display.setCursor(12, 24);
  display.print("During: "); 
  }
  else display.print("  During: "); 
  
  display.print(duringWatering); display.println("s");


  if(row == 2 ||  row == 3 ){
  display.drawBitmap(5, 32, arrowBitmap, 5, 5, SSD1306_WHITE);
  display.setCursor(12, 32);
  display.print("Display:"); 
  }
  else display.print("  Display: "); 

 if(lightTemporary ) display.drawBitmap(61, 32, hourglassBitmap, 8, 7, SSD1306_WHITE);
 else display.drawBitmap(60, 35, infinityBitmap, 11, 4, SSD1306_WHITE);
 
if(row ==2 )display.drawLine(60, 35 + 4 + 1, 60 + 11 - 1, 35 + 4 + 1, SSD1306_WHITE);

 
 int hoursDisplay = sensor1Max / 3600;
int minutesDisplay = (sensor1Max % 3600) / 60;
int secondsDisplay = sensor1Max % 60;

display.setCursor(75, 31);

byte totalWidth = 0;  // у символах

if (hoursDisplay > 0) {
  if (hoursDisplay > 9) totalWidth += 2; else totalWidth += 1;
  totalWidth += 2; // "h "
  display.print(hoursDisplay); display.print("h ");
}
if (minutesDisplay > 0) {
  if (minutesDisplay > 9) totalWidth += 2; else totalWidth += 1;
  totalWidth += 2; // "m "
  display.print(minutesDisplay); display.print("m ");
}
if (secondsDisplay > 0 || (hoursDisplay == 0 && minutesDisplay == 0)) {
  if (secondsDisplay > 9) totalWidth += 2; else totalWidth += 1;
  totalWidth += 2; // "s "
  display.print(secondsDisplay); display.print("s ");
}

// Підкреслення
if (row == 3) {
  int underlineX = 75;
  int underlineY = 31 + 7 + 1; // Після тексту
  display.drawLine(underlineX, underlineY, underlineX + (totalWidth * 6) - 6, underlineY, SSD1306_WHITE);
}




  
//  if(row >=2 && row <= 6){
//  display.drawBitmap(5, 32, arrowBitmap, 5, 5, SSD1306_WHITE);
//  display.setCursor(12, 32);
//  display.print("Light:"); 
//  }
//  else display.print("  Light:"); 
//
//  String lightModeStr = String(lightMode);
//  String lightTroogleStr = lightTroogle ? "on" : "off";
//  String lightTemporaryStr = lightTemporary ? "tmp." : "inf.";
//  String lightValueStr = String(lightValue);
//// Додай підкреслення під текстом
//int16_t x1, y1;
//uint16_t w, h;
//  if(row == 2){
//    display.getTextBounds(lightModeStr, display.getCursorX() - lightModeStr.length() * 6, display.getCursorY(), &x1, &y1, &w, &h);
//    display.drawLine(x1, y1 + h, x1 + w, y1 + h, SSD1306_WHITE);
//  }
//  else if( row == 3){
//    display.getTextBounds(lightTroogleStr, display.getCursorX() - lightTroogleStr.length() * 6, display.getCursorY(), &x1, &y1, &w, &h);
//    display.drawLine(x1, y1 + h, x1 + w, y1 + h, SSD1306_WHITE);
//  }
//  else if (row == 4){
//    display.getTextBounds(lightTemporaryStr, display.getCursorX() - lightTemporaryStr.length() * 6, display.getCursorY(), &x1, &y1, &w, &h);
//    display.drawLine(x1, y1 + h, x1 + w, y1 + h, SSD1306_WHITE);
//  }
//  else if (row == 5){
//    display.getTextBounds(lightValueStr, display.getCursorX() - lightValueStr.length() * 6, display.getCursorY(), &x1, &y1, &w, &h);
//    display.drawLine(x1, y1 + h, x1 + w, y1 + h, SSD1306_WHITE);
//  }

//if(lightTroogle) display.drawBitmap(50, 31, lampOnBitmap, 8, 8, SSD1306_WHITE);
//else display.drawBitmap(50, 31, lampOffBitmap, 8, 8, SSD1306_WHITE);
//if(row ==2 )display.drawLine(50, 32 + 8 + 1, 50 + 8 - 1, 32 + 8 + 1, SSD1306_WHITE);
////display.drawBitmap(dropX, dropY, dropBitmap, 7, 9, SSD1306_WHITE);
//
//
//
// if(lightTemporary ) display.drawBitmap(61, 32, hourglassBitmap, 8, 7, SSD1306_WHITE);
// else display.drawBitmap(60, 35, infinityBitmap, 11, 4, SSD1306_WHITE);
// 
//if(row ==3 )display.drawLine(60, 35 + 4 + 1, 60 + 11 - 1, 35 + 4 + 1, SSD1306_WHITE);
//
//if( lightWatering) display.drawBitmap(75, 31, dropBitmapOn, 7, 9, SSD1306_WHITE);
//else  display.drawBitmap(75, 31, dropBitmapOff, 7, 9, SSD1306_WHITE);
//
//if (row == 4) display.drawLine(75, 40, 75 + 7 - 1, 40, SSD1306_WHITE);
//
//// 🔹 Перший напис: "m" над числом (lightMode)
//display.setTextSize(1);
//display.setTextColor(SSD1306_WHITE);
//display.setCursor(88, 31);    // позиція числа під 'm'
//display.print(lightMode);
//
//// Підкреслення першого числа, якщо row == 9
//if (row == 5) {
//  display.drawLine(88, 39, 88 + ((lightMode >= 10) ? 12 : 6) - 1, 39, SSD1306_WHITE);
//}
//
//// 🔹 Другий напис: відсотки (lightValue)
//display.setCursor(100, 31);   // позиція lightValue
//display.print(lightValue);
//display.println("%");
//
//// Підкреслення другого числа, якщо row == 10
//if (row == 6) {
//  display.drawLine(
//    100,
//    39,
//    100 + ((lightValue < 10) ? 6 + 6 : (lightValue < 100 ? 12 + 6 : 18 + 6)) - 1,
//    39,
//    SSD1306_WHITE
//  );
//}

//if( sensorMode != 0){
// if(row == 9 || row == 10)display.drawBitmap(5, 42, arrowBitmap, 5, 5, SSD1306_WHITE);
//// Вивід значень
//display.setCursor(12, 40);
//display.print("Lvl: S1-");
//display.print(sensor1Max);
//
//display.setCursor(80, 40);  
//display.print(" S2-");
//display.print(sensor2Max);
//
//// Підкреслення sensor1Max
//if (row == 9) {
//  // Початкова позиція для числа після "S1-"
//  int baseX = 12 + 6 * strlen("Lvl: S1-");
//  int width = (sensor1Max > 99) ? 18 : 12;  // 3 цифри або 2
//  display.drawLine(baseX, 48, baseX + width - 1, 48, SSD1306_WHITE);
//}
//
//// Підкреслення sensor2Max
//if (row == 10) {
//  // Початкова позиція для числа після " S2-"
//  int baseX = 80 + 6 * strlen(" S2-");
//  int width = (sensor2Max > 99) ? 18 : 12;  // 3 цифри або 2
//  display.drawLine(baseX, 48, baseX + width - 1, 48, SSD1306_WHITE);
//}
//}
   
//display.print("V:");
//float avgDelta = getAverageChange(arrValueSensor1);
//display.print(avgDelta);





  // Рамка вертикального прогрес-бара
display.drawRect(VBAR_X, VBAR_Y, VBAR_W, VBAR_H, SSD1306_WHITE);

// Висота заливки
int fillHeight = map(int(percent), 0, 100, 0, VBAR_H - 2);
int fillY = VBAR_Y + VBAR_H - 1 - fillHeight;

// Смугаста заливка
for (int y = VBAR_Y + VBAR_H - 2; y > fillY; y -= 3) { // крок 3 = 2 пікселі смуга + 1 проміжок
  display.fillRect(VBAR_X + 1, y - 1, VBAR_W - 2, 2, SSD1306_WHITE); // смуга 2 пікселі заввишки
}

  display.display();   
}








void processWatering(){

     display.clearDisplay();
      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);

  if(IntervalWatering == 0) return;
//
//   if(lightWatering && lightTemporary && !lightTroogle){
//         
//        pixels.setBrightness(lightValueConv);
//      pixels.show();
//      delay(100);
//      }
    
      if(!lightDisplay) display.ssd1306_command(SSD1306_DISPLAYON);  // Увімкнути дисплей
      int timerDelay = (duringWatering*1000)/100;


     
      
  for(byte i=0; i<=100; i++){
       display.clearDisplay();
    
      // Центр по ширині
//int dropX = (SCREEN_WIDTH - 7) / 2;
//int dropY = 54 + i%16;  // або як потрібно

//display.drawBitmap(dropX, dropY, dropBitmap, 7, 9, SSD1306_WHITE);

       // Рамка прогрес-бара
        display.drawRect(barX, barY, 100, 10, SSD1306_WHITE);
        
               // Смугастий прогрес-бар
        int fillWidth = map(i, 0, 100, 0, 100 - 2);
        int barStartX = barX + 1;
        int barEndX = barX + 1 + fillWidth;
        for (int x = barStartX; x < barEndX; x += 3) {
            display.fillRect(x, barY + 1, 2, 10 - 2, SSD1306_WHITE);
        }


        // Текст відсотків по центру
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        
        String percentStr = String(i) + "%";
        int16_t x1, y1;
        uint16_t w, h;
        display.getTextBounds(percentStr, 0, 0, &x1, &y1, &w, &h);
        display.setCursor((SCREEN_WIDTH - w) / 2, barY - h - 2);
        display.print(percentStr);
        
        // Текст секунд нижче за прогрес-бар
        String secStr = String((i*timerDelay)/1000) + "s";
        display.getTextBounds(secStr, 0, 0, &x1, &y1, &w, &h);
        display.setCursor((SCREEN_WIDTH - w) / 2, barY + 10 + 2);
        display.print(secStr);
        
        display.display();
          delay(timerDelay);
    }
    if(!lightDisplay) display.ssd1306_command(SSD1306_DISPLAYOFF); // Вимкнути дисплей
    //if(lightWatering && lightTemporary && !lightTroogle)lightOnOff(false);
//
//    
//      if(lightWatering && lightTemporary && !lightTroogle){
//        pixels.setBrightness(0);
//      pixels.show();
//     
//      }
}
