#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <WebServer.h>
#include <driver/i2s.h>
#include "secrets.h"

// Wi-Fi credentials
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

// Server configuration
#define SERVER_PORT 12345
#define WEB_SERVER_PORT 5000

// I2S configuration for INMP441 microphone
#define I2S_DATA_IN_PIN 2
#define I2S_CLOCK_PIN 12
#define I2S_WS_PIN 4
#define SAMPLE_RATE 48000
#define I2S_BUF_SIZE 1024
int16_t audioBuffer[I2S_BUF_SIZE];

// OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// LED and Buzzer Pin Configuration
#define GREEN_LED 32
#define ORANGE_LED 33
#define RED_LED 25
#define BUZZER_PIN 26

// Timer Configuration
unsigned long totalTimeSeconds = 0;
unsigned long countdownSeconds = 0;
unsigned long startTime;
unsigned long lastCountdownUpdate = 0;
bool countdownActive = false;

// Blink timing variables
unsigned long lastBlinkTimeGreen = 0;
unsigned long lastBlinkTimeOrange = 0;
unsigned long lastBlinkTimeRed = 0;
bool greenState = LOW, orangeState = LOW, redState = LOW;

// Wi-Fi server and web server
WiFiServer server(SERVER_PORT);
WebServer webServer(WEB_SERVER_PORT);

// Task Handles
TaskHandle_t AudioTaskHandle;
TaskHandle_t CountdownTaskHandle;

void i2sInstall() {
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 16,
        .dma_buf_len = I2S_BUF_SIZE
    };

    i2s_pin_config_t pin_config = {
        .bck_io_num = I2S_CLOCK_PIN,
        .ws_io_num = I2S_WS_PIN,
        .data_out_num = I2S_PIN_NO_CHANGE,
        .data_in_num = I2S_DATA_IN_PIN
    };

    i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    i2s_set_pin(I2S_NUM_0, &pin_config);
    Serial.println("I2S Initialized");
}

void handleSetTime() {
    Serial.println("Received /set-time request");

    if (webServer.hasArg("seconds")) {
        int seconds = webServer.arg("seconds").toInt();
        if (seconds > 0) {
            totalTimeSeconds = seconds;
            countdownSeconds = totalTimeSeconds;
            startTime = millis();
            lastCountdownUpdate = millis();
            countdownActive = true;
            
            Serial.println("Countdown started with " + String(seconds) + " seconds");
            webServer.send(200, "application/json", "{\"status\":\"success\",\"message\":\"Timer started\",\"seconds\":" + String(seconds) + "}");
            return;
        }
    }

    Serial.println("Seconds parameter missing or invalid");
    webServer.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Missing or invalid seconds parameter\"}");
}

void handleStopTimer() {
    countdownActive = false;
    countdownSeconds = 0;
    totalTimeSeconds = 0;
    Serial.println("Timer stopped by user");
    webServer.send(200, "application/json", "{\"status\":\"success\",\"message\":\"Timer stopped\"}");
}

void handleStatus() {
    String status = countdownActive ? "active" : "inactive";
    String response = "{\"status\":\"" + status + "\",\"remainingSeconds\":" + String(countdownSeconds) + ",\"totalSeconds\":" + String(totalTimeSeconds) + "}";
    webServer.send(200, "application/json", response);
}

void updateDisplayCountdown() {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);
    
    if (countdownActive && countdownSeconds > 0) {
        display.println("Countdown Timer");
        display.setCursor(0, 20);
        display.setTextSize(2);
        
        unsigned long minutes = countdownSeconds / 60;
        unsigned long seconds = countdownSeconds % 60;
        display.print("Time: ");
        display.print(minutes);
        display.print(":");
        if (seconds < 10) {
            display.print("0");
        }
        display.println(seconds);
    } else if (totalTimeSeconds == 0) {
        display.setTextSize(2);
        display.setCursor(0, 10);
        display.println("Waiting...");
        display.setCursor(0, 30);
        display.setTextSize(1);
        display.println("Set time via app");
    } else {
        display.setTextSize(2);
        display.setCursor(0, 20);
        display.println("Time Over");
    }
    display.display();
}

