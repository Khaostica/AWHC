#pragma once

void setupAlerts(); // sets up the LED and buzzer pins, all off
void updateAlerts (float level); // green LED when normal; red LED and buzzer on a low reservoir or a fault (buzzer repeats every alert interval, 10 mins); call after each new reading