    

int handleAcceleratedButton(GButton& btn, int value, int minVal, int maxVal, bool increase = true) {
  static unsigned long holdStartTime = 0;
  static unsigned long lastStepTime = 0;
  static int step = 1;
  

  if (btn.isPress()) {
    holdStartTime = millis();
    lastStepTime = millis();
    step = 1;
  }

  if (btn.isHold()) {
    unsigned long now = millis();

    // Кожну 1 секунду – збільшуємо step
    if (now - holdStartTime > 1000 * step) {
      step++;
      holdStartTime = now;
    }

    // Додаємо (або віднімаємо) значення кожні 150 мс
    if (now - lastStepTime > 150) {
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

  return value;
}



unsigned long timerMode(){
   static unsigned long timerUpdateWateringTimer = millis();
//   if( sensorSkipIntervalDo){
//     timerUpdateWateringTimer = millis();
//     sensorSkipIntervalDo = false;
//   }
   if(millis() - timerUpdateWateringTimer > IntervalWatering*60*1000){ 

    processWatering();
     timerUpdateWateringTimer = millis();

}
return millis()-timerUpdateWateringTimer;
}
