#include <Servo.h>
#include "liquidCrystalRus.h"
#include "Settings.h"

Servo MyServo;


// Объявление функций
void bsp_deviceControl(Teplitsa_devices_Enum dev, bool state);
void tepl_heater(void);
void tepl_vent(void);
void tepl_lamp(void);
void tepl_pump(void);


// Инициализация структуры работы с платой
BSP_TypeDef     bsp;

// Инициализация LCD экрана
LiquidCrystalRus lcd(LCD_RS_PIN,LCD_E_PIN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);



void setup() {

  // Инициализация выводов реле
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  pinMode(RELAY3_PIN, OUTPUT);
  pinMode(RELAY4_PIN, OUTPUT);

  // Инициализация входов
  pinMode(PIN_DISP, INPUT_PULLUP);
  pinMode(PIN_LOCK, INPUT);
  pinMode(PIN_HUM_TIMER, INPUT);


  MyServo.attach(SERVO_OUT);

  lcd.begin(16,2);
  lcd.setCursor(0,0);
  lcd.print(" УМНАЯ ТЕПЛИЦА");
  lcd.setCursor(4,1);
  lcd.print("ZARNITZA");


  MyServo.write(VENT_SERVO_MIN_ANGLE);

  delay(1000);
  lcd.clear();

}

void loop() {

  bsp_task();
  bsp_lcd_update();

  tepl_heater();
  tepl_vent();
  tepl_lamp();
  tepl_pump();
}






void bsp_deviceControl(Teplitsa_devices_Enum dev, bool state){
  switch(dev){
    case tpl_dev_heater: if (state) digitalWrite(RELAY3_PIN, 1); else digitalWrite(RELAY3_PIN, 0); break;
    case tpl_dev_pump: if (state) digitalWrite(RELAY4_PIN, 1); else digitalWrite(RELAY4_PIN, 0); break;
    case tpl_dev_vent: if (state) digitalWrite(RELAY1_PIN, 1); else digitalWrite(RELAY1_PIN, 0); break;
    case tpl_dev_lamp: if (state) digitalWrite(RELAY2_PIN, 1); else digitalWrite(RELAY2_PIN, 0); break;
   // case 3: if (state) digitalWrite(RELAY4_PIN, 1); else digitalWrite(RELAY4_PIN, 0); break;
    default: break;
  }
}

void bsp_task(void){

  bsp.tick++;                                                                       
  bsp.sensor_temp_value             = analogRead(SENSOR_TEMP);
  bsp.sensor_bright_value           = analogRead(SENSOR_BRIGHT);
  bsp.sensor_RH_value               = analogRead(SENSOR_RH);


  bsp.tempPot_procent               = (1023 - analogRead(TEMP_POT)) / 10.23;
  bsp.LightPot_procent              = (1023 - analogRead(LIGHT_POT)) / 10.23;
  bsp.RHPot_procent                 = (1023 - analogRead(RHe_POT)) / 10.23;

  bsp.mon.rowState                  = digitalRead(PIN_DISP);
  bsp.mon.switch_hum_timer          = digitalRead(PIN_HUM_TIMER);
  if (digitalRead(PIN_LOCK))
    bsp.mon.lock                      = 0;
  else
    bsp.mon.lock                      = 1;
  
  if (bsp.sensor_temp_value < TEMP_SENS_D_COEF)
    bsp.TPL.sensor_temp = 0;
  else{
    float volt = bsp.sensor_temp_value * (5/1024.0);
    bsp.TPL.sensor_temp = (float)((TEMP_POLINOM_A3*volt + TEMP_POLINOM_A2)*volt + TEMP_POLINOM_A1)*volt + TEMP_POLINOM_A0;
  }


  if (bsp.sensor_RH_value < HUMIDITY_SENSOR_100_PROCENT / (5/1024.0))
    bsp.TPL.sensor_hum = 100;
  else{
    if (bsp.sensor_RH_value > HUMIDITY_SENSOR_0_PROCENT / (5/1024.0))
      bsp.TPL.sensor_hum = 0;
    else{
      float low_level  = HUMIDITY_SENSOR_100_PROCENT / (5/1024.0);
      float high_level = HUMIDITY_SENSOR_0_PROCENT / (5/1024.0);
      
      float bright = 100 - ((bsp.sensor_RH_value - low_level) / (high_level - low_level) * 100);
      bsp.TPL.sensor_hum = bright;
    }
  }

  float high_level = BRIGHT_SENSOR_1000_LUX / ( 5 / 1024.0);
  float br = bsp.sensor_bright_value / high_level * 1000;
  bsp.TPL.sensor_bright             = br;
  if (bsp.TPL.sensor_bright > 9999)
  bsp.TPL.sensor_bright = 9999;

  
  



  if (bsp.mon.rowState != bsp.mon.prev_rowState){
    bsp.mon.prev_rowState = bsp.mon.rowState;
    bsp.mon.delay = 0;
  }

  if (!bsp.mon.lock){
    if (bsp.mon.switch_hum_timer != bsp.mon.prev_sw_humTimer){
      bsp.mon.prev_sw_humTimer = bsp.mon.switch_hum_timer;
      bsp.mon.delay = 0;
    }

    bsp.TPL.set_temp      = TEMPERATURE_SET_MIN + (bsp.tempPot_procent  * ((TEMPERATURE_SET_MAX - TEMPERATURE_SET_MIN)  / 100.0));
    if (bsp.TPL.set_temp > 99) bsp.TPL.set_temp = 99;

    bsp.TPL.set_bright    = BRIGHT_SET_MIN      + (bsp.LightPot_procent * ((BRIGHT_SET_MAX      - BRIGHT_SET_MIN)       / 100.0));
    if (bsp.TPL.set_bright > 9999) bsp.TPL.set_bright = 9999;


    if (bsp.mon.switch_hum_timer){
      bsp.TPL.set_hum    = HUMIDITY_SET_MIN      + (bsp.RHPot_procent * ((HUMIDITY_SET_MAX     - HUMIDITY_SET_MIN)       / 100.0));
      if (bsp.TPL.set_hum > 99) bsp.TPL.set_hum = 99;
    }
    else{
      float time = bsp.RHPot_procent / 9.09;
      uint8_t t_int = time;
      bsp.TPL.set_hour = (t_int * 2)+2;
    }

  }

}

