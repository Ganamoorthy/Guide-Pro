// Select one of the original Arduino sketches according to the PlatformIO
// environment being built.
#if defined(GUIDE_PRO_FINAL_WORKING)
  #include <Wire.h>
  #include <Adafruit_GFX.h>
  #include <Adafruit_SSD1306.h>
  #include <WiFi.h>
  #include <WebServer.h>
  #include <driver/i2s.h>
  #include "../guide_pro_final_working/guide_pro_final_working.ino"
#elif defined(DISPLAY_AND_LEDS_BUZZER)
  #include <Wire.h>
  #include <Adafruit_GFX.h>
  #include <Adafruit_SSD1306.h>
  #include "../display_and_LEDs_Buzzer/display_and_LEDs_Buzzer.ino"
#elif defined(MIC_SENDING_DATA)
  #include <WiFi.h>
  #include <HTTPClient.h>
  #include <driver/i2s.h>
  #include <minimp3.h>
  #include "../mic_sending_data/mic_sending_data.ino"
#else
  #error "Select a Guide Pro PlatformIO environment in platformio.ini"
#endif
