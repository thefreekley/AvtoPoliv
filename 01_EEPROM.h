#define EEPROM_ADDR_IntervalWatering    0   // 4 байти
#define EEPROM_ADDR_sensorMode          4   // 1 байт
#define EEPROM_ADDR_sensorSkipInterval  5   // 1 байт
#define EEPROM_ADDR_duringWatering      6   // 2 байти
#define EEPROM_ADDR_lightMode           8   // 1 байт
#define EEPROM_ADDR_lightValue          9   // 1 байт
#define EEPROM_ADDR_lightTroogle        10  // 1 байт
#define EEPROM_ADDR_displayTemporary      11  // 1 байт
#define EEPROM_ADDR_lightWatering       12  // 1 байт
#define EEPROM_ADDR_displayTimeWorking          13  // 2 байти
#define EEPROM_ADDR_timeSensorLog          15  // 2 байти

#define EEPROM_ADDR_MAGIC_BYTE          255 // Перевірочний байт
#define MAGIC_BYTE                      0x42


void saveSettingsToEEPROM() {
  EEPROM.put(EEPROM_ADDR_IntervalWatering, IntervalWatering);
  EEPROM.update(EEPROM_ADDR_sensorMode, sensorMode);
  EEPROM.update(EEPROM_ADDR_sensorSkipInterval, sensorSkipInterval);
  EEPROM.put(EEPROM_ADDR_duringWatering, duringWatering);
  EEPROM.update(EEPROM_ADDR_lightMode, lightMode);
  EEPROM.update(EEPROM_ADDR_lightValue, lightValue);
  EEPROM.update(EEPROM_ADDR_lightTroogle, lightTroogle);
  EEPROM.update(EEPROM_ADDR_displayTemporary, displayTemporary);
  EEPROM.update(EEPROM_ADDR_lightWatering, lightWatering);
  EEPROM.put(EEPROM_ADDR_displayTimeWorking, displayTimeWorking);
  EEPROM.put(EEPROM_ADDR_timeSensorLog, timeSensorLog);
}


void loadSettingsFromEEPROM() {
  if (EEPROM.read(EEPROM_ADDR_MAGIC_BYTE) == MAGIC_BYTE) {
    EEPROM.get(EEPROM_ADDR_IntervalWatering, IntervalWatering);
    sensorMode = EEPROM.read(EEPROM_ADDR_sensorMode);
    sensorSkipInterval = EEPROM.read(EEPROM_ADDR_sensorSkipInterval);
    EEPROM.get(EEPROM_ADDR_duringWatering, duringWatering);
    lightMode = EEPROM.read(EEPROM_ADDR_lightMode);
    lightValue = EEPROM.read(EEPROM_ADDR_lightValue);
    lightTroogle = EEPROM.read(EEPROM_ADDR_lightTroogle);
    displayTemporary = EEPROM.read(EEPROM_ADDR_displayTemporary);
    lightWatering = EEPROM.read(EEPROM_ADDR_lightWatering);
    EEPROM.get(EEPROM_ADDR_displayTimeWorking, displayTimeWorking);
    EEPROM.get(EEPROM_ADDR_timeSensorLog, timeSensorLog);
  } else {
    // Значення за замовчуванням
    IntervalWatering = 200;
    sensorMode = 0;
    sensorSkipInterval = false;
    duringWatering = 8;
    lightMode = 0;
    lightValue = 0;
    lightTroogle = false;
    displayTemporary = false;
    lightWatering = true;
    displayTimeWorking = 400;
    timeSensorLog = 400;

    saveSettingsToEEPROM();  // збереження за замовчуванням
    EEPROM.update(EEPROM_ADDR_MAGIC_BYTE, MAGIC_BYTE);
  }
}
