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
  * @file EPD.h
  * 
  * Helper functions for initialisizing and shutdown of the M5Paper.
  */
#pragma once

/* Initialize the M5Paper */
void InitEPD(bool clearDisplay = true)
{
   M5.begin(true, false, true, true, false);
   M5.RTC.begin();
   
   M5.EPD.SetRotation(0);
   M5.TP.SetRotation(0);
   if (clearDisplay) {
      M5.EPD.Clear(true);
   }
//   disableCore0WDT();
}

/* 
 *  Shutdown the M5Paper 
 *  NOTE: the M5Paper could not shutdown while on usb connection.
 *        In this case use the esp_deep_sleep_start() function.
 * https://community.m5stack.com/topic/2892/m5paper-shutdown-deep-sleep-wakeup/12
 * https://community.m5stack.com/topic/2851/m5paper-wakeup-cause/8
*/
void ShutdownEPD(int sec, bool touchWakeUp = true)
{
   Serial.println("Shutdown");
   M5.disableEPDPower();
   M5.disableEXTPower();
   esp_sleep_enable_timer_wakeup((uint64_t)sec * 1000000LL);
   esp_sleep_enable_ext0_wakeup((gpio_num_t)M5EPD_KEY_PUSH_PIN, LOW);
   if (touchWakeUp) {
      esp_sleep_enable_ext0_wakeup((gpio_num_t)GPIO_NUM_36, LOW);    // TOUCH_INT
   }
   gpio_hold_en((gpio_num_t)M5EPD_MAIN_PWR_PIN);
   gpio_deep_sleep_hold_en();
   esp_deep_sleep_start();
}
