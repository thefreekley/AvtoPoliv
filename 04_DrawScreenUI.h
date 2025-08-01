


const int barX = (SCREEN_WIDTH - 100) / 2;
const int barY = (SCREEN_HEIGHT - 10) / 2;




void drawScreenUI(){
      
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  if(row == -1)display.drawBitmap(5, 1, arrowBitmap, 5, 5, SSD1306_WHITE);
   
  display.setCursor(0, 0);
  display.print("  S1-");
  display.print(analog_D1);
  // 0 - off, 1 - on on // 2 on off // 3 off onn
  if(sensorMode == 0 || sensorMode == 2) display.drawBitmap(53,0, sensorBitmapOff, 5, 8, SSD1306_WHITE);
  else display.drawBitmap(53,0, sensorBitmapOn, 5, 8, SSD1306_WHITE);


  display.setCursor(67, 0);
  display.print("S2-");
  display.print(analog_D2);

 if(sensorMode == 0 || sensorMode == 3)  display.drawBitmap(108, 0, sensorBitmapOff, 5, 8, SSD1306_WHITE);
 else display.drawBitmap(108, 0, sensorBitmapOn, 5, 8, SSD1306_WHITE);
  


 unsigned int days = IntervalWatering / 1440;
  unsigned int hours = (IntervalWatering % 1440) / 60;
  unsigned int minutes = IntervalWatering % 60;
  unsigned long lostTime = timerMode(); // в секундах

unsigned long totalMinutes = IntervalWatering - lostTime / 60000UL;

unsigned int daysLost = totalMinutes / 1440;
unsigned int hoursLost = (totalMinutes % 1440) / 60;
unsigned int minutesLost = totalMinutes % 60;
 float percent = ((float)lostTime / ((unsigned long)IntervalWatering * 60UL * 1000UL)) * 100.0;





  
if(row == 0)display.drawBitmap(5, 10, arrowBitmap, 5, 5, SSD1306_WHITE); 
  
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
    display.print(minutes); display.print("m");
  }
  display.println("");
  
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
  
  display.print(byte(percent)); display.print("%");
  }
  else display.print("none");

  display.println("");

  if(row ==1){
  display.drawBitmap(5, 26, arrowBitmap, 5, 5, SSD1306_WHITE);
  display.setCursor(12, 24);
  display.print("During: "); 
  }
  else display.print("  During: "); 
  
  display.print(duringWatering); display.print("s");
  display.println("");
  

  if( (row == 2 && !displayTemporary) || ((row == 2 || row == 3) && displayTemporary)){
  display.drawBitmap(5, 32, arrowBitmap, 5, 5, SSD1306_WHITE);
  display.setCursor(12, 32);
  display.print("Display:"); 
  }
  else display.print("  Display: "); 

 if(displayTemporary ) display.drawBitmap(61, 32, hourglassBitmap, 8, 7, SSD1306_WHITE);
 else display.drawBitmap(60, 35, infinityBitmap, 11, 4, SSD1306_WHITE);
 
if(row ==2 )display.drawLine(60, 35 + 4 + 1, 60 + 11 - 1, 35 + 4 + 1, SSD1306_WHITE);

 
 
display.setCursor(75, 31);

if(displayTemporary){
int hoursDisplay = displayTimeWorking / 3600;
int minutesDisplay = (displayTimeWorking % 3600) / 60;
int secondsDisplay = displayTimeWorking % 60;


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
}
  

if(!displayTemporary) {if( row == 3 || row == 4) display.drawBitmap(5, 42, arrowBitmap, 5, 5, SSD1306_WHITE); }
else  {if( row == 4 || row == 5) display.drawBitmap(5, 42, arrowBitmap, 5, 5, SSD1306_WHITE); }
 

  
display.setCursor(12, 40);
display.print("Graph: ");
// Рисуємо бітмапу
display.drawBitmap(48, 41, customBitmap, 8, 7, SSD1306_WHITE);

// Якщо потрібно підкреслити бітмапу
if ((displayTemporary && row==4) || (!displayTemporary && row==3)) {
  display.drawLine(48, 41 + 7 + 1, 48 + 8 - 1, 41 + 7 + 1, SSD1306_WHITE);  // під бітмапою
}

// Малюємо текст часу
display.setCursor(62, 40);

unsigned int daysGraph = timeSensorLog / 1440;
unsigned int hoursGraph = (timeSensorLog % 1440) / 60;
unsigned int minutesGraph = timeSensorLog % 60;

byte totalWidth1 = 0;  // у пікселях

if (daysGraph > 0) {
  if (daysGraph > 9) totalWidth1 += 12; else totalWidth1 += 6;  // приблизна ширина цифр
  totalWidth1 += 12; // "d "
  display.print(daysGraph); display.print("d ");
}
if (hoursGraph > 0) {
  if (hoursGraph > 9) totalWidth1 += 12; else totalWidth1 += 6;
  totalWidth1 += 12; // "h "
  display.print(hoursGraph); display.print("h ");
}
if (minutesGraph > 0 || (daysGraph == 0 && minutesGraph == 0)) {
  if (minutesGraph > 9) totalWidth1 += 12; else totalWidth1 += 6;
  totalWidth1 += 12; // "s "
  display.print(minutesGraph); display.print("m ");
}

// Якщо потрібно підкреслити текст
if ( (displayTemporary && row==5) || (!displayTemporary && row==4)  ) {
  int underlineY = 40 + 8 + 1;  // Y під текстом (8 — висота тексту)
  int underlineX1 = 62;
  int underlineX2 = 62 + totalWidth1 - 2;  // трохи вужче
  display.drawLine(underlineX1, underlineY, underlineX2, underlineY, SSD1306_WHITE);
}

//display.println("");
//display.print("Speed");
//
//if  (arrValueSensor[COUNT_ARR_ELEMENT-1] == -1 || arrValueSensor[COUNT_ARR_ELEMENT-2] == -1 || sensorMode ==0) display.print("none");
//else{
//  display.print((arrValueSensor[COUNT_ARR_ELEMENT-1] - arrValueSensor[COUNT_ARR_ELEMENT-2])/timeSensorLog );
//  display.print("p.s./inv." );
//}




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
if(IntervalWatering == 0) return;
     display.clearDisplay();
      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);

  

  if(!lightDisplay) display.ssd1306_command(SSD1306_DISPLAYON);  // Увімкнути дисплей
  int timerDelay = (duringWatering*1000)/100;
 digitalWrite(MOTOR_PIN,HIGH);

     
      
  for(byte i=0; i<=100; i++){
       display.clearDisplay();
    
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
    digitalWrite(MOTOR_PIN,LOW);
}



void handleWateringScreen(GButton& button) {
  button.tick();

  // Старт утримання
  if (button.isHolded()) {
    if (!isWatering) {
      isWatering = true;
      wateringStartTime = millis();
    }
  }

  // Відпущення — завершити
  if (isWatering && button.isRelease()) {
    isWatering = false;
    display.clearDisplay();
    display.display();
    return;
  }

  if (isWatering) {
    unsigned long seconds = (millis() - wateringStartTime) / 1000;

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    // Центрований текст
    display.setCursor((128 - 10 * 6) / 2, 30);  // приблизно центр, якщо 10 символів по 6 пікселів
    display.print(F("Watering..."));

    // Секунди нижче
    if(seconds<10) display.setCursor((128 -16) / 2, 45); 
    else if  (seconds>9 && seconds<100)  display.setCursor((128 -24) / 2, 45); 
    else if (seconds>100)  display.setCursor((128 -32) / 2, 45);
      
    display.print(seconds);
    display.print(F("s"));

    display.display();
  }
}