void bsp_lcd_update(void){
  if (bsp.tick - bsp.mon.captTimer < bsp.mon.delay) return;
  bsp.mon.captTimer = bsp.tick;
  bsp.mon.delay = 500;

  if (bsp.mon.rowState == 0)  
    bsp.mon.state = 0;
  else{
    if (bsp.mon.switch_hum_timer)
      bsp.mon.state = 1;
    else
      bsp.mon.state = 2;
  }

  lcd.setCursor(0,0);

  switch(bsp.mon.state){
    case 0:{

      lcd.print("T=");
      lcd.print(bsp.TPL.sensor_temp);
      lcd.write(223);
      lcd.print("C   ");
      if (bsp.TPL.sensor_temp < 10)
      lcd.print(" ");

      lcd.setCursor(9,0);
      lcd.print("У=");
      lcd.print(bsp.TPL.set_temp);
      lcd.write(223);
      lcd.print("C ");
      if (bsp.TPL.set_temp < 10)
      lcd.print(" ");

      lcd.setCursor(0,1);
      lcd.print("O=");
      lcd.print(bsp.TPL.sensor_bright);
      lcd.print("Лк ");
      if (bsp.TPL.sensor_bright < 10)
        lcd.print("  ");
      else
      if (bsp.TPL.sensor_bright < 100)
        lcd.print("  ");

      lcd.setCursor(9,1);
      lcd.print("У=");
      lcd.print(bsp.TPL.set_bright);
      lcd.print("Лк");
      if (bsp.TPL.sensor_bright < 10)
      lcd.print(" ");  
      break;
    }
    case 1:{

      lcd.print("O=");
      lcd.print(bsp.TPL.sensor_bright);
      lcd.print("Лк  ");
      if (bsp.TPL.sensor_bright < 10)
        lcd.print("  ");
      else
      if (bsp.TPL.sensor_bright < 100)
        lcd.print("  ");

      lcd.setCursor(9,0);
      lcd.print("У=");
      lcd.print(bsp.TPL.set_bright);
      lcd.print("Лк");
      if (bsp.TPL.sensor_bright < 10)
      lcd.print(" ");  

      lcd.setCursor(0,1);
      lcd.print("В=");
      lcd.print(bsp.TPL.sensor_hum);
      lcd.print("%    ");
      if (bsp.TPL.sensor_hum < 10)
      lcd.print(" ");

      lcd.setCursor(9,1);
      lcd.print("У=");
      lcd.print(bsp.TPL.set_hum);
      lcd.print("%  ");
      if (bsp.TPL.set_hum < 10)
      lcd.print(" ");  
      break;
    }
    case 2:{
      lcd.print("O=");
      lcd.print(bsp.TPL.sensor_bright);
      lcd.print("Лк  ");
      if (bsp.TPL.sensor_bright < 10)
        lcd.print("  ");
      else
      if (bsp.TPL.sensor_bright < 100)
        lcd.print("  ");

      lcd.setCursor(9,0);
      lcd.print("У=");
      lcd.print(bsp.TPL.set_bright);
      lcd.print("Лк");
      if (bsp.TPL.sensor_bright < 10)
      lcd.print(" ");    

      lcd.setCursor(0,1);
      lcd.print("В=");
      lcd.print(bsp.TPL.sensor_hum);
      lcd.print("%  ");
      if (bsp.TPL.sensor_hum < 10)
      lcd.print(" ");

      lcd.setCursor(9,1);
      lcd.print("Вр=");
      lcd.print(bsp.TPL.set_hour);  
      lcd.print("ч ");
      if (bsp.TPL.set_hum < 10)
      lcd.print(" ");  
      break;
    }
  }




}





