#include "neato_connected.h"

#include "neato_parsers.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "esphome/components/uart/uart.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome {
namespace neato_connected {

static const char *const TAG = "neato_connected";


void NeatoConnectedComponent::setup() {
  ESP_LOGD(TAG, "Starting Neato Connected component");

  this->transport_.set_component(this);
  this->transport_.set_uart_device(this);
  this->state_tracker_.set_publisher(&this->publisher_);
  this->state_tracker_.set_time(this->time_);

  this->buffer_.reserve(512);
  this->rx_chunk_.reserve(this->max_rx_bytes_per_loop_);
  this->uart_parser_.configure(this->rx_ring_capacity_);
  this->uart_parser_.reserve_message(this->buffer_.capacity());

  if (this->spot_width_number_ != nullptr) {
    this->spot_width_number_->publish_state(this->spot_width_cm_);
  }
  if (this->spot_height_number_ != nullptr) {
    this->spot_height_number_->publish_state(this->spot_height_cm_);
  }

  if (this->enable_polling_) {
    this->set_interval("state_poll", this->state_poll_interval_ms_, [this]() {
      this->transport_.request_errors();
#if defined(NEATO_GEN3)
      this->transport_.request_state();
#endif
    });

    this->set_interval("charger_poll", this->charger_poll_interval_ms_,
                       [this]() { this->transport_.request_charger(); });
  }
}

void NeatoConnectedComponent::loop() {
  int available = this->available();
  if (available <= 0) {
    this->transport_.flush_tx_queue();
    yield();
    return;
  }

  size_t to_read = std::min(static_cast<size_t>(available), this->max_rx_bytes_per_loop_);
  if (this->rx_chunk_.size() < to_read) {
    this->rx_chunk_.resize(to_read);
  }

  size_t bytes_read = 0;
  for (; bytes_read < to_read; bytes_read++) {
    int value = this->read();
    if (value < 0) {
      break;
    }
    this->rx_chunk_[bytes_read] = static_cast<uint8_t>(value);
  }

  if (bytes_read > 0) {
    this->transport_.note_rx();
    this->uart_parser_.ingest_bytes(this->rx_chunk_.data(), bytes_read);
  }

  size_t messages_processed = 0;
  const size_t max_messages = this->max_messages_per_loop_;
  while ((max_messages == 0 || messages_processed < max_messages) &&
         this->uart_parser_.next_message(this->buffer_)) {
    this->handle_message_view_(std::string_view(this->buffer_.data(), this->buffer_.size()));
    this->buffer_.clear();
    messages_processed++;
  }
}

void NeatoConnectedComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "Neato Connected");

#if defined(NEATO_GEN2)
  ESP_LOGCONFIG(TAG, "  Generation: gen2");
#elif defined(NEATO_GEN3)
  ESP_LOGCONFIG(TAG, "  Generation: gen3");
#endif

  ESP_LOGCONFIG(TAG, "  Polling enabled: %s", this->enable_polling_ ? "true" : "false");
  ESP_LOGCONFIG(TAG, "  State poll interval: %u ms", this->state_poll_interval_ms_);
  ESP_LOGCONFIG(TAG, "  Charger poll interval: %u ms", this->charger_poll_interval_ms_);
  ESP_LOGCONFIG(TAG, "  Max messages per loop: %u",
                static_cast<unsigned int>(this->max_messages_per_loop_));
}

void NeatoConnectedComponent::send_command(const std::string &command) {
  this->transport_.send_command(command);
}

void NeatoConnectedComponent::play_sound(int sound_id) {
  this->send_command("PlaySound SoundId " + std::to_string(sound_id));
}

#if defined(NEATO_GEN3)
void NeatoConnectedComponent::set_navigation_mode(const std::string &mode) {
  this->send_command("SetNavigationMode " + mode);
}
#endif

void NeatoConnectedComponent::clean(bool spot) {
#if defined(NEATO_GEN3)
  if (spot) {
    this->send_command("Clean Spot");
  } else {
    this->send_command("Clean");
  }
#else
  this->send_command(std::string("SetButton ") + (spot ? "spot" : "start"));
#endif
}

void NeatoConnectedComponent::clean_spot_area(float width, float height) {
  int w = static_cast<int>(width);
  int h = static_cast<int>(height);
  this->send_command("Clean Spot Width " + std::to_string(w) + " Height " + std::to_string(h));
}

void NeatoConnectedComponent::stop_cleaning() {
#if defined(NEATO_GEN3)
  this->send_command("Clean Stop");
#else
  this->send_command("SetButton start");
  this->set_timeout(1250, [this]() { this->send_command("SetButton soft"); });
#endif
}

