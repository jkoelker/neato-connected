#include "neato_parsers.h"

#include "neato_connected.h"

namespace esphome {
namespace neato_connected {

namespace {

template<typename Entry, size_t N> const Entry *find_entry(std::string_view key, const Entry (&entries)[N]) {
  for (const auto &entry : entries) {
    if (entry.key == key) {
      return &entry;
    }
  }
  return nullptr;
}

bool parse_key_value_line(std::string_view line, std::string_view &key, std::string_view &value) {
  line = UartParser::trim(line);
  if (line.empty()) {
    return false;
  }
  return UartParser::parse_key_value(line, key, value);
}

struct CommandHandler {
  std::string_view command;
  void (NeatoParser::*handler)(std::string_view);
};

struct FloatEntry {
  std::string_view key;
  esphome::sensor::Sensor *NeatoConnectedComponent::*sensor;
};

struct BinaryEntry {
  std::string_view key;
  esphome::binary_sensor::BinarySensor *NeatoConnectedComponent::*sensor;
  std::string_view true_value;
};

struct TextEntry {
  std::string_view key;
  esphome::text_sensor::TextSensor *NeatoConnectedComponent::*sensor;
};

struct SwitchEntry {
  std::string_view key;
  esphome::switch_::Switch *NeatoConnectedComponent::*sw;
  std::string_view on_value;
};

}

void NeatoParser::handle_message_view_(std::string_view message) {
  if (this->component_ == nullptr) {
    return;
  }

  std::string_view line = UartParser::next_line(message);
  if (line.empty()) {
    return;
  }

  std::string_view command = UartParser::trim(line);
  if (command.empty()) {
    return;
  }

  static constexpr CommandHandler handlers[] = {
      {"GetErr", &NeatoParser::handle_get_err_view_},
      {"GetCharger", &NeatoParser::handle_get_charger_view_},
#if defined(NEATO_GEN3)
      {"GetWarranty", &NeatoParser::handle_get_warranty_view_},
#endif
      {"GetVersion", &NeatoParser::handle_get_version_view_},
#if defined(NEATO_GEN3)
      {"TestMode", &NeatoParser::handle_test_mode_view_},
#else
      {"SetSystemMode", &NeatoParser::handle_test_mode_view_},
#endif
#if defined(NEATO_GEN3)
      {"GetState", &NeatoParser::handle_get_state_view_},
#endif
      {"GetUserSettings", &NeatoParser::handle_get_user_settings_view_},
  };

  for (const auto &entry : handlers) {
    if (command == entry.command) {
      (this->*entry.handler)(message);
      return;
    }
  }

  if (UartParser::contains(command, "ARCHES Board")) {
    this->component_->publisher_.publish_text(this->component_->ui_state_, "Starting...");
  }
}

void NeatoParser::handle_get_err_view_(std::string_view message) {
  if (this->component_ == nullptr) {
    return;
  }

#if defined(NEATO_GEN3)
  std::string_view error_line = UartParser::trim(UartParser::next_line(message));
  std::string_view error_value = UartParser::trim(UartParser::next_line(message));
  std::string_view alert_line = UartParser::trim(UartParser::next_line(message));
  std::string_view alert_value = UartParser::trim(UartParser::next_line(message));
  UartParser::trim(UartParser::next_line(message));
  std::string_view usb_value = UartParser::trim(UartParser::next_line(message));

  if (error_line != "Error" || alert_line != "Alert") {
    return;
  }

  if (!error_value.empty()) {
    this->component_->publisher_.publish_text(this->component_->robot_error_, error_value);
  }
  if (!alert_value.empty()) {
    this->component_->publisher_.publish_text(this->component_->robot_alert_, alert_value);
  }
  if (!usb_value.empty()) {
    this->component_->publisher_.publish_binary(this->component_->usb_connected_,
                                                !UartParser::contains(usb_value, "NOT connected"));
  }
#else
  std::string_view error_value = UartParser::trim(UartParser::next_line(message));
  if (!error_value.empty()) {
    this->component_->publisher_.publish_text(this->component_->robot_error_, error_value);
  }
#endif

  if (!this->component_->initial_ready_) {
    this->component_->initial_ready_ = true;
    this->component_->set_timeout(this->component_->initial_poll_delay_ms_,
                                  [this]() { this->component_->transport_.request_all_data(); });
  }
}

void NeatoParser::handle_get_charger_view_(std::string_view message) {
  if (this->component_ == nullptr) {
    return;
  }

  static constexpr FloatEntry float_entries[] = {
      {"FuelPercent", &NeatoConnectedComponent::charger_fuel_percent_},
      {"BattTempCAvg", &NeatoConnectedComponent::charger_batt_temp_avg_},
      {"VBattV", &NeatoConnectedComponent::charger_vbatt_v_},
      {"VExtV", &NeatoConnectedComponent::charger_vext_v_},
      {"Charger_mAH", &NeatoConnectedComponent::charger_charger_mah_},
      {"Discharge_mAH", &NeatoConnectedComponent::charger_discharge_mah_},
  };
  static constexpr BinaryEntry binary_entries[] = {
      {"BatteryOverTemp", &NeatoConnectedComponent::charger_battery_over_temp_, "1"},
      {"ChargingActive", &NeatoConnectedComponent::charger_charging_active_, "1"},
      {"ChargingEnabled", &NeatoConnectedComponent::charger_charging_enabled_, "1"},
      {"ConfidentOnFuel", &NeatoConnectedComponent::charger_confident_on_fuel_, "1"},
      {"OnReservedFuel", &NeatoConnectedComponent::charger_on_reserved_fuel_, "1"},
      {"EmptyFuel", &NeatoConnectedComponent::charger_empty_fuel_, "1"},
      {"BatteryFailure", &NeatoConnectedComponent::charger_battery_failure_, "1"},
      {"ExtPwrPresent", &NeatoConnectedComponent::charger_ext_pwr_present_, "1"},
      {"ThermistorPresent", &NeatoConnectedComponent::charger_thermistor_present_, "1"},
  };

  UartParser::next_line(message);
  std::string_view line = UartParser::next_line(message);
  while (!line.empty()) {
    std::string_view key;
    std::string_view value;
    if (parse_key_value_line(line, key, value)) {
      if (const auto *entry = find_entry(key, float_entries)) {
        this->component_->publisher_.publish_sensor(this->component_->*(entry->sensor),
                                                    UartParser::parse_float(value));
      } else if (const auto *entry = find_entry(key, binary_entries)) {
        this->component_->publisher_.publish_binary(this->component_->*(entry->sensor),
                                                    value == entry->true_value);
      }
    }
    line = UartParser::next_line(message);
  }
}

void NeatoParser::handle_get_warranty_view_(std::string_view message) {
  if (this->component_ == nullptr) {
    return;
  }

#if defined(NEATO_GEN3)
  UartParser::next_line(message);
  std::string_view line = UartParser::next_line(message);
  while (!line.empty()) {
    std::string_view key;
    std::string_view value;
    if (parse_key_value_line(line, key, value) && key == "CumulativeBatteryCycles") {
      uint32_t cycles = UartParser::parse_hex(value);
      this->component_->publisher_.publish_sensor(this->component_->battery_cycles_,
                                                  static_cast<float>(cycles));
    }
    line = UartParser::next_line(message);
  }
#else
  (void) message;
#endif
}

void NeatoParser::handle_get_version_view_(std::string_view message) {
  if (this->component_ == nullptr) {
    return;
  }

  static constexpr TextEntry entries[] = {
      {"MainBoard Serial Number", &NeatoConnectedComponent::main_board_serial_},
      {"MainBoard Version", &NeatoConnectedComponent::main_board_version_},
      {"Serial Number", &NeatoConnectedComponent::robot_serial_},
      {"Model", &NeatoConnectedComponent::robot_model_},
      {"Time Local", &NeatoConnectedComponent::time_local_},
      {"Time UTC", &NeatoConnectedComponent::time_utc_},
  };

  std::string_view line = UartParser::next_line(message);
  while (!line.empty()) {
    std::string_view key;
    std::string_view value;
    if (parse_key_value_line(line, key, value)) {
      if (const auto *entry = find_entry(key, entries)) {
        this->component_->publisher_.publish_text(this->component_->*(entry->sensor), value);
      }
    }
    line = UartParser::next_line(message);
  }
}

void NeatoParser::handle_test_mode_view_(std::string_view message) {
  if (this->component_ == nullptr) {
    return;
  }

  std::string_view line = UartParser::trim(UartParser::next_line(message));
  if (line.empty()) {
    return;
  }

#if defined(NEATO_GEN3)
  if (UartParser::contains(line, ": On")) {
    this->component_->publisher_.publish_switch(this->component_->test_mode_switch_, true);
  } else if (UartParser::contains(line, ": Off")) {
    this->component_->publisher_.publish_switch(this->component_->test_mode_switch_, false);
  }
#else
  std::string_view status = UartParser::trim(UartParser::next_line(message));
  if (status == "No options specified") {
    this->component_->publisher_.publish_switch(this->component_->test_mode_switch_, true);
  } else if (status == "TestMode must be on to use this command.") {
    this->component_->publisher_.publish_switch(this->component_->test_mode_switch_, false);
  }
#endif
}

#if defined(NEATO_GEN3)
void NeatoParser::handle_get_state_view_(std::string_view message) {
  if (this->component_ == nullptr) {
    return;
  }

  this->component_->state_tracker_.handle_state_view(message, this->component_->ui_state_,
                                                     this->component_->robot_state_,
                                                     this->component_->last_cleaning_time_,
                                                     this->component_->last_cleaning_type_,
                                                     this->component_->last_cleaning_duration_);
}
#endif

void NeatoParser::handle_get_user_settings_view_(std::string_view message) {
  if (this->component_ == nullptr) {
    return;
  }

  static constexpr TextEntry text_entries[] = {
      {"Language", &NeatoConnectedComponent::language_},
  };
  static constexpr SwitchEntry switch_entries[] = {
      {"ClickSounds", &NeatoConnectedComponent::click_sounds_switch_, "ON"},
#if defined(NEATO_GEN3)
      {"LED", &NeatoConnectedComponent::led_switch_, "ON"},
#else
      {"StealthLED", &NeatoConnectedComponent::led_switch_, "ON"},
      {"LED", &NeatoConnectedComponent::led_switch_, "ON"},
#endif
      {"Wall Enable", &NeatoConnectedComponent::wall_enable_switch_, "ON"},
      {"Eco Mode", &NeatoConnectedComponent::eco_mode_switch_, "ON"},
      {"IntenseClean", &NeatoConnectedComponent::intense_clean_switch_, "ON"},
      {"WiFi", &NeatoConnectedComponent::wifi_on_off_switch_, "ON"},
      {"Melody Sounds", &NeatoConnectedComponent::melody_sounds_switch_, "ON"},
      {"Warning Sounds", &NeatoConnectedComponent::warning_sounds_switch_, "ON"},
      {"Bin Full Detect", &NeatoConnectedComponent::bin_full_detect_switch_, "ON"},
  };
#if defined(NEATO_GEN3)
  static constexpr FloatEntry float_entries[] = {
      {"Filter Change Time (seconds)", &NeatoConnectedComponent::filter_change_time_},
      {"Brush Change Time (seconds)", &NeatoConnectedComponent::brush_change_time_},
      {"Dirt Bin Alert Reminder Interval (minutes)", &NeatoConnectedComponent::dirt_bin_alert_reminder_},
  };
#endif

  std::string_view line = UartParser::next_line(message);
  while (!line.empty()) {
    line = UartParser::trim(line);

    if (line.empty()) {
      line = UartParser::next_line(message);
      continue;
    }

    if (static_cast<unsigned char>(line.front()) >= 0x80) {
      line = UartParser::next_line(message);
      continue;
    }

    std::string_view key;
    std::string_view value;
    if (UartParser::parse_key_value(line, key, value)) {
      if (const auto *entry = find_entry(key, text_entries)) {
        this->component_->publisher_.publish_text(this->component_->*(entry->sensor), value);
      } else if (const auto *entry = find_entry(key, switch_entries)) {
        this->component_->publisher_.publish_switch(this->component_->*(entry->sw),
                                                    value == entry->on_value);
#if defined(NEATO_GEN3)
      } else if (const auto *entry = find_entry(key, float_entries)) {
        this->component_->publisher_.publish_sensor(this->component_->*(entry->sensor),
                                                    UartParser::parse_float(value));
      }
#else
      }
#endif
    } else {
      static constexpr std::string_view runtime_prefix = "Current Dirt Bin Runtime is:";
      static constexpr std::string_view dust_prefix =
          "Number of Cleanings where Dust Bin was Full is:";
      if (UartParser::starts_with(line, runtime_prefix)) {
        std::string_view runtime = UartParser::after_prefix(line, runtime_prefix);
        if (!runtime.empty()) {
          this->component_->publisher_.publish_sensor(this->component_->current_dirt_bin_runtime_,
                                                      UartParser::parse_float(runtime));
        }
      } else if (UartParser::starts_with(line, dust_prefix)) {
        std::string_view count = UartParser::after_prefix(line, dust_prefix);
        if (!count.empty()) {
          this->component_->publisher_.publish_sensor(this->component_->number_dust_bin_full_,
                                                      UartParser::parse_float(count));
        }
      } else if (UartParser::contains(line, "Schedule is Enabled")) {
        this->component_->publisher_.publish_switch(this->component_->schedule_enabled_switch_, true);
      } else if (UartParser::contains(line, "Schedule is Disabled")) {
        this->component_->publisher_.publish_switch(this->component_->schedule_enabled_switch_, false);
      }
    }

    line = UartParser::next_line(message);
  }
}

}
}
