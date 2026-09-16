#define REAL_APP

#ifdef REAL_APP
/*
   Copyright (C) 2021 SFini

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
/**
  * @file Weather.h
  * 
  * Main file with setup() and loop()
  */
  
#include <M5EPD.h>
#include "Config.hpp"
#include "ConfigOverride.hpp"
#include "Data.hpp"
#include "Display.hpp"
#include "Battery.hpp"
#include "EPD.hpp"
#include "EPDWifi.hpp"
#include "SHT30.hpp"
#include "Time.hpp"
#include "Utils.hpp"
#include "Weather.hpp"
#include "Tibber.hpp"
#include "TouchButton.hpp"
#include <MQTT.h>

WiFiClient net;
MQTTClient client;

MyData         myData;            // The collection of the global data
WeatherDisplay myDisplay(myData); // The global display helper class

/* Start and M5Paper instance */
void setup()
{
   InitEPD(true);

   if (StartWiFi(myData.wifiRSSI)) {
      GetBatteryValues(myData);
      GetSHT30Values(myData);

      client.begin(IPAddress(192, 168, 2, 4), 1883, net);
      while (!client.connect("m5paper")) {
         Serial.print(".");
         delay(1000);
      }
      char tempS[12];
      snprintf(tempS, sizeof(tempS), "%.2f", myData.sht30Temperatur);
      client.publish("temp/kitchen", tempS);

      char battS[12];
      snprintf(battS, sizeof(battS), "%d", myData.batteryCapacity);
      client.publish("batt/kitchen", battS);

      if (IsTouchedInRegion(15, 35, 232, 251)) {
         client.publish("vent/kitchen/toggle", "true");
      }

      if (myData.weather.Get()) {
         SetRTCDateTime(myData);
      }

      if (!myData.tibber.Get()) {
         Serial.println("Unable to fetch Tibber data");
      }

      myData.Dump();
      myDisplay.Show();
      StopWiFi();
   }
   M5.shutdown(GetSecondsUntilWholeHour()); // every 1 hour
}

/* Main loop. Never reached because of shutdown */
void loop()
{ 
   // Clear out all previous touch screen interrupts
   while(digitalRead(GPIO_NUM_36) == LOW)
   {
      M5.TP.flush();
      delay(10);
   }

   // Don't refresh in the night to save the battery
   time_t now = GetRTCTime();
   if (hour(now) >= 22) {
      ShutdownEPD(GetSecondsUntilNextDay(6), false); // until 6 am
   } else {
      ShutdownEPD(GetSecondsUntilWholeHour()); // every 1 hr
   }
}

#else
#include <M5EPD.h>

M5EPD_Canvas canvas(&M5.EPD);

int x, y= 0;
void setup()
{
   M5.begin();
   M5.EPD.SetRotation(0);
   M5.EPD.Clear(true);
   canvas.createCanvas(960, 540);
   canvas.setTextSize(5);
   canvas.drawString("Touch The Screen!", 200, 20);
   canvas.pushCanvas(0, 0, UPDATE_MODE_DU4);

   if (M5.TP.available() || esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0)
   {
      M5.TP.update();
      tp_finger_t fingerItem = M5.TP.readFinger(0);
      x = fingerItem.x;
      y = fingerItem.y;
      canvas.setTextSize(5);
      canvas.drawFloat(x, 0, 200, 60);
      canvas.drawFloat(y, 0, 400, 60);
      canvas.pushCanvas(0, 0, UPDATE_MODE_DU4);
   }
}

void loop()
{

   
   // Clear out all previous touch screen interrupts
   while(digitalRead(GPIO_NUM_36) == LOW)
   {
      M5.TP.flush();
      delay(10);
   }

   Serial.println("before sleep");
   Serial.flush();
   delay(1000);

   // Enable timer (3600 s)
   esp_sleep_enable_timer_wakeup(3600 * 1000000UL);

   // Enable touch screen
   esp_sleep_enable_ext0_wakeup(GPIO_NUM_36, LOW);

   // Test light sleep or ...
   //  esp_light_sleep_start();

   // ... test deep sleep
   // Keep power mosfet on while in deep sleep
   gpio_hold_en((gpio_num_t) M5EPD_MAIN_PWR_PIN);
   gpio_deep_sleep_hold_en();
   esp_deep_sleep_start();

   // Only reached after light sleep
   Serial.println("after sleep");
   delay(1000);
}
#endif