void NeatoConnectedComponent::pause_cleaning() {
#if defined(NEATO_GEN3)
  uint32_t delay = this->transport_.command_delay_ms();
  this->send_command("Clean Stop");
  this->set_timeout(delay, [this]() { this->send_command("SetUIError setalert UI_ALERT_OLD_ERROR"); });
  this->set_timeout(delay * 2,
                    [this]() { this->send_command("SetUIError clearalert UI_ALERT_OLD_ERROR"); });
#else
  this->send_command("SetButton start");
#endif
}

void NeatoConnectedComponent::resume_cleaning() {
#if defined(NEATO_GEN3)
  bool spot = this->state_tracker_.should_resume_spot_cleaning();
  this->clean(spot);
#else
  this->send_command("SetButton start");
#endif
}

#if defined(NEATO_GEN2)
void NeatoConnectedComponent::send_to_start() {
  this->send_command("SetButton down");
  this->set_timeout(1250, [this]() { this->send_command("SetButton soft"); });
}
#endif

void NeatoConnectedComponent::locate_robot() {
#if defined(NEATO_GEN3)
  this->play_sound(20);
#else
  this->play_sound(2);
#endif
}

void NeatoConnectedComponent::request_errors() { this->transport_.request_errors(); }

void NeatoConnectedComponent::request_state() {
#if defined(NEATO_GEN3)
  this->transport_.request_state();
#endif
}

void NeatoConnectedComponent::request_charger() { this->transport_.request_charger(); }

void NeatoConnectedComponent::request_version() { this->transport_.request_version(); }

void NeatoConnectedComponent::request_user_settings() { this->transport_.request_user_settings(); }

void NeatoConnectedComponent::request_warranty() { this->transport_.request_warranty(); }

void NeatoConnectedComponent::request_test_mode() { this->transport_.request_test_mode(); }

void NeatoConnectedComponent::request_all_data() { this->transport_.request_all_data(); }

void NeatoConnectedComponent::set_user_setting(SwitchType type, bool enabled) {
  if (type == SwitchType::TEST_MODE) {
    this->transport_.send_command(std::string("TestMode ") + (enabled ? "On" : "Off"));
    this->set_timeout(this->test_mode_refresh_delay_ms_,
                      [this]() { this->transport_.request_test_mode(); });
    return;
  }

  struct SettingEntry {
    SwitchType type;
    std::string_view setting;
  };

  static constexpr SettingEntry settings[] = {
      {SwitchType::CLICK_SOUNDS, "ButtonClick"},
      {SwitchType::LED, "StealthLED"},
      {SwitchType::WALL_ENABLE, "WallEnable"},
      {SwitchType::ECO_MODE, "EcoMode"},
      {SwitchType::INTENSE_CLEAN, "IntenseClean"},
      {SwitchType::WIFI_ON_OFF, "WiFi"},
      {SwitchType::MELODY_SOUNDS, "Melodies"},
      {SwitchType::WARNING_SOUNDS, "Warnings"},
      {SwitchType::BIN_FULL_DETECT, "BinFullDetect"},
      {SwitchType::SCHEDULE_ENABLED, "Schedule"},
  };

  for (const auto &entry : settings) {
    if (entry.type == type) {
      this->transport_.send_user_setting(entry.setting, enabled, true);
      return;
    }
  }
}

void NeatoConnectedComponent::shutdown_robot() {
#if defined(NEATO_GEN3)
  uint32_t delay = this->transport_.command_delay_ms();
  this->publisher_.publish_text(this->ui_state_, "Shutting down...");
  this->send_command("TestMode On");
  this->set_timeout(delay, [this]() { this->send_command("SetSystemMode Shutdown"); });
#else
  this->publisher_.publish_text(this->ui_state_, "Shutting down...");
  this->send_command("TestMode On");
  this->set_timeout(1250, [this]() { this->send_command("SetSystemMode Shutdown"); });
#endif
}

void NeatoConnectedComponent::power_cycle_robot() {
#if defined(NEATO_GEN3)
  uint32_t delay = this->transport_.command_delay_ms();
  this->initial_ready_ = false;
  this->publisher_.publish_text(this->ui_state_, "Shutting down...");
  this->send_command("TestMode On");
  this->set_timeout(delay, [this]() { this->send_command("SetSystemMode PowerCycle"); });
#else
  this->initial_ready_ = false;
  this->publisher_.publish_text(this->ui_state_, "Shutting down...");
  this->send_command("TestMode On");
  this->set_timeout(1250, [this]() { this->send_command("SetSystemMode PowerCycle"); });
#endif
}

void NeatoConnectedComponent::handle_message_view_(std::string_view message) {
  if (this->parser_ == nullptr) {
    return;
  }

  this->parser_->handle_message_view_(message);
}

}
}
