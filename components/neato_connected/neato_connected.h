#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/number/number.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/switch/switch.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/time/real_time_clock.h"
#include "esphome/components/uart/uart.h"
#include "esphome/core/component.h"

#include "uart_parser.h"
#include "neato_transport.h"
#include "neato_publish.h"
#include "neato_state.h"
#include "neato_types.h"

namespace esphome {
namespace neato_connected {

class NeatoParser;

class NeatoConnectedComponent : public Component, public uart::UARTDevice {
  friend class NeatoTransport;
  friend class NeatoParser;

 public:
  void set_parser(NeatoParser *parser) { this->parser_ = parser; }
  void set_time(time::RealTimeClock *time) {
    this->time_ = time;
    this->state_tracker_.set_time(time);
  }
  void set_enable_polling(bool enabled) { this->enable_polling_ = enabled; }
  void set_state_poll_interval(uint32_t interval) { this->state_poll_interval_ms_ = interval; }
  void set_charger_poll_interval(uint32_t interval) { this->charger_poll_interval_ms_ = interval; }
  void set_initial_poll_delay(uint32_t delay) { this->initial_poll_delay_ms_ = delay; }
  void set_request_delay(uint32_t delay) { this->transport_.set_request_delay(delay); }
  void set_command_delay(uint32_t delay) { this->transport_.set_command_delay(delay); }
  void set_user_settings_refresh_delay(uint32_t delay) { this->transport_.set_user_settings_refresh_delay(delay); }
  void set_test_mode_refresh_delay(uint32_t delay) { this->test_mode_refresh_delay_ms_ = delay; }
  void set_max_messages_per_loop(size_t value) { this->max_messages_per_loop_ = value; }
  void set_spot_width_default(float value) { this->spot_width_cm_ = value; }
  void set_spot_height_default(float value) { this->spot_height_cm_ = value; }

  void set_spot_width_number(number::Number *number) { this->spot_width_number_ = number; }
  void set_spot_height_number(number::Number *number) { this->spot_height_number_ = number; }

  void set_test_mode_switch(switch_::Switch *sw) { this->test_mode_switch_ = sw; }
  void set_click_sounds_switch(switch_::Switch *sw) { this->click_sounds_switch_ = sw; }
  void set_led_switch(switch_::Switch *sw) { this->led_switch_ = sw; }
  void set_wall_enable_switch(switch_::Switch *sw) { this->wall_enable_switch_ = sw; }
  void set_eco_mode_switch(switch_::Switch *sw) { this->eco_mode_switch_ = sw; }
  void set_intense_clean_switch(switch_::Switch *sw) { this->intense_clean_switch_ = sw; }
  void set_wifi_on_off_switch(switch_::Switch *sw) { this->wifi_on_off_switch_ = sw; }
  void set_melody_sounds_switch(switch_::Switch *sw) { this->melody_sounds_switch_ = sw; }
  void set_warning_sounds_switch(switch_::Switch *sw) { this->warning_sounds_switch_ = sw; }
  void set_bin_full_detect_switch(switch_::Switch *sw) { this->bin_full_detect_switch_ = sw; }
  void set_schedule_enabled_switch(switch_::Switch *sw) { this->schedule_enabled_switch_ = sw; }

  void set_charger_fuel_percent(sensor::Sensor *sensor) { this->charger_fuel_percent_ = sensor; }
  void set_charger_batt_temp_avg(sensor::Sensor *sensor) { this->charger_batt_temp_avg_ = sensor; }
  void set_charger_vbatt_v(sensor::Sensor *sensor) { this->charger_vbatt_v_ = sensor; }
  void set_charger_vext_v(sensor::Sensor *sensor) { this->charger_vext_v_ = sensor; }
  void set_charger_charger_mah(sensor::Sensor *sensor) { this->charger_charger_mah_ = sensor; }
  void set_charger_discharge_mah(sensor::Sensor *sensor) { this->charger_discharge_mah_ = sensor; }
  void set_filter_change_time(sensor::Sensor *sensor) { this->filter_change_time_ = sensor; }
  void set_brush_change_time(sensor::Sensor *sensor) { this->brush_change_time_ = sensor; }
  void set_dirt_bin_alert_reminder(sensor::Sensor *sensor) { this->dirt_bin_alert_reminder_ = sensor; }
  void set_current_dirt_bin_runtime(sensor::Sensor *sensor) { this->current_dirt_bin_runtime_ = sensor; }
  void set_number_dust_bin_full(sensor::Sensor *sensor) { this->number_dust_bin_full_ = sensor; }
  void set_battery_cycles(sensor::Sensor *sensor) { this->battery_cycles_ = sensor; }
  void set_last_cleaning_duration(sensor::Sensor *sensor) { this->last_cleaning_duration_ = sensor; }

