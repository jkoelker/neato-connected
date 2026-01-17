#pragma once

#include <cstdint>

#include <string>
#include <string_view>

#include "esphome/components/sensor/sensor.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/time/real_time_clock.h"

#include "neato_publish.h"

namespace esphome {
namespace neato_connected {

class NeatoStateTracker {
 public:
  void set_time(time::RealTimeClock *time) { this->time_ = time; }
  void set_publisher(NeatoPublisher *publisher) { this->publisher_ = publisher; }

  void handle_state_view(std::string_view message, text_sensor::TextSensor *ui_state,
                         text_sensor::TextSensor *robot_state,
                         text_sensor::TextSensor *last_cleaning_time,
                         text_sensor::TextSensor *last_cleaning_type,
                         sensor::Sensor *last_cleaning_duration);

  bool should_resume_spot_cleaning() const;

 private:
  time::RealTimeClock *time_{nullptr};
  NeatoPublisher *publisher_{nullptr};
  uint64_t last_cleaning_start_ts_{0};
  std::string last_ui_state_{};
};

}
}