//************************************************************************************************
// Функция работы с лампой освещения
//************************************************************************************************
void tepl_lamp(void){
    if (!bsp.mon.lock)   {                                              // Если выключен режим блокировки
    bsp_deviceControl(tpl_dev_lamp, false);                             //    Отключение лампы
    bsp.TPL.lamp.captTimer = millis();                                  //    Запись значения внутреннего таймера 
    return;                                                             //    Выход из функции
  }

  if (millis() - bsp.TPL.lamp.captTimer < bsp.TPL.lamp.delay) return;   // Если задержка функции еще не выполнена выход
  bsp.TPL.lamp.captTimer = millis();


  switch(bsp.TPL.lamp.state){                                               // Проверка по состояниям лампы
    case 0:{                                                                // Состояние - проверка освещенности
        if (bsp.TPL.sensor_bright <= bsp.TPL.set_bright + LAMP_LOW_SET){    // Если освещенность снизилась меньше уставки
          bsp.TPL.lamp.state = 1;                                           // Переход в состояние проверки восстановления освещенности
          bsp.TPL.lamp.delay = 100;                                         // Задержка на проверку восстановления освещенности
          bsp.TPL.lamp.fixTimer = millis();                                 // Запись времени когда освещенности снизилась
      }
      break;
    }
    case 1:{                                                                // Состояние проверка снижения освещенности в течении времени LAMP_DELAY_ON
        if (bsp.TPL.sensor_bright >= bsp.TPL.set_bright + LAMP_HIGH_SET){   // Если освещенность восстановилась
          bsp.TPL.lamp.state = 0;                                           // Возврат на состояние проверки снижения освещенности
          break;
        }
     if (millis() - bsp.TPL.lamp.fixTimer < LAMP_DELAY_ON){                 // Если освещенность не восстанавливается уже больше чем LAMP_DELAY_ON
        bsp_deviceControl(tpl_dev_lamp, true);                              // Включение лампы
        bsp.TPL.lamp.state = 2;                                             // Переход в состояние включенной лампы
        bsp.TPL.lamp.delay = LAMP_DELAY_OFF;
        break;
     }
     break;   
    }
    case 2:{                                                                // Состояние выключение лампы при достижении заданного значения освещенности
      if (bsp.TPL.sensor_bright >= bsp.TPL.set_bright + LAMP_HIGH_SET){     // Если освещенность восстановилась
          bsp.TPL.lamp.state = 0;                                           // Возврат на состояние проверки снижения освещенности
          bsp_deviceControl(tpl_dev_lamp, false);                           // Отключение лампы
          bsp.TPL.lamp.delay = LAMP_DELAY_ON;                               // Задержка на повторное включение лампы
          break;
        }

      break;
    }
    
  }




}

void tepl_pump(void){
  if (!bsp.mon.lock)   {                                              // Если выключен режим блокировки
    bsp_deviceControl(tpl_dev_pump, false);                           //    Отключение насоса
    bsp.TPL.pump.captTimer = millis();                                //    Запись значения внутреннего таймера
    return;                                                           //    Выход из функции
  }

  if (millis() - bsp.TPL.pump.captTimer < bsp.TPL.pump.delay) return;   // Если задержка функции еще не выполнена выход
  bsp.TPL.pump.captTimer = millis();                                    // Запись таймера

  switch(bsp.TPL.pump.state){                                           // Проверка по состояниям насоса
    case 0:{                                                            // Состояние - Насос отключен
      if (!bsp.mon.switch_hum_timer){                                    // Если включен режим полива по времени без проверки уровня влажности
        bsp.TPL.pump.delay = PUMP_DELAY_ON;                             // Запись таймера
        bsp.TPL.pump.state = 1;
        bsp_deviceControl(tpl_dev_pump, true);                          // Включение насоса
        break;
      }
      else{                                                             // Если включен режим проверки влажности
        if (bsp.TPL.sensor_hum <= bsp.TPL.set_hum + PUMP_HUM_SET){   // Если температура ниже температуры уставки + разница
          bsp.TPL.pump.delay = PUMP_DELAY_ON;                             // Запись таймера
          bsp.TPL.pump.state = 1;
          bsp_deviceControl(tpl_dev_pump, true);                          // Включение насоса
        }
        break;
      }
      break;
    }
    case 1:{                                                            // Состояние - насос включен
      bsp_deviceControl(tpl_dev_pump, false);                           // Отключение насоса
      bsp.TPL.pump.delay = bsp.TPL.set_hour * 3600000;                     // Следующая проверка влажности через время
      bsp.TPL.pump.state = 0;
      break;
    }
  }


}





