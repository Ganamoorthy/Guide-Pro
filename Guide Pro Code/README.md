# Guide Pro PlatformIO project

This repository contains three independent ESP32 firmware targets. Select an
environment with PlatformIO and build or upload it:

```text
pio run -e guide_pro_final_working
pio run -e display_and_LEDs_Buzzer
pio run -e mic_sending_data
```

Upload the selected target with `pio run -e <environment> -t upload` and open
the serial monitor with `pio device monitor -b 115200`.

The board is configured as `esp32dev`. Change `board` in `platformio.ini` if
your hardware is a different ESP32 variant. Wi-Fi credentials and the stream
URL remain in the original sketches and should be moved to a private config
before sharing the project.
