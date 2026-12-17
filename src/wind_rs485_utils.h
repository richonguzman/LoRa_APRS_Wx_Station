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

#ifndef WIND_RS485_UTILS_H_
#define WIND_RS485_UTILS_H_

#include <Arduino.h>

namespace WIND_RS485_Utils {
    
    void setup();
    void readSensor_WindSpeed();
    void readSensor_WindDirection();
    void readSensor();
    void generateData();

    void checkSensorAddress();

    boolean modifySensorAddress(uint8_t Address1, uint8_t Address2);
    void changeSensorAddress();

}

#endif