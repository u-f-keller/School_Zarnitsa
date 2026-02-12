#ifndef _SETTINGS_H_
#define _SETTINGS_H_

// Уставки для датчиков и крутилок
#define TEMPERATURE_SET_MIN             20    // Уставка минимальной регулируемой температуры
#define TEMPERATURE_SET_MAX             35    // Уставка максимальной регулируемой температуры

#define BRIGHT_SET_MIN                  100    // Уставка минимального значения освещения
#define BRIGHT_SET_MAX                  2000    // Уставка максимального значения освещения

#define HUMIDITY_SET_MIN                20    // Уставка минимального значения влажности
#define HUMIDITY_SET_MAX                90    // Уставка максимального значения влажности

#define TEMPERATURE_SENSOR_0_DEGREE     1.29 //0.854 // Вольт, параметр значения датчика температуры при 0 градусов
#define TEMP_SENS_D_COEF                TEMPERATURE_SENSOR_0_DEGREE / (5.0 / 1024.0)

#define TEMP_POLINOM_A0                -32.35437505593758
#define TEMP_POLINOM_A1                32.76729470265634
#define TEMP_POLINOM_A2               -6.677633659088549
#define TEMP_POLINOM_A3               0.5680467214796612

#define HUMIDITY_SENSOR_0_PROCENT       3.47  // Вольт, параметр значения датчика влажности при 0% влажности
#define HUMIDITY_SENSOR_100_PROCENT     2.55 // Вольт, параметр значения датчика влажности при 100% влажности

#define BRIGHT_SENSOR_0_LUX             0    // Вольт, параметр значения датчика освещенности, при 0 освещенности
#define BRIGHT_SENSOR_1000_LUX          0.3322  // Вольт, параметр значения датчика освещенности, при 1000 люкс освещенности






//Параметры датчиков
#define LIGHT_SENSOR_P_COEF             0.184 // Коэффициент P для преобразования датчика освещенности
#define TEMPERATURE_SENSOR_K_COEF       0.3   // Коэффициент P для преобразования датчика температуры
#define HUMIDITY_SENSOR_P_COEF          0.2   // Коэффициент P для преобразования датчика влажности

#define HEATER_LOW_SET                  -2     // Значение разницы температуры при которой включается нагреватель
#define HEATER_HIGH_SET                 0      // Значение разницы температуры при которой выключается нагреватель
#define HEATER_DELAY_TIME               3000   // Время задержки включения/выключения для нагревателя в мСек

#define VENT_LOW_SET                    3      // Значение разницы температуры при которой включается вентилятор
#define VENT_HIGH_SET                   1      // Значение разницы температуры при котороый выключается вентиялтор
#define VENT_DELAY_TIME                 5000   // Время задержки вкл/откл вентиялттора в мСек
#define VENT_SERVO_MAX_ANGLE            75    // Максимальный угол поворота сервопривода
#define VENT_SERVO_MIN_ANGLE            0      // Минимальный угол поворота сервопривода

#define LAMP_LOW_SET                    1      // Значение разницы в килоЛюкс для включения лампы
#define LAMP_DELAY_ON                   60000  // Задержка на проверку снижения освещенности
#define LAMP_HIGH_SET                   0      // Значение разницы в килоЛюкс для выключения лампы
#define LAMP_DELAY_OFF                  60000  // Задержка на проверку восстановления освещенности

#define PUMP_DELAY_ON                   10000  // мСек, время включения насоса полива
#define PUMP_HUM_SET                    -5      // %, разница уставки влажности для включения насоса в режиме влажность







// Настройка выходов LCD экрана
#define LCD_E_PIN       3
#define LCD_RS_PIN      2
#define LCD_D4          4
#define LCD_D5          5
#define LCD_D6          6
#define LCD_D7          7

// Настройка выходов реле
#define RELAY1_PIN      8
#define RELAY2_PIN      10
#define RELAY3_PIN      11
#define RELAY4_PIN      12

// Настройка входов
#define PIN_DISP        1
#define PIN_LOCK        0
#define PIN_HUM_TIMER   13


// Настройка аналоговых входов
#define TEMP_POT        0
#define LIGHT_POT       1
#define RHe_POT         2
#define SENSOR_BRIGHT   3
#define SENSOR_RH       4
#define SENSOR_TEMP     5

// Настройка выхода сервопривода
#define SERVO_OUT       9



typedef enum{

  tpl_dev_heater = 0,
  tpl_dev_pump,
  tpl_dev_vent,
  tpl_dev_lamp,

}Teplitsa_devices_Enum;





typedef struct{
  uint32_t captTimer;
  uint32_t delay;
  uint8_t  state;
  uint8_t  rowState:1;
  uint8_t  prev_rowState:1;
  uint8_t  switch_hum_timer:1;
  uint8_t  prev_sw_humTimer:1;
  uint8_t  lock:3;

}LCD_TypeDef;


typedef struct{

  uint32_t captTimer;
  uint32_t fixTimer;
  uint8_t  state;
  uint32_t delay;


}TPL_Devices_TypeDef;




typedef struct{

  TPL_Devices_TypeDef      heater, vent, lamp, pump;

  uint8_t   set_temp;
  uint32_t   set_bright;
  uint8_t   set_hum;
  uint8_t   set_hour;

  uint8_t   sensor_temp;
  uint32_t   sensor_bright;
  uint8_t   sensor_hum;

}Teplitsa_TypeDef;








typedef struct{

  LCD_TypeDef                   mon;
  Teplitsa_TypeDef              TPL;

  float                         tempPot_procent;
  float                         LightPot_procent;
  float                         RHPot_procent;

  float                         sensor_bright_value;
  float                         sensor_RH_value;
  float                         sensor_temp_value;


  uint32_t tick;



}BSP_TypeDef;

















#endif