  void set_last_cleaning_time(text_sensor::TextSensor *sensor) { this->last_cleaning_time_ = sensor; }
  void set_last_cleaning_type(text_sensor::TextSensor *sensor) { this->last_cleaning_type_ = sensor; }
  void set_robot_error(text_sensor::TextSensor *sensor) { this->robot_error_ = sensor; }
  void set_robot_alert(text_sensor::TextSensor *sensor) { this->robot_alert_ = sensor; }
  void set_main_board_serial(text_sensor::TextSensor *sensor) { this->main_board_serial_ = sensor; }
  void set_main_board_version(text_sensor::TextSensor *sensor) { this->main_board_version_ = sensor; }
  void set_robot_serial(text_sensor::TextSensor *sensor) { this->robot_serial_ = sensor; }
  void set_robot_model(text_sensor::TextSensor *sensor) { this->robot_model_ = sensor; }
  void set_time_local(text_sensor::TextSensor *sensor) { this->time_local_ = sensor; }
  void set_time_utc(text_sensor::TextSensor *sensor) { this->time_utc_ = sensor; }
  void set_ui_state(text_sensor::TextSensor *sensor) { this->ui_state_ = sensor; }
  void set_robot_state(text_sensor::TextSensor *sensor) { this->robot_state_ = sensor; }
  void set_language(text_sensor::TextSensor *sensor) { this->language_ = sensor; }

  void set_usb_connected(binary_sensor::BinarySensor *sensor) { this->usb_connected_ = sensor; }
  void set_charger_battery_over_temp(binary_sensor::BinarySensor *sensor) { this->charger_battery_over_temp_ = sensor; }
  void set_charger_charging_active(binary_sensor::BinarySensor *sensor) { this->charger_charging_active_ = sensor; }
  void set_charger_charging_enabled(binary_sensor::BinarySensor *sensor) { this->charger_charging_enabled_ = sensor; }
  void set_charger_confident_on_fuel(binary_sensor::BinarySensor *sensor) { this->charger_confident_on_fuel_ = sensor; }
  void set_charger_on_reserved_fuel(binary_sensor::BinarySensor *sensor) { this->charger_on_reserved_fuel_ = sensor; }
  void set_charger_empty_fuel(binary_sensor::BinarySensor *sensor) { this->charger_empty_fuel_ = sensor; }
  void set_charger_battery_failure(binary_sensor::BinarySensor *sensor) { this->charger_battery_failure_ = sensor; }
  void set_charger_ext_pwr_present(binary_sensor::BinarySensor *sensor) { this->charger_ext_pwr_present_ = sensor; }
  void set_charger_thermistor_present(binary_sensor::BinarySensor *sensor) { this->charger_thermistor_present_ = sensor; }

  void setup() override;
  void loop() override;
  void dump_config() override;

  void send_command(const std::string &command);
  void play_sound(int sound_id);
#if defined(NEATO_GEN3)
  void set_navigation_mode(const std::string &mode);
#endif
  void clean(bool spot);
  void clean_spot_area(float width, float height);
  void stop_cleaning();
  void pause_cleaning();
  void resume_cleaning();
#if defined(NEATO_GEN2)
  void send_to_start();
#endif
  void locate_robot();

  void request_errors();
  void request_state();
  void request_charger();
  void request_version();
  void request_user_settings();
  void request_warranty();
  void request_test_mode();
  void request_all_data();

  void set_user_setting(SwitchType type, bool enabled);

  void shutdown_robot();
  void power_cycle_robot();

  void set_spot_width_value(float value) { this->spot_width_cm_ = value; }
  void set_spot_height_value(float value) { this->spot_height_cm_ = value; }
  float get_spot_width_value() const { return this->spot_width_cm_; }
  float get_spot_height_value() const { return this->spot_height_cm_; }

 protected:
  void handle_message_view_(std::string_view message);


