#pragma once

#include "esphome/core/automation.h"
#include "wtn50x5.h"

namespace esphome {
namespace wtn50x5 {

template<typename... Ts> class WTN50X5PlayAction : public Action<Ts...> {
 public:
  explicit WTN50X5PlayAction(WTN50X5Component *parent) : parent_(parent) {}
  TEMPLATABLE_VALUE(uint8_t, address)
  void play(const Ts &...x) override { this->parent_->play(this->address_.value(x...)); }

 protected:
  WTN50X5Component *parent_;
};

template<typename... Ts> class WTN50X5StopAction : public Action<Ts...> {
 public:
  explicit WTN50X5StopAction(WTN50X5Component *parent) : parent_(parent) {}
  void play(const Ts &...x) override { this->parent_->stop(); }

 protected:
  WTN50X5Component *parent_;
};

template<typename... Ts> class WTN50X5SetVolumeAction : public Action<Ts...> {
 public:
  explicit WTN50X5SetVolumeAction(WTN50X5Component *parent) : parent_(parent) {}
  TEMPLATABLE_VALUE(uint8_t, level)
  void play(const Ts &...x) override { this->parent_->set_volume(this->level_.value(x...)); }

 protected:
  WTN50X5Component *parent_;
};

template<typename... Ts> class WTN50X5LoopAction : public Action<Ts...> {
 public:
  explicit WTN50X5LoopAction(WTN50X5Component *parent) : parent_(parent) {}
  void play(const Ts &...x) override { this->parent_->loop_play(); }

 protected:
  WTN50X5Component *parent_;
};

}  // namespace wtn50x5
}  // namespace esphome
