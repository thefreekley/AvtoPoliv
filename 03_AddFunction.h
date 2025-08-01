    

int handleAcceleratedButton(GButton& btn, int value, int minVal, int maxVal, bool increase = true,bool plusDelay = false) {
  static unsigned long holdStartTime = 0;
  static unsigned long lastStepTime = 0;
  static int step = 1;
  static boolean pinCheck1 = 1;
  static boolean pinCheck2 = 1;
  static boolean pinCheck3 = 1;


  btn.tick();  // обов’язково для роботи GyverButton

  if (btn.isPress()) {
    holdStartTime = millis();
    lastStepTime = millis();
    step = 1;
  }

  if (btn.isHold()) {
    unsigned long now = millis();

    // Збільшуємо step кожну секунду
    if (now - holdStartTime > 1000 * step) {
      step++;
      holdStartTime = now;
    }

    // Кожні 150 мс — оновлюємо значення
    if (now - lastStepTime > (plusDelay ? 1000 : 150)) {
      lastStepTime = now;
      if (increase) {
        value += step;
        if (value > maxVal) value = maxVal;
      } else {
        value -= step;
        if (value < minVal) value = minVal;
      }
    }
  }

if( (digitalRead(BTN1_PIN) == 1 && pinCheck1 == 0) || (digitalRead(BTN2_PIN) == 1 && pinCheck2 == 0) || (digitalRead(BTN3_PIN) == 1 && pinCheck3 == 0)){
  
   holdStartTime = 0;
    lastStepTime = 0;
    step = 1;
}


  
  pinCheck1 = digitalRead(BTN1_PIN);
  pinCheck2 = digitalRead(BTN2_PIN);
  pinCheck3 = digitalRead(BTN3_PIN);

  return value;
}




unsigned long timerMode(){
   static unsigned long timerUpdateWateringTimer = millis();
   if(millis() - timerUpdateWateringTimer > IntervalWatering*60*1000){ 

    processWatering();
     timerUpdateWateringTimer = millis();

}
return millis()-timerUpdateWateringTimer;
}


void displayWorking(){
  
  if(!lightDisplay ) display.ssd1306_command(SSD1306_DISPLAYOFF);
  else display.ssd1306_command(SSD1306_DISPLAYON);  // Увімкнути дисплей
  
 
  
  static unsigned long timeDisplayOn = 0;
 

    if(displayTemporary){
    if (butt1.isPress() || butt1.isRelease() || butt1.isClick() || butt1.isDouble() || butt1.isHolded() || butt1.isHold() ||
    butt2.isPress() || butt2.isRelease() || butt2.isClick() || butt2.isDouble() || butt2.isHolded() || butt2.isHold()) {
     timeDisplayOn = millis();  // Запам’ятовуємо час увімкнення
     lightDisplay = true;
     display.ssd1306_command(SSD1306_DISPLAYON);  // Увімкнути дисплей
    }
    }
      
 if (butt3.isSingle()) {
    lightDisplay = !lightDisplay;
    if (lightDisplay) {
      timeDisplayOn = millis();  // Запам’ятовуємо час увімкнення
      display.ssd1306_command(SSD1306_DISPLAYON);  // Увімкнути дисплей
    } else {
      display.ssd1306_command(SSD1306_DISPLAYOFF); // Вимкнути дисплей
    }
  }
  

  if(displayTemporary){
  if (lightDisplay && (millis() - timeDisplayOn >= displayTimeWorking*1000 )) { //180000
    lightDisplay = false;
  }
  }
  
  
}



void buttonRowCheck(){

  if (row == -1) {
   // Serial.println(sensorMode);
 // byte oldSensorMode = sensorMode;
//  sensorMode = handleAcceleratedButton(butt2, sensorMode, 0, 3, true,true);
//  sensorMode = handleAcceleratedButton(butt1, sensorMode, 0, 3, false,true);

  if(butt1.isStep() || butt2.isStep()){
    if(sensorMode > 2)  sensorMode = 0;
    else  sensorMode +=1;
    EEPROM.update(EEPROM_ADDR_sensorMode, sensorMode);
  }
//
  
  //if(sensorMode > 3)
  
 // if (oldSensorMode != sensorMode) EEPROM.update(EEPROM_ADDR_sensorMode, sensorMode);
   if (butt2.isDouble()){
    if(sensorMode<3)sensorMode++; 
    else sensorMode = 0;
   }
   if (butt1.isDouble()){
    if(sensorMode>0)sensorMode--; 
    else sensorMode = 3;
   }
}
  
 else if (row == 0) {
  unsigned int oldInterval = IntervalWatering;
  IntervalWatering = handleAcceleratedButton(butt2, IntervalWatering, 0, 9999, true);
  IntervalWatering = handleAcceleratedButton(butt1, IntervalWatering, 0, 9999, false);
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



else if (row == 2) {
  int oldDisplayTemporary = 0;
  oldDisplayTemporary = handleAcceleratedButton(butt2, oldDisplayTemporary, 0, 1, true,true);
  oldDisplayTemporary = handleAcceleratedButton(butt1, oldDisplayTemporary, 0, 1, true,true);
  if (oldDisplayTemporary != 0){
    displayTemporary = !displayTemporary;
    EEPROM.put(EEPROM_ADDR_displayTemporary, displayTemporary);
   // delay(3000);
  }
  
  if (butt1.isDouble() || butt2.isDouble() ) {
     
    displayTemporary = !displayTemporary;
    EEPROM.update(EEPROM_ADDR_displayTemporary, displayTemporary);
  }
 
}




else if (row == 3 && displayTemporary) {
  int oldS1 = displayTimeWorking;
  displayTimeWorking = handleAcceleratedButton(butt2, displayTimeWorking, 0, 9999, true); // замінив displayTimeWorking на те скільки буде світитися екранчик.
  displayTimeWorking = handleAcceleratedButton(butt1, displayTimeWorking, 0, 9999, false);
  if (oldS1 != displayTimeWorking) EEPROM.put(EEPROM_ADDR_displayTimeWorking, displayTimeWorking);

  if (butt1.isDouble() || butt2.isDouble()) {
    displayTimeWorking = 0;
    EEPROM.put(EEPROM_ADDR_displayTimeWorking, displayTimeWorking);
  }
}

else if ((row == 3 && !displayTemporary) || (row == 4 && displayTemporary)  ) {
  int graphOnOld = 0;  
  graphOnOld = handleAcceleratedButton(butt2, graphOnOld, 0, 1, true);
  graphOnOld = handleAcceleratedButton(butt1, graphOnOld, 0, 1, true);

  if (graphOnOld != 0){
    graphDisplayOn = true;
    delay(3000);
  }
  
  if (butt1.isDouble() || butt2.isDouble() ) {
     graphDisplayOn = true;
  }
 
}

else if (  (row == 4 && !displayTemporary) || (row == 5 && displayTemporary)    ) {
  int oldTimeSensorLog = timeSensorLog;
  timeSensorLog = handleAcceleratedButton(butt2, timeSensorLog, 0, 9999, true); // замінив displayTimeWorking на те скільки буде світитися екранчик.
  timeSensorLog = handleAcceleratedButton(butt1, timeSensorLog, 0, 9999, false);
  if (oldTimeSensorLog != timeSensorLog) EEPROM.put(EEPROM_ADDR_timeSensorLog, timeSensorLog);

  if (butt1.isDouble() || butt2.isDouble()) {
    timeSensorLog = 0;
    EEPROM.put(EEPROM_ADDR_timeSensorLog, timeSensorLog);
  }
}
}