void AudioTask(void *parameter) {
    WiFiClient client;
    size_t bytesRead;

    while (true) {
        if (!countdownActive) {
            delay(10);
            continue;
        }

        if (!client.connected()) {
            client = server.available();
            if (client) {
                Serial.println("🎤 New client connected for audio stream");

                // Send audio for the duration of countdown
                unsigned long startMillis = millis();
                while (millis() - startMillis < totalTimeSeconds * 1000) {
                    if (!client.connected()) break;

                    i2s_read(I2S_NUM_0, audioBuffer, sizeof(audioBuffer), &bytesRead, portMAX_DELAY);
                    if (bytesRead > 0) {
                        client.write((const uint8_t *)audioBuffer, bytesRead);
                    }
                }

                Serial.println("✅ Audio transmission complete. Closing connection.");
                client.stop(); // 🔥 This triggers Dart’s onDone()
                countdownActive = false;  // Optionally stop countdown
            }
        }

        delay(100); // Prevent tight looping
    }
}


void CountdownTask(void *parameter) {
    while (true) {
        webServer.handleClient();
        
        if (countdownActive && millis() - lastCountdownUpdate >= 1000) {
            if (countdownSeconds > 0) {
                countdownSeconds--;
                lastCountdownUpdate = millis();
            } else {
                countdownActive = false;
            }
        }

        updateDisplayCountdown();

        if (countdownActive && countdownSeconds > 0) {
            if (countdownSeconds <= 20 && countdownSeconds > 10) {
                if (millis() - lastBlinkTimeGreen >= 750) {
                    greenState = !greenState;
                    digitalWrite(GREEN_LED, greenState);
                    lastBlinkTimeGreen = millis();
                }
                digitalWrite(ORANGE_LED, LOW);
                digitalWrite(RED_LED, LOW);
                noTone(BUZZER_PIN);
            } else if (countdownSeconds <= 10 && countdownSeconds > 5) {
                digitalWrite(GREEN_LED, HIGH);
                if (millis() - lastBlinkTimeOrange >= 500) {
                    orangeState = !orangeState;
                    digitalWrite(ORANGE_LED, orangeState);
                    lastBlinkTimeOrange = millis();
                }
                digitalWrite(RED_LED, LOW);
                noTone(BUZZER_PIN);
            } else if (countdownSeconds <= 5) {
                digitalWrite(GREEN_LED, HIGH);
                digitalWrite(ORANGE_LED, HIGH);
                if (millis() - lastBlinkTimeRed >= 250) {
                    redState = !redState;
                    digitalWrite(RED_LED, redState);
                    lastBlinkTimeRed = millis();
                }
                tone(BUZZER_PIN, 1000);
            } else {
                digitalWrite(GREEN_LED, LOW);
                digitalWrite(ORANGE_LED, LOW);
                digitalWrite(RED_LED, LOW);
                noTone(BUZZER_PIN);
            }
        } else {
            digitalWrite(GREEN_LED, LOW);
            digitalWrite(ORANGE_LED, LOW);
            digitalWrite(RED_LED, LOW);
            noTone(BUZZER_PIN);
        }
        
        delay(100);
    }
}

void setup() {
   Serial.begin(115200);

    // Connect to Wi-Fi network (STA mode)
    WiFi.begin(SSID, PASSWORD);
    Serial.println("Connecting to Wi-Fi...");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("");
    Serial.println("Wi-Fi connected.");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    // Start the audio server
    server.begin();
    Serial.println("Audio server is ready to accept connections on port " + String(SERVER_PORT));

    // Setup web server
    webServer.on("/set-time", HTTP_GET, handleSetTime);
    webServer.on("/stop-timer", HTTP_GET, handleStopTimer);
    webServer.on("/status", HTTP_GET, handleStatus);
    webServer.begin();
    Serial.println("Web server started on port " + String(WEB_SERVER_PORT));
    // Initialize I2S
    i2sInstall();

    // Initialize OLED
    Wire.begin(18, 5);
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED initialization failed!");
        while (true);
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 0);
    display.println("Device Starting...");
    display.display();
    delay(3000);

    // Initialize LEDs and Buzzer
    pinMode(GREEN_LED, OUTPUT);
    pinMode(ORANGE_LED, OUTPUT);
    pinMode(RED_LED, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(ORANGE_LED, LOW);
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER_PIN);

    updateDisplayCountdown();

    // Start tasks
    xTaskCreatePinnedToCore(AudioTask, "AudioTask", 4096, NULL, 1, &AudioTaskHandle, 0);
    xTaskCreatePinnedToCore(CountdownTask, "CountdownTask", 4096, NULL, 1, &CountdownTaskHandle, 1);
}

void loop() {
    // Main loop is idle since tasks handle everything
}