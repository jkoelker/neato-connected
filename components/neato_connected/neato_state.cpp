#include "neato_state.h"

#include "esphome/core/time.h"

#include "uart_parser.h"

namespace esphome {
namespace neato_connected {

void NeatoStateTracker::handle_state_view(std::string_view message, text_sensor::TextSensor *ui_state,
                                          text_sensor::TextSensor *robot_state,
                                          text_sensor::TextSensor *last_cleaning_time,
                                          text_sensor::TextSensor *last_cleaning_type,
                                          sensor::Sensor *last_cleaning_duration) {
  std::string_view states_line = UartParser::next_line(message);
  if (states_line.empty()) {
    return;
  }

  size_t sep = states_line.find('\n');
  if (sep == std::string_view::npos) {
    return;
  }

  std::string_view ui_line = UartParser::trim(states_line.substr(0, sep));
  std::string_view robot_line = UartParser::trim(states_line.substr(sep + 1));

  static constexpr std::string_view prefix_ui = "Current UI State is: ";
  static constexpr std::string_view prefix_robot = "Current Robot State is: ";

  std::string ui_state_value;
  std::string_view ui_state_text = UartParser::after_prefix(ui_line, prefix_ui);
  if (!ui_state_text.empty()) {
    ui_state_value = std::string(UartParser::trim(ui_state_text));
    if (this->publisher_ != nullptr) {
      this->publisher_->publish_text(ui_state, ui_state_value);
    }
  }

  std::string_view robot_state_value = UartParser::after_prefix(robot_line, prefix_robot);
  if (!robot_state_value.empty() && this->publisher_ != nullptr) {
    this->publisher_->publish_text(robot_state, robot_state_value);
  }

  if (ui_state_value.empty()) {
    return;
  }

  const std::string previous_state = this->last_ui_state_;
  this->last_ui_state_ = ui_state_value;

  if (this->time_ == nullptr) {
    return;
  }

  bool old_spot = previous_state == "UIMGR_STATE_SPOTCLEANINGPAUSED" ||
                  previous_state == "UIMGR_STATE_SPOTCLEANINGRUNNING";
  bool new_spot = ui_state_value == "UIMGR_STATE_SPOTCLEANINGPAUSED" ||
                  ui_state_value == "UIMGR_STATE_SPOTCLEANINGRUNNING";
  bool old_house = previous_state == "UIMGR_STATE_HOUSECLEANINGPAUSED" ||
                   previous_state == "UIMGR_STATE_HOUSECLEANINGRUNNING";
  bool new_house = ui_state_value == "UIMGR_STATE_HOUSECLEANINGPAUSED" ||
                   ui_state_value == "UIMGR_STATE_HOUSECLEANINGRUNNING";

  const bool old_cleaning = old_spot || old_house;
  const bool new_cleaning = new_spot || new_house;

  ESPTime now = this->time_->now();
  if (!now.is_valid()) {
    return;
  }

  if (!old_spot && new_spot) {
    this->last_cleaning_start_ts_ = static_cast<uint64_t>(now.timestamp);
    if (this->publisher_ != nullptr) {
      this->publisher_->publish_text(last_cleaning_time, now.strftime("%Y-%m-%d %H:%M:%S"));
      this->publisher_->publish_text(last_cleaning_type, "SPOT");
    }
  } else if (!old_house && new_house) {
    this->last_cleaning_start_ts_ = static_cast<uint64_t>(now.timestamp);
    if (this->publisher_ != nullptr) {
      this->publisher_->publish_text(last_cleaning_time, now.strftime("%Y-%m-%d %H:%M:%S"));
      this->publisher_->publish_text(last_cleaning_type, "HOUSE");
    }
  } else if (old_cleaning && !new_cleaning && this->last_cleaning_start_ts_ > 0) {
    uint32_t duration_min = static_cast<uint32_t>((now.timestamp - this->last_cleaning_start_ts_) / 60);
    if (this->publisher_ != nullptr) {
      this->publisher_->publish_sensor(last_cleaning_duration, static_cast<float>(duration_min));
    }
  }
}

bool NeatoStateTracker::should_resume_spot_cleaning() const {
  return this->last_ui_state_ == "UIMGR_STATE_SPOTCLEANINGPAUSED";
}

}
}
