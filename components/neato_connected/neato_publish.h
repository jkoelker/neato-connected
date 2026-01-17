#pragma once

#include <cmath>
#include <cstring>
#include <string>
#include <string_view>

#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/switch/switch.h"
#include "esphome/components/text_sensor/text_sensor.h"

namespace esphome {
namespace neato_connected {

class NeatoPublisher {
 public:
  void publish_text(text_sensor::TextSensor *sensor, std::string_view value) {
    if (sensor == nullptr) {
      return;
    }
    if (sensor->has_state()) {
      const auto &current = sensor->state;
      if (current.size() == value.size() && std::memcmp(current.data(), value.data(), value.size()) == 0) {
        return;
      }
    }
    sensor->publish_state(std::string(value));
  }

  void publish_binary(binary_sensor::BinarySensor *sensor, bool value) {
    if (sensor == nullptr) {
      return;
    }
    if (sensor->has_state() && sensor->state == value) {
      return;
    }
    sensor->publish_state(value);
  }

  void publish_sensor(sensor::Sensor *sensor, float value) {
    if (sensor == nullptr) {
      return;
    }
    if (!std::isnan(sensor->state) && sensor->state == value) {
      return;
    }
    sensor->publish_state(value);
  }

  void publish_switch(switch_::Switch *sw, bool value) {
    if (sw == nullptr) {
      return;
    }
    if (sw->has_state() && sw->state == value) {
      return;
    }
    sw->publish_state(value);
  }
};

}
}
