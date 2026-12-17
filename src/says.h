/** Arduino, ESP32, C/C++ ****************************************** says.h ***
 * 
 *            Обеспечить вывод сообщений в последовательный порт и на периферию
 *                                                (в log файл, по ESP_NOW, ...)
 *                                                     
 * v2.3.2, 13.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 24.01.2026
**/

#pragma once 

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

char bufmes[256]; // буфер сообщения

/*
  Итоговое определение с наибольшими возможностями вывода 
  выглядит следующим образом:
  
  #define say(format, ...) \
  { \
    snprintf(bufmes, sizeof(bufmes), format, ##__VA_ARGS__); \
    Serial.print(bufmes); \
    esp_now_send(receiverAddress, (uint8_t *) bufmes, sizeof(bufmes)-1); \
  }

  #define sayln(format, ...) \
  { \
    snprintf(bufmes, sizeof(bufmes), format, ##__VA_ARGS__); \
    Serial.println(bufmes); \
    esp_now_send(receiverAddress, (uint8_t *) bufmes, sizeof(bufmes)-1); \
  }
*/

// Определяем общие разрешения вывода
#define   saySerial     // в последовательный порт
#define   sayEspNow32   // по EspNow для ESP32
//#define sayEspNow8266 // по EspNow для ESP8266
//#define sayLogFile    // в LogFile на SD

// Определяем вывод в последовательный порт
#ifdef saySerial 
  #define sayPrint   Serial.print(bufmes); 
  #define sayPrintln Serial.println(bufmes); 
#else
  #define sayPrint 
  #define sayPrintln 
#endif
// Определяем вывод по EspNow для ESP32
#ifdef sayEspNow32 
  #define sayNow32 esp_now_send(receiverAddress, (uint8_t *) bufmes, sizeof(bufmes)-1);
#else
  #define sayNow32 
#endif

// Формируем итоговые определения для say и sayln
#define say(format, ...) \
{ \
  snprintf(bufmes, sizeof(bufmes), format, ##__VA_ARGS__); \
  sayPrint \
  sayNow32 \
}
#define sayln(format, ...) \
{ \
  snprintf(bufmes, sizeof(bufmes), format, ##__VA_ARGS__); \
  sayPrintln \
  sayNow32 \
}

// ****************************************************************************
// *                  Проинициализировать ESP_NOW                             *
// ****************************************************************************
/*
[7]   ESP32-2432S028 (CYD)         MAC-Address: B8:D6:1A:5C:F9:54
                    Formated: {0xB8, 0xD6, 0x1A, 0x5C, 0xF9, 0x54} 

[13]  13_ESP32_2432S028_CYD        MAC_ADDRESS: A4:F0:0F:5A:B5:54   
    uint8_t  MAC_FORMATED[] = {0xA4, 0xF0, 0x0F, 0x5A, 0xB5, 0x54};
*/
#ifdef sayEspNow32 
uint8_t receiverAddress[] = {0xB8, 0xD6, 0x1A, 0x5C, 0xF9, 0x54};
esp_now_peer_info_t peerInfo;

void messageSent(const uint8_t *macAddr, esp_now_send_status_t status) 
{
  //Serial.print("ESP_NOW: отправлено ");
  if(status == ESP_NOW_SEND_SUCCESS)
  {
    //Serial.println("успешно");
  }
  else
  {
    //Serial.println("с ОШИБКОЙ");
  }
}

void ini_Esp_Now() 
{
  WiFi.mode(WIFI_STA);
  if (esp_now_init() == ESP_OK) 
  {
    Serial.println("ESP_NOW проинициализирован");
  }
  else 
  {
    Serial.println("Неудача инициализации ESP_NOW");
    return;
  }
  // Регистрируем callback-функцию, которая будет вызываться каждый раз после того, 
  // как данные отправлены с одного устройства ESP_NOW на другое.
  esp_now_register_send_cb((esp_now_send_cb_t)messageSent);   
  // Добавляем устройство в список сопряжённых для протокола ESP-NOW
  // до отправки данных на это устройство. Без добавления в список 
  // система не позволит отправить данные на указанный MAC-адрес.
  // Отправка готовится по 0 (текущему) каналу без шифрования (NULL,0) 
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) 
  {
    Serial.println("Ошибка сопряжения по ESP_NOW");
    return;
  }
}
#endif

/*
#include <stdio.h>

int main() {
    int age = 25;
    printf("I am %d years old\n", age);  // Вывод: I am 25 years old
    return 0;
}
Управление шириной поля и выравниванием:
printf("'%5d'\n", 12);    // '   12' (выравнивание по правому краю, дополнено пробелами слева)
printf("'%-5d'\n", 12);    // '12   ' (выравнивание по левому краю)
printf("'05d'\n", 12);    // '00012' (заполнение нулями)
Работа с числами с плавающей точкой:
printf("%.2f\n", 3.14159);  // 3.14 (два знака после запятой)
printf("%-8.2f\n", 12.3456); // '12.35' (ширина 8, точность 2)
Другие спецификаторы:
%c — символ (char)
%s — строка (char*)
%x или %X — шестнадцатеричное число (нижний/верхний регистр)
%o — восьмеричное число
%e или %E — научная нотация
%p — указатель
%n — записывает количество записанных символов в переменную, на которую указывает дополнительный аргумент
 
github.com
foxford.ru
Флаги форматирования:
- (минус) — выравнивание по левому краю
+ — принудительный вывод знака
пробел — вставка пробела перед положительными числами
# — альтернативная форма (например, для o или x добавляется префикс)
 
foxford.ru
metanit.com
Динамическая ширина и точность:
printf("%.*f\n", 3, 3.14159265);  // 3.142 (точность задаётся первым аргументом)
Примеры для Java

*/

// ***************************************************************** says.h ***
