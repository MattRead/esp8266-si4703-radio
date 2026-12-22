#pragma once
#include "esphome.h"
#include <SparkFunSi4703.h>

class Si4703Radio : public PollingComponent {
 public:
  Si4703_Breakout radio;
  int reset_pin;
  int sdio_pin;
  int sclk_pin;

  TextSensor *rds_sensor = new TextSensor();
  int current_volume = 8;
  bool is_muted = false;

  Si4703Radio(int rst, int sdio, int sclk)
      : PollingComponent(5000), radio(rst, sdio, sclk), reset_pin(rst), sdio_pin(sdio), sclk_pin(sclk) {}

  void setup() override {
    radio.powerOn();
    radio.setVolume(current_volume);
  }

  void set_frequency(float freq_mhz) {
    // SparkFun library takes integer 10x MHz (e.g., 99.9 MHz -> 999)
    int channel = static_cast<int>(roundf(freq_mhz * 10.0f));
    radio.setChannel(channel);
  }

  void set_volume(int vol) {
    current_volume = constrain(vol, 0, 15);
    if (!is_muted) {
      radio.setVolume(current_volume);
    }
  }

  void set_mute(bool mute) {
    is_muted = mute;
    radio.setVolume(is_muted ? 0 : current_volume);
  }

  void update() override {
    char rds_buffer[10];
    // Reads RDS station name (PS) if available; times out quickly if no signal
    radio.readRDS(rds_buffer, 1000);
    if (rds_buffer[0] != '\0') {
      rds_sensor->publish_state(std::string(rds_buffer));
    }
  }
};
