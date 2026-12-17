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

/*_____________________________________________________________________________________

        ██╗      ██████╗ ██████╗  █████╗      █████╗ ██████╗ ██████╗ ███████╗         
        ██║     ██╔═══██╗██╔══██╗██╔══██╗    ██╔══██╗██╔══██╗██╔══██╗██╔════╝         
        ██║     ██║   ██║██████╔╝███████║    ███████║██████╔╝██████╔╝███████╗         
        ██║     ██║   ██║██╔══██╗██╔══██║    ██╔══██║██╔═══╝ ██╔══██╗╚════██║         
        ███████╗╚██████╔╝██║  ██║██║  ██║    ██║  ██║██║     ██║  ██║███████║         
        ╚══════╝ ╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝    ╚═╝  ╚═╝╚═╝     ╚═╝  ╚═╝╚══════╝         
                                                                              
    ██╗    ██╗██╗  ██╗    ███████╗████████╗ █████╗ ████████╗██╗ ██████╗ ███╗   ██╗
    ██║    ██║╚██╗██╔╝    ██╔════╝╚══██╔══╝██╔══██╗╚══██╔══╝██║██╔═══██╗████╗  ██║
    ██║ █╗ ██║ ╚███╔╝     ███████╗   ██║   ███████║   ██║   ██║██║   ██║██╔██╗ ██║
    ██║███╗██║ ██╔██╗     ╚════██║   ██║   ██╔══██║   ██║   ██║██║   ██║██║╚██╗██║
    ╚███╔███╔╝██╔╝ ██╗    ███████║   ██║   ██║  ██║   ██║   ██║╚██████╔╝██║ ╚████║
     ╚══╝╚══╝ ╚═╝  ╚═╝    ╚══════╝   ╚═╝   ╚═╝  ╚═╝   ╚═╝   ╚═╝ ╚═════╝ ╚═╝  ╚═══╝

                              Ricardo Guzman - CE2RXU 
                 https://github.com/richonguzman/LoRa_APRS_Tracker
                    (donations : http://paypal.me/richonguzman)
_____________________________________________________________________________________*/

#include <Arduino.h>
#include "wind_rs485_utils.h"
#include "boards_pinout.h"
#include "configuration.h"
#include "lora_utils.h"
#include "gps_utils.h"
#include "wx_utils.h"
#include "display.h"
#include "utils.h"


String          versionDate = "2024.09.20";
Configuration   Config;
HardwareSerial  rs485Serial(1);

String firstLine, secondLine, thirdLine, fourthLine, fifthLine, sixthLine, seventhLine;


void setup() {
    Serial.begin(115200);
    delay(4000);
    displaySetup();
    displayShow(" APRS LoRa", "", "      WX Station", "", ""," ", "  CE2RXU  " + versionDate, 4000);
    Serial.println("\nStarting Weather LoRa APRS Station\n");  

    Utils::pinDeclarations();
    Utils::checkSwitchesStates();

    Utils::getI2CAddresses();
    WX_Utils::setupSensors();
    LoRa_Utils::setup();
    GPS_Utils::generateBeacon();
}

void loop() {
    WX_Utils::loop();
    displayShow(firstLine, secondLine, thirdLine, fourthLine, fifthLine, sixthLine, seventhLine, 0);
}