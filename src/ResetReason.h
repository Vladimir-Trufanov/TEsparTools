/** Arduino, ESP32, C/C++ *********************************** ResetReason.h ***
 * 
 *                  Вывести информацию о причине перезагрузки контроллера ESP32 
 * 
 * v1.2.1, 12.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 26.02.2026
 * 
**/

#include <Arduino.h>
#include <esp_system.h>

// Переопределение для последовательного порта
// #define sayresetln Serial.println
// Переопределение для ---последовательного порта
#include <says.h>
#define sayresetln sayln

// **************************************************************************** 
// *      Вывести информацию о причине перезагрузки ядра контроллера ESP32    *
// *                           (дополнительный метод)                         *
// ****************************************************************************
// https://docs.espressif.com/projects/arduino-esp32/en/latest/api/reset_reason.html
// Author:  Evandro Luis Copercini - 2017
#if CONFIG_IDF_TARGET_ESP32  // ESP32/PICO-D4
#include "esp32/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32S2
#include "esp32s2/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C2
#include "esp32c2/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C3
#include "esp32c3/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32S3
#include "esp32s3/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C6
#include "esp32c6/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32H2
#include "esp32h2/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32P4
#include "esp32p4/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C5
#include "esp32c5/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C61
#include "esp32c61/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32S31
#include "esp32s31/rom/rtc.h"
#else
#error Target CONFIG_IDF_TARGET is not supported
#endif
/*
typedef enum 
{
  NO_MEAN                =  0,
  POWERON_RESET          =  1,    / **<1, Vbat power on reset* /
  SW_RESET               =  3,    / **<3, Software reset digital core* /
  OWDT_RESET             =  4,    / **<4, Legacy watch dog reset digital core* /
  DEEPSLEEP_RESET        =  5,    / **<3, Deep Sleep reset digital core* /
  SDIO_RESET             =  6,    / **<6, Reset by SLC module, reset digital core* /
  TG0WDT_SYS_RESET       =  7,    / **<7, Timer Group0 Watch dog reset digital core* /
  TG1WDT_SYS_RESET       =  8,    / **<8, Timer Group1 Watch dog reset digital core* /
  RTCWDT_SYS_RESET       =  9,    / **<9, RTC Watch dog Reset digital core* /
  INTRUSION_RESET        = 10,    / **<10, Instrusion tested to reset CPU* /
  TGWDT_CPU_RESET        = 11,    / **<11, Time Group reset CPU* /
  SW_CPU_RESET           = 12,    / **<12, Software reset CPU* /
  RTCWDT_CPU_RESET       = 13,    / **<13, RTC Watch dog Reset CPU* /
  EXT_CPU_RESET          = 14,    / **<14, for APP CPU, reset by PRO CPU* /
  RTCWDT_BROWN_OUT_RESET = 15,    / **<15, Reset when the vdd voltage is not stable* /
  RTCWDT_RTC_RESET       = 16     / **<16, RTC Watch dog reset digital core and rtc module* /
} RESET_REASON;
*/
void print_reset_reason(int reason) 
{
  switch (reason) 
  {
    case 1:  sayresetln("POWERON_RESET - cброс при включении питания");          break; // Vbat power on reset
    case 3:  sayresetln("SW_RESET - программный сброс ядра контроллера");        break; // Software reset digital core
    case 4:  sayresetln("OWDT_RESET - сброс ядра по устаревшему таймеру");       break; // Legacy watch dog reset digital core
    case 5:  sayresetln("DEEPSLEEP_RESET - сброс в режиме глубокого сна");       break; // Deep Sleep reset digital core
    case 6:  sayresetln("SDIO_RESET - сброс ядра с помощью модуля SLC");         break; // Reset by SLC module, reset digital core
    case 7:  sayresetln("TG0WDT_SYS_RESET - сброс по 0-му сторожевому таймеру"); break; // Timer Group0 Watch dog reset digital core
    case 8:  sayresetln("TG1WDT_SYS_RESET - сброс по 1-му сторожевому таймеру"); break; // Timer Group1 Watch dog reset digital core
    case 9:  sayresetln("RTCWDT_SYS_RESET - сброс ядра по RTC Watchdog");        break; // RTC Watch dog Reset digital core
    case 10: sayresetln("INTRUSION_RESET - проверка перезагрузки");              break; // Instrusion tested to reset CPU
    case 11: sayresetln("TGWDT_CPU_RESET - сброс по аппаратному таймеру");       break; // Time Group reset CPU
    case 12: sayresetln("SW_CPU_RESET - программный сброс процессора ");         break; // Software reset CPU
    case 13: sayresetln("RTCWDT_CPU_RESET - сброс по срабатывания таймера RTC"); break; // RTC Watch dog Reset CPU
    case 14: sayresetln("EXT_CPU_RESET - сброс APP CPU основным процессором");   break; // for APP CPU, reset by PRO CPU
    case 15: sayresetln("RTCWDT_BROWN_OUT_RESET - просадка напряжения");         break; // Reset when the vdd voltage is not stable
    case 16: sayresetln("RTCWDT_RTC_RESET - сброс системы и модуля RTC");        break; // RTC Watch dog reset digital core and rtc module
    default: sayresetln("NO_MEAN - неучтенный сброс процессора");
  }
}
/*
Example Serial Log:
====================

rst:0x10 (RTCWDT_RTC_RESET),boot:0x13 (SPI_FAST_FLASH_BOOT)
configsip: 0, SPIWP:0x00
clk_drv:0x00,q_drv:0x00,d_drv:0x00,cs0_drv:0x00,hd_drv:0x00,wp_drv:0x00
mode:DIO, clock div:1
load:0x3fff0008,len:8
load:0x3fff0010,len:160
load:0x40078000,len:10632
load:0x40080000,len:252
entry 0x40080034
CPU0 reset reason:
RTCWDT_RTC_RESET
RTC Watch dog reset digital core and rtc module
CPU1 reset reason:
EXT_CPU_RESET
for APP CPU, reset by PRO CPU
Going to sleep
ets Jun  8 2016 00:22:57

rst:0x5 (DEEPSLEEP_RESET),boot:0x13 (SPI_FAST_FLASH_BOOT)
configsip: 0, SPIWP:0x00
clk_drv:0x00,q_drv:0x00,d_drv:0x00,cs0_drv:0x00,hd_drv:0x00,wp_drv:0x00
mode:DIO, clock div:1
load:0x3fff0008,len:8
load:0x3fff0010,len:160
load:0x40078000,len:10632
load:0x40080000,len:252
entry 0x40080034
CPU0 reset reason:
DEEPSLEEP_RESET
Deep Sleep reset digital core
CPU1 reset reason:
EXT_CPU_RESET
for APP CPU, reset by PRO CPU
Going to sleep
ets Jun  8 2016 00:22:57
*/

