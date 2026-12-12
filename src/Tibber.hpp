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
  * @file Tibber.h
  * 
  * Class for reading all the Tibber data.
  */
#pragma once
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>
#include "Utils.hpp"

const char* rootCACertificate = R"string_literal(
-----BEGIN CERTIFICATE-----
MIIDQTCCAimgAwIBAgITBmyfz5m/jAo54vB4ikPmljZbyjANBgkqhkiG9w0BAQsF
ADA5MQswCQYDVQQGEwJVUzEPMA0GA1UEChMGQW1hem9uMRkwFwYDVQQDExBBbWF6
b24gUm9vdCBDQSAxMB4XDTE1MDUyNjAwMDAwMFoXDTM4MDExNzAwMDAwMFowOTEL
MAkGA1UEBhMCVVMxDzANBgNVBAoTBkFtYXpvbjEZMBcGA1UEAxMQQW1hem9uIFJv
b3QgQ0EgMTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBALJ4gHHKeNXj
ca9HgFB0fW7Y14h29Jlo91ghYPl0hAEvrAIthtOgQ3pOsqTQNroBvo3bSMgHFzZM
9O6II8c+6zf1tRn4SWiw3te5djgdYZ6k/oI2peVKVuRF4fn9tBb6dNqcmzU5L/qw
IFAGbHrQgLKm+a/sRxmPUDgH3KKHOVj4utWp+UhnMJbulHheb4mjUcAwhmahRWa6
VOujw5H5SNz/0egwLX0tdHA114gk957EWW67c4cX8jJGKLhD+rcdqsq08p8kDi1L
93FcXmn/6pUCyziKrlA4b9v7LWIbxcceVOF34GfID5yHI9Y/QCB/IIDEgEw+OyQm
jgSubJrIqg0CAwEAAaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMC
AYYwHQYDVR0OBBYEFIQYzIU07LwMlJQuCFmcx7IQTgoIMA0GCSqGSIb3DQEBCwUA
A4IBAQCY8jdaQZChGsV2USggNiMOruYou6r4lK5IpDB/G/wkjUu0yKGX9rbxenDI
U5PMCCjjmCXPI6T53iHTfIUJrU6adTrCC2qJeHZERxhlbI1Bjjt/msv0tadQ1wUs
N+gDS63pYaACbvXy8MWy7Vu33PqUXHeeE6V/Uq2V8viTO96LXFvKWlJbYK8U90vv
o/ufQJVtMVT8QtPHRh8jrdkPSHCa2XV4cdFyQzR1bldZwgJcJmApzyMZFo6IQ6XU
5MsI+yMRQ+hDKXJioaldXgjUkK642M4UwtBV8ob2xJNDd2ZhwLnoQdeXeGADbkpy
rqXRfboQnoZsG4q5WTP468SQvvG5
-----END CERTIFICATE-----
)string_literal";

// #define TIBBER_TESTING

#define MAX_TIBBER   13
#define MAX_QUARTER_HOURLY 100

/**
  * Class for reading all the Tibber price data
  */
class Tibber
{
public:
   float  hourlyPriceMin;
   float  hourlyPriceMax;
   float  currentPrice;
     float  hourlyPrice[MAX_TIBBER];        //!< prices per hour
    float  quarterlyPrice[MAX_QUARTER_HOURLY];        //!< prices per 15min
    float  quarterlyPriceMin;
    float  quarterlyPriceMax;
   
protected:
   /* Calls the Tibber API to get the json data. */
   bool GetTibberJsonDoc(DynamicJsonDocument &doc)
   {

#ifdef TIBBER_TESTING
      DeserializationError error = deserializeJson(doc, TIBBER_RESP);
      
      if (error) {
         Serial.print(F("deserializeJson() failed: "));
         Serial.println(error.c_str());
         return false;
      } else {
         return true;
      }

#endif
      WiFiClientSecure client;
      HTTPClient http;
      String     uri = "/v1-beta/gql";

      client.stop();
      client.setCACert(rootCACertificate);

      http.begin(client, TIBBER_SRV, TIBBER_PORT, uri, true);
      http.setAuthorizationType("Bearer");
      http.setAuthorization(TIBBER_API_KEY);
      http.addHeader("Content-Type", "application/json");
       http.addHeader("Accept", "application/json");
    
#ifdef TIBBER_QUARTER_HOURLY
       String payload = R"string_literal(
{
    "query": "{\n  viewer {\n    homes {\n      currentSubscription {\n        priceInfo(resolution: QUARTER_HOURLY) {\n          current {\n            total\n            startsAt\n          }\n          today {\n            total\n            startsAt\n          }\n          tomorrow {\n            total\n            startsAt\n          }\n        }\n      }\n    }\n  }\n}"
}
       )string_literal";
#else
       String payload = R"string_literal(
{
    "query": "{\n  viewer {\n    homes {\n      currentSubscription {\n        priceInfo {\n          current {\n            total\n            startsAt\n          }\n          today {\n            total\n            startsAt\n          }\n          tomorrow {\n            total\n            startsAt\n          }\n        }\n      }\n    }\n  }\n}"
}
       )string_literal";
