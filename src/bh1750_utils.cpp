/* Copyright (C) 2026 Ricardo Guzman - CE2RXU
 *
 * This file is part of LoRa APRS Wx Station.
 *
 * LoRa APRS Wx Station is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * LoRa APRS Wx Station is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with LoRa APRS Wx Station. If not, see <https://www.gnu.org/licenses/>.
 */

#include "boards_pinout.h"
#include <bh1750_utils.h>
#include <BH1750.h>
#include "display.h"
#include "utils.h"

#define luminousEfficacy (112.0)  // Luminous efficacy for sunlight in lumens per watt

extern  uint8_t             bh1750Addr;
extern  String              seventhLine;

bool    bh1750SensorFound   = false;
String  Luminosity          = "...";

namespace BH1750_Utils {

    BH1750  lightMeter;

    void setup() {
        bool status;
        if (bh1750Addr != 0x00) {
            status = lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, bh1750Addr, &Wire);
            if (!status) {
                Serial.println("Could not initialize BH1750 sensor, check sensor!");
                displayShow("ERROR", "", "BH1750 found but ", "could not init ...", 2000);
            } else {
                Serial.println("init : BH1750 Module  ...     done!");
                bh1750SensorFound = true;
            }
        } else {
            Serial.println("Could not find a BH1750 sensor, check wiring!");
            displayShow("ERROR", "", "BH1750 NOT FOUND !!!", "", 2000);
        }
    }

    String generateLumString(float lum) {
        String light = ""; 
        light  = String((int)lum);
        switch (light.length()) {
            case 1:
                return "00" + light;
                break;
            case 2:
                return "0" + light;
                break;
            case 3:
                return light;
                break;
            default:
                return "...";
        }
    }

    void readSensor() {  //  BH1750 / GY-302 light sensor
        float lux = lightMeter.readLightLevel();
        if (lux > 40000) Serial.println("Lux > 40000!!!!");
        /*if (lux > 40000.0) {
            if (lightMeter.setMTreg(32)) {      // reduce measurement time - needed in direct sun light
                Serial.println("Setting MTReg to low value for high light environment");
            } else {
                Serial.println("Error setting MTReg to low value for high light environment");
            }
        } else {
            if (lux > 10.0) {
                if (lightMeter.setMTreg(69)) {  // typical light environment
                    Serial.println("Setting MTReg to default value for normal light environment");
                } else {
                    Serial.println("Error setting MTReg to default value for normal light environment");
                }
            } else {
                if (lux <= 10.0) {              // very low light environment
                    if (lightMeter.setMTreg(138)) {
                        Serial.println("Setting MTReg to high value for low light environment");
                    } else {
                        Serial.println("Error setting MTReg to high value for low light environment"));
                    }
                }
            }
        }*/
        Luminosity = generateLumString(lux/luminousEfficacy);
        seventhLine = "Luminosity : ";
        seventhLine += Luminosity;
        seventhLine += " W/m2";
    }    

}