#include "wtn50x5.h"
#include "esphome/core/helpers.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome {
namespace wtn50x5 {

static const char *const TAG = "wtn50x5";

static const uint8_t WTN5_CMD_STOP = 0xFE;
static const uint8_t WTN5_CMD_LOOP = 0xF2;
static const uint8_t WTN5_CMD_VOL_MIN = 0xE0;
static const uint8_t WTN5_CMD_VOL_MAX = 0xEF;

void WTN50X5Component::setup() {
  ESP_LOGCONFIG(TAG, "Setting up WTN50X5...");
  if (this->data_pin_ != nullptr) {
    this->data_pin_->setup();
    this->data_pin_->digital_write(true);
  }
  if (this->clk_pin_ != nullptr) {
    this->clk_pin_->setup();
    this->clk_pin_->digital_write(true);
  }
  if (this->busy_pin_ != nullptr) {
    this->busy_pin_->setup();
  }
}

void WTN50X5Component::dump_config() {
  ESP_LOGCONFIG(TAG, "WTN50X5:");
  LOG_PIN("  Data Pin: ", this->data_pin_);
  if (this->clk_pin_ != nullptr) {
    LOG_PIN("  CLK Pin: ", this->clk_pin_);
  } else {
    ESP_LOGCONFIG(TAG, "  Mode: 1-wire");
  }
  if (this->busy_pin_ != nullptr) {
    LOG_PIN("  BUSY Pin: ", this->busy_pin_);
  }
}

void WTN50X5Component::play(uint8_t address) { this->send_command_(address); }

void WTN50X5Component::stop() { this->send_command_(WTN5_CMD_STOP); }

void WTN50X5Component::set_volume(uint8_t level) {
  if (level > 15) level = 15;
  this->send_command_(WTN5_CMD_VOL_MIN + level);
}

void WTN50X5Component::loop_play() { this->send_command_(WTN5_CMD_LOOP); }

void WTN50X5Component::send_command_(uint8_t data) {
  if (this->data_pin_ == nullptr) {
    ESP_LOGW(TAG, "Data pin not set, ignoring command 0x%02X", data);
    return;
  }
  this->enforce_inter_command_gap_();
  if (this->clk_pin_ != nullptr) {
    this->send_two_wire_(data);
  } else {
    this->send_one_wire_(data);
  }
  this->last_command_ms_ = millis();
}

void WTN50X5Component::enforce_inter_command_gap_() {
  const uint32_t now = millis();
  const uint32_t elapsed = now - this->last_command_ms_;
  if (elapsed < 10) {
    delay(10 - elapsed);
  }
}

void WTN50X5Component::send_one_wire_(uint8_t data) {
  this->data_pin_->digital_write(false);
  delay(5);
  for (uint8_t i = 0; i < 8; i++) {
    const bool bit = data & 0x01;
    this->data_pin_->digital_write(true);
    delayMicroseconds(bit ? 600 : 200);
    this->data_pin_->digital_write(false);
    delayMicroseconds(bit ? 200 : 600);
    data >>= 1;
  }
  this->data_pin_->digital_write(true);
  delayMicroseconds(300);
}

void WTN50X5Component::send_two_wire_(uint8_t data) {
  this->clk_pin_->digital_write(true);
  this->data_pin_->digital_write(true);
  this->clk_pin_->digital_write(false);
  delay(5);
  for (uint8_t i = 0; i < 8; i++) {
    const bool bit = data & 0x01;
    this->clk_pin_->digital_write(false);
    this->data_pin_->digital_write(bit);
    delayMicroseconds(300);
    this->clk_pin_->digital_write(true);
    delayMicroseconds(300);
    data >>= 1;
  }
  this->data_pin_->digital_write(true);
  this->clk_pin_->digital_write(true);
  delayMicroseconds(300);
}

}  // namespace wtn50x5
}  // namespace esphome