#endif
      int httpCode = http.POST(payload);

      if (httpCode != HTTP_CODE_OK) {
         Serial.printf("GetTibber failed, error: %d\n", httpCode);
         client.stop();
         http.end();
         return false;
      } else {
         DeserializationError error = deserializeJson(doc, http.getStream());
         
         if (error) {
            Serial.print(F("deserializeJson() failed: "));
            Serial.println(error.c_str());
            return false;
         } else {
            return true;
         }
      }
   }

   /* Fill from the json data into the internal data. */
   bool Fill(const JsonObject &root) 
   {
      Clear();
      JsonObject priceInfo   = root["data"]["viewer"]["homes"][0]["currentSubscription"]["priceInfo"];
      currentPrice           = priceInfo["current"]["total"].as<float>() * 100.0f;
       String currentStartsAt = priceInfo["current"]["startsAt"].as<const char *>();

       JsonArray prices = priceInfo["today"];
       JsonArray tomorrow = priceInfo["tomorrow"];
       int outputIdx = 0;
       int inputIdx = 0;
       bool usingTomorrow = false;
       float lastPrice = currentPrice;   // pads missing intervals at the end of the input arrays

       // skip entries that start before the current interval
       while (inputIdx < (int)prices.size()) {
          String priceStartsAt = prices[inputIdx]["startsAt"].as<const char *>();
          if (priceStartsAt == currentStartsAt) {
             break;
          }
          inputIdx++;
       }

#ifdef TIBBER_QUARTER_HOURLY
       while (outputIdx < MAX_QUARTER_HOURLY) {
          if (inputIdx >= (int)prices.size() && !usingTomorrow) {
             // today's entries are exhausted: continue with tomorrow's
             prices = tomorrow;
             inputIdx = 0;
             usingTomorrow = true;
          }
          if (inputIdx < (int)prices.size()) {
             JsonVariant total = prices[inputIdx]["total"];
             if (!total.isNull()) {
                lastPrice = total.as<float>() * 100.0f;
             }
             inputIdx++;
          }
          quarterlyPrice[outputIdx] = lastPrice;
          if (quarterlyPrice[outputIdx] < quarterlyPriceMin) {
             quarterlyPriceMin = quarterlyPrice[outputIdx] - 4;
          }
          if (quarterlyPrice[outputIdx] > quarterlyPriceMax) {
             quarterlyPriceMax = quarterlyPrice[outputIdx] + 4;
          }
          outputIdx++;
       }
#else
       while (outputIdx < MAX_TIBBER) {
          if (inputIdx >= (int)prices.size() && !usingTomorrow) {
             // today's entries are exhausted: continue with tomorrow's
             prices = tomorrow;
             inputIdx = 0;
             usingTomorrow = true;
          }
          if (inputIdx < (int)prices.size()) {
             JsonVariant total = prices[inputIdx]["total"];
             if (!total.isNull()) {
                lastPrice = total.as<float>() * 100.0f;
             }
             inputIdx++;
          }
          hourlyPrice[outputIdx] = lastPrice;
          if (hourlyPrice[outputIdx] < hourlyPriceMin) {
             hourlyPriceMin = hourlyPrice[outputIdx] - 4;
          }
          if (hourlyPrice[outputIdx] > hourlyPriceMax) {
             hourlyPriceMax = hourlyPrice[outputIdx] + 4;
          }
          outputIdx++;
       }
#endif

       /*for (int i = 0; i < MAX_TIBBER; i++) {
         if (i < hourly_list.size())
         {
            // time_t priceTimestamp    = LocalTime(hourly_list[i]["startsAt"].as<int>());
            hourlyPrice[i] = hourly_list[i]["total"].as<float>() * 100.0f;
            Serial.printf("i: %d; val: %d\n", i, hourlyPrice[i]);

            if (hourlyPrice[i] < hourlyPriceMin) {
               hourlyPriceMin = hourlyPrice[i];
            }
            if (hourlyPrice[i] > hourlyPriceMax) {
               hourlyPriceMax = hourlyPrice[i];
            }
         }
      }*/

      return true;
   }

public:
    Tibber() :
       currentPrice(0.0f),
       hourlyPriceMin(200.0f),
       hourlyPriceMax(-200.0f),
       quarterlyPriceMin(200.0f),
       quarterlyPriceMax(-200.0f)
    {
       Clear();
    }

    /* Clear the internal data. */
    void Clear()
    {
       memset(hourlyPrice,       0, sizeof(hourlyPrice));
       memset(quarterlyPrice,   0, sizeof(quarterlyPrice));
    }

   /* Start the request and the filling. */
   bool Get()
   {
      DynamicJsonDocument doc(64 * 1024);
   
      if (GetTibberJsonDoc(doc)) {
         return Fill(doc.as<JsonObject>());
      }
      return false;
   }
};