  NeatoParser *get_parser() const { return this->parser_; }

  NeatoParser *parser_{nullptr};
  time::RealTimeClock *time_{nullptr};
  bool enable_polling_{true};
  uint32_t state_poll_interval_ms_{2000};
  uint32_t charger_poll_interval_ms_{120000};
  uint32_t initial_poll_delay_ms_{5000};
  uint32_t test_mode_refresh_delay_ms_{500};
  size_t max_messages_per_loop_{4};
  size_t max_rx_bytes_per_loop_{512};
  size_t rx_ring_capacity_{4096};
  bool initial_ready_{false};
  std::string buffer_{};
  std::vector<uint8_t> rx_chunk_{};
  UartParser uart_parser_{};
  NeatoTransport transport_{};
  NeatoPublisher publisher_{};
  NeatoStateTracker state_tracker_{};

  float spot_width_cm_{200.0f};
  float spot_height_cm_{200.0f};

  number::Number *spot_width_number_{nullptr};
  number::Number *spot_height_number_{nullptr};

  switch_::Switch *test_mode_switch_{nullptr};
  switch_::Switch *click_sounds_switch_{nullptr};
  switch_::Switch *led_switch_{nullptr};
  switch_::Switch *wall_enable_switch_{nullptr};
  switch_::Switch *eco_mode_switch_{nullptr};
  switch_::Switch *intense_clean_switch_{nullptr};
  switch_::Switch *wifi_on_off_switch_{nullptr};
  switch_::Switch *melody_sounds_switch_{nullptr};
  switch_::Switch *warning_sounds_switch_{nullptr};
  switch_::Switch *bin_full_detect_switch_{nullptr};
  switch_::Switch *schedule_enabled_switch_{nullptr};

  sensor::Sensor *charger_fuel_percent_{nullptr};
  sensor::Sensor *charger_batt_temp_avg_{nullptr};
  sensor::Sensor *charger_vbatt_v_{nullptr};
  sensor::Sensor *charger_vext_v_{nullptr};
  sensor::Sensor *charger_charger_mah_{nullptr};
  sensor::Sensor *charger_discharge_mah_{nullptr};
  sensor::Sensor *filter_change_time_{nullptr};
  sensor::Sensor *brush_change_time_{nullptr};
  sensor::Sensor *dirt_bin_alert_reminder_{nullptr};
  sensor::Sensor *current_dirt_bin_runtime_{nullptr};
  sensor::Sensor *number_dust_bin_full_{nullptr};
  sensor::Sensor *battery_cycles_{nullptr};
  sensor::Sensor *last_cleaning_duration_{nullptr};

  text_sensor::TextSensor *last_cleaning_time_{nullptr};
  text_sensor::TextSensor *last_cleaning_type_{nullptr};
  text_sensor::TextSensor *robot_error_{nullptr};
  text_sensor::TextSensor *robot_alert_{nullptr};
  text_sensor::TextSensor *main_board_serial_{nullptr};
  text_sensor::TextSensor *main_board_version_{nullptr};
  text_sensor::TextSensor *robot_serial_{nullptr};
  text_sensor::TextSensor *robot_model_{nullptr};
  text_sensor::TextSensor *time_local_{nullptr};
  text_sensor::TextSensor *time_utc_{nullptr};
  text_sensor::TextSensor *ui_state_{nullptr};
  text_sensor::TextSensor *robot_state_{nullptr};
  text_sensor::TextSensor *language_{nullptr};

  binary_sensor::BinarySensor *usb_connected_{nullptr};
  binary_sensor::BinarySensor *charger_battery_over_temp_{nullptr};
  binary_sensor::BinarySensor *charger_charging_active_{nullptr};
  binary_sensor::BinarySensor *charger_charging_enabled_{nullptr};
  binary_sensor::BinarySensor *charger_confident_on_fuel_{nullptr};
  binary_sensor::BinarySensor *charger_on_reserved_fuel_{nullptr};
  binary_sensor::BinarySensor *charger_empty_fuel_{nullptr};
  binary_sensor::BinarySensor *charger_battery_failure_{nullptr};
  binary_sensor::BinarySensor *charger_ext_pwr_present_{nullptr};
  binary_sensor::BinarySensor *charger_thermistor_present_{nullptr};
};

}  // namespace neato_connected
}  // namespace esphome

#include "neato_actions.h"