//************************************************************************************************
// Функция работы с вентилятором
//************************************************************************************************
void tepl_vent(void){
    if (!bsp.mon.lock)   {                                              // Если выключен режим блокировки
    bsp_deviceControl(tpl_dev_vent, false);                             //    Отключение вентиялтора
    MyServo.write(VENT_SERVO_MIN_ANGLE);                                //    Сервоприводы - на минимум
    bsp.TPL.vent.captTimer = millis();                                  //    Запись значения внутреннего таймера 
    return;                                                             //    Выход из функции
  }

  if (millis() - bsp.TPL.vent.captTimer < bsp.TPL.vent.delay) return;   // Если задержка функции еще не выполнена выход
  bsp.TPL.vent.captTimer = millis();                                    // Запись таймера

  switch(bsp.TPL.vent.state){                                           // Проверка по состояниям вентилятора
    case 0:{                                                            // Состояние - выключено
      if (bsp.TPL.sensor_temp >= bsp.TPL.set_temp + VENT_LOW_SET){      // Если температура выше уставки
        bsp.TPL.vent.state = 1;                                         // Переход в режим включение вентиялтора
        bsp_deviceControl(tpl_dev_vent, true);                          // Включение вентиялтора
        MyServo.write(VENT_SERVO_MAX_ANGLE);                            // Сервоприводы на максимум
        bsp.TPL.vent.delay = VENT_DELAY_TIME;                           // Задержка выключения
        
      }
      break;
    }
    case 1:{                                                            // Состояние - включено
      if (bsp.TPL.sensor_temp <= bsp.TPL.set_temp + VENT_HIGH_SET){     // Если температура ниже уставки
        bsp.TPL.vent.state = 0;                                         // Перход в сосотяние выключенного вентиялтора
        bsp_deviceControl(tpl_dev_vent, false);                         // Выключение вентилятора
         MyServo.write(VENT_SERVO_MIN_ANGLE);                           // Сервоприводы на мимниум
        bsp.TPL.vent.delay = VENT_DELAY_TIME;                           // Задержка включения
      }  
      break;
    }
  }




}


//************************************************************************************************
// Функция работы с нагревателем
//************************************************************************************************
void tepl_heater(void){
  if (!bsp.mon.lock)   {                                              // Если выключен режим блокировки
    bsp_deviceControl(tpl_dev_heater, false);                         //    Отключение нагрвателя
    bsp.TPL.heater.captTimer = millis();                              //    Запись значения внутреннего таймера
    return;                                                           //    Выход из функции
  }

  if (millis() - bsp.TPL.heater.captTimer < bsp.TPL.heater.delay) return;   // Если задержка функции еще не выполнена выход
  bsp.TPL.heater.captTimer = millis();                                // Запись таймера

  switch(bsp.TPL.heater.state){                                       // Проверка по состояниям нагревателя
    case 0:{                                                          // Состояние нагрева - отключено
      if (bsp.TPL.sensor_temp <= bsp.TPL.set_temp + HEATER_LOW_SET){  // Если температура ниже температуры уставки + разница
        bsp.TPL.heater.state = 1;                                     // Переход в состояние нагрева
        bsp_deviceControl(tpl_dev_heater, true);                      // Включение реле нагрева
        bsp.TPL.heater.delay = HEATER_DELAY_TIME;                     // Задерка на проверку
        
      }
      break;
    }
    case 1:{                                                          // Состояние нагрева - включено
      if (bsp.TPL.sensor_temp >= bsp.TPL.set_temp + HEATER_HIGH_SET){ // Если температура выше уставки
        bsp.TPL.heater.state = 0;                                     // Переход в состояние - выключено
        bsp_deviceControl(tpl_dev_heater, false);                     // Отключение реле нагрева
        bsp.TPL.heater.delay = HEATER_DELAY_TIME;                     // Задержка
      }  
      break;
    }
  }




}
