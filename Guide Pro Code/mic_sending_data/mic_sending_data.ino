#include <WiFi.h>
#include <HTTPClient.h>
#include <driver/i2s.h>
#include "minimp3.h"  // Lightweight MP3 decoder library
#include "secrets.h"


#define I2S_DOUT     15
#define I2S_BCLK     13
#define I2S_LRC      16

#define BUFFER_SIZE 4096
uint8_t mp3_buffer[BUFFER_SIZE];
int16_t pcm_buffer[BUFFER_SIZE];

// MP3 decoder instance
mp3dec_t mp3d;
mp3dec_frame_info_t info;

// WiFi credentials
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const char* stream_url = "http://vis.media-ice.musicradio.com/CapitalMP3";

void setup_i2s() {
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = 44100,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = 64,
    .use_apll = false,
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };
  
  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_BCLK,
    .ws_io_num = I2S_LRC,
    .data_out_num = I2S_DOUT,
    .data_in_num = I2S_PIN_NO_CHANGE
  };
  
  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);
}

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Internet Radio");
  
  // Initialize WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to WiFi");
  
  // Initialize I2S
  setup_i2s();
  
  // Initialize MP3 decoder
  mp3dec_init(&mp3d);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(stream_url);
    int httpCode = http.GET();
    
    if (httpCode == HTTP_CODE_OK) {
      WiFiClient* stream = http.getStreamPtr();
      
      while (stream->available()) {
        // Read MP3 data into buffer
        size_t bytes_read = stream->readBytes(mp3_buffer, BUFFER_SIZE);
         Serial.println(bytes_read);
        if (bytes_read > 0) {
          // Decode MP3 frames
          int samples = mp3dec_decode_frame(&mp3d, mp3_buffer, bytes_read, pcm_buffer, &info);
          
          if (samples > 0) {
            // Write decoded PCM data to I2S
            size_t bytes_written = 0;
            i2s_write(I2S_NUM_0, pcm_buffer, samples * info.channels * sizeof(int16_t), &bytes_written, portMAX_DELAY);
          }
        }
      }
      
      http.end();
    } else {
      Serial.printf("HTTP GET failed, error: %s\n", http.errorToString(httpCode).c_str());
      http.end();
      delay(5000);  // Wait before retrying
    }
  }
}
