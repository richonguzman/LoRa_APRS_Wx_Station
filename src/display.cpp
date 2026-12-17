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

#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <Wire.h>
#include "configuration.h"
#include "boards_pinout.h"
#include "display.h"

extern Configuration    Config;

Adafruit_SSD1306 display(128, 64, &Wire, OLED_RESET);

void displaySetup() {
    Wire.begin(OLED_SDA, OLED_SCL);

    if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println(F("SSD1306 allocation failed"));
        for(;;);
    }
    if (Config.display.turn180) {
        display.setRotation(2);
    }
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.ssd1306_command(SSD1306_SETCONTRAST);
    display.ssd1306_command(1);
    display.display();
    delay(1000);
}

void displayToggle(bool toggle) {
    if (toggle) {
        display.ssd1306_command(SSD1306_DISPLAYON);
    } else {
        display.ssd1306_command(SSD1306_DISPLAYOFF);
    }
}

void displayShow(const String& header, const String& line1, const String& line2, const String& line3, int wait) {
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(header);

    const String* const lines[] = {&line1, &line2, &line3};
    for (int i = 0; i < 3; i++) {
        display.setCursor(0, 8 + (8 * i));
        display.println(*lines[i]);
    }

    display.ssd1306_command(SSD1306_SETCONTRAST);
    display.ssd1306_command(1);
    display.display();
    delay(wait);
}

void displayShow(const String& header, const String& line1, const String& line2, const String& line3, const String& line4, const String& line5, const String& line6, int wait) {
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(2);
    display.setCursor(0, 0);
    display.println(header);
    display.setTextSize(1);

    const String* const lines[] = {&line1, &line2, &line3, &line4, &line5, &line6};
    for (int i = 0; i < 6; i++) {
        display.setCursor(0, 16 + (8 * i));
        display.println(*lines[i]);
    }
    display.ssd1306_command(SSD1306_SETCONTRAST);
    display.ssd1306_command(1);
    display.display();
    delay(wait);
}