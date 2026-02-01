#pragma once

#include "esphome/core/component.h"
#include "esphome/core/gpio.h"

namespace esphome {
namespace wtn50x5 {

class WTN50X5Component : public Component {
 public:
  void set_data_pin(GPIOPin *pin) { this->data_pin_ = pin; }
  void set_clk_pin(GPIOPin *pin) { this->clk_pin_ = pin; }
  void set_busy_pin(GPIOPin *pin) { this->busy_pin_ = pin; }

  void setup() override;
  void dump_config() override;

  void play(uint8_t address);
  void stop();
  void set_volume(uint8_t level);
  void loop_play();

 protected:
  void send_command_(uint8_t data);
  void send_one_wire_(uint8_t data);
  void send_two_wire_(uint8_t data);
  void enforce_inter_command_gap_();

  GPIOPin *data_pin_{nullptr};
  GPIOPin *clk_pin_{nullptr};
  GPIOPin *busy_pin_{nullptr};

  uint32_t last_command_ms_{0};
};

}  // namespace wtn50x5
}  // namespace esphome