// **************************************************************************** 
// *         Вывести информацию о причине перезагрузки контроллера ESP32      *
// *                                 (основной метод)                         *
// ****************************************************************************
/*
@brief Reset reasons <esp_system.h>
typedef enum 
{
    ESP_RST_UNKNOWN,    //!< Reset reason can not be determined
    ESP_RST_POWERON,    //!< Reset due to power-on event
    ESP_RST_EXT,        //!< Reset by external pin (not applicable for ESP32)
    ESP_RST_SW,         //!< Software reset via esp_restart
    ESP_RST_PANIC,      //!< Software reset due to exception/panic
    ESP_RST_INT_WDT,    //!< Reset (software or hardware) due to interrupt watchdog
    ESP_RST_TASK_WDT,   //!< Reset due to task watchdog
    ESP_RST_WDT,        //!< Reset due to other watchdogs
    ESP_RST_DEEPSLEEP,  //!< Reset after exiting deep sleep mode
    ESP_RST_BROWNOUT,   //!< Brownout reset (software or hardware)
    ESP_RST_SDIO,       //!< Reset over SDIO
    ESP_RST_USB,        //!< Reset by USB peripheral
    ESP_RST_JTAG,       //!< Reset by JTAG
    ESP_RST_EFUSE,      //!< Reset due to efuse error
    ESP_RST_PWR_GLITCH, //!< Reset due to power glitch detected
    ESP_RST_CPU_LOCKUP, //!< Reset due to CPU lock up (double exception)
} esp_reset_reason_t;
*/
void PrintResetReason() 
{
  esp_reset_reason_t reason = esp_reset_reason();
  switch (reason) 
  {
  case ESP_RST_UNKNOWN:    sayresetln("Причину сброса выяснить не удалось");                                 break;
  case ESP_RST_POWERON:    sayresetln("Сброс после подачи питания (power-on event)");                        break;
  case ESP_RST_EXT:        sayresetln("Сброс от внешнего вывода (неприменимо для ESP32)");                   break;
  case ESP_RST_SW:         sayresetln("Программный сброс от вызова esp_restart");                            break;
  case ESP_RST_PANIC:      sayresetln("Программный сброс из-за сбоя ПО (exception/panic)");                  break;
  case ESP_RST_INT_WDT:    sayresetln("Сброс из-за прерывания от сторожевого таймера (interrupt watchdog)"); break;
  case ESP_RST_TASK_WDT:   sayresetln("Сброс из задачи сторожевого таймера (task watchdog)");                break;
  case ESP_RST_WDT:        sayresetln("Сброс из других сторожевых таймеров");                                break;
  case ESP_RST_DEEPSLEEP:  sayresetln("Сброс после выхода из режима deep sleep");                            break;
  case ESP_RST_BROWNOUT:   sayresetln("Сброс по просадке питания (brownout reset)");                         break;
  case ESP_RST_SDIO:       sayresetln("Сброс через SDIO");                                                   break;
  case ESP_RST_USB:        sayresetln("ESP_RST_USB");                                                        break;
  case ESP_RST_JTAG:       sayresetln("ESP_RST_JTAG");                                                       break;
  case ESP_RST_EFUSE:      sayresetln("ESP_RST_EFUSE");                                                      break;
  case ESP_RST_PWR_GLITCH: sayresetln("ESP_RST_PWR_GLITCH");                                                 break;
  case ESP_RST_CPU_LOCKUP: sayresetln("ESP_RST_CPU_LOCKUP");                                                 break;
  }
  // Выполняем дополнительные методы по ядрам контроллера
  // print_reset_reason(rtc_get_reset_reason(0)); // сняли причину перезагрузки с 0 ядра
  // print_reset_reason(rtc_get_reset_reason(1)); // сняли причину перезагрузки с 1 ядра
}

// ********************************************************** ResetReason.h ***
