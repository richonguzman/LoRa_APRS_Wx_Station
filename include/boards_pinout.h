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

#ifndef PINS_CONFIG_H_
#define PINS_CONFIG_H_

#undef OLED_SDA
#undef OLED_SCL
#undef OLED_RST

#define OLED_SDA                21
#define OLED_SCL                22
#define OLED_RESET              -1

#define LedPin                  25
#define windInfoAddrSwitchPin   13
#define windChangeAddrSwitchPin 14

// LoRA SX1278
#define RADIO_SCLK_PIN          5
#define RADIO_MISO_PIN          19
#define RADIO_MOSI_PIN          27
#define RADIO_CS_PIN            18
#define RADIO_RST_PIN           14
#define RADIO_BUSY_PIN          26

// RS485 to TTL
#define RS485_RXD               34  // UART1 RXD pin
#define RS485_TXD               4   // UART1 TXD pin

// RAIN
#define rainSwitchPin           15

#endif

// ***** Connections ******
/*  BH1750 / GY-302     ESP32/LoRa32 v1.6/v2.1

    VCC                 3.3V
    GND                 GND
    SDA                 io_21
    SCL                 io_22
    ADDR                ---

*/

/*  BME280 uses the same I2C pinouts as BH1750 */

/*  RS485 to TTLWind Direction Sensor

    ESP32       RS485/TTL   |   RS485/TTL   RS485-Wind/DirectionSensor
    3.3V        VCC         |   ---         Brown (to 10-30 VDC external supply) 
    34          RXD         |   A+          Yellow
    4           TXD         |   B-          Blue
    GND         GND         |   GND         Black

*/