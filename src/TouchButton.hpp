/*
   Copyright (C) 2024 Mkonecny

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
  * @file TouchButton.h
  * 
  * For reading the Touch data
  */
#pragma once

#include <M5EPD.h>

/**
  * Read the battery voltage
  */
bool IsTouchedInRegion(int x, int y, int w, int h)
{
   if (M5.TP.available() || esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0)
   {
      M5.TP.update();
      tp_finger_t fingerItem = M5.TP.readFinger(0);
      int touchX = fingerItem.x;
      int touchY = fingerItem.y;
      return touchX >= x && touchX <= x + w && touchY >= y && touchY <= y + h;
   }

   return false;
}

