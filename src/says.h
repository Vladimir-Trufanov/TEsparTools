/** Arduino, ESP32, C/C++ ****************************************** says.h ***
 * 
 *            Обеспечить вывод сообщений в последовательный порт и на периферию
 *                                                (в log файл, по ESP_NOW, ...)
 *                                                     
 * v2.3.1, 12.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 24.01.2026
**/

#pragma once 

char bufmes[256]; // буфер сообщения

#define   EspNow32
//#define EspNow8266

#ifdef EspNow32 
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
#endif

// ***************************************************************** says.h ***
