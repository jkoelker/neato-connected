#include "neato_transport.h"

#include "neato_connected.h"

#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome {
namespace neato_connected {

static const char *const TAG = "neato_connected";

void NeatoTransport::note_rx() { this->last_rx_ms_ = millis(); }

void NeatoTransport::send_command(const std::string &command) {
  if (command.empty()) {
    return;
  }
  if (this->tx_queue_.size() >= this->max_tx_queue_) {
    ESP_LOGW(TAG, "TX queue full, dropping command");
    return;
  }
  std::string payload = command;
  if (payload.back() != '\n') {
    payload += "\n";
  }
  this->tx_queue_.push_back(std::move(payload));
}

void NeatoTransport::flush_tx_queue() {
  if (this->tx_queue_.empty()) {
    return;
  }
  if (this->uart_device_ == nullptr) {
    return;
  }
  uint32_t now = millis();
  if (now - this->last_rx_ms_ < this->command_delay_ms_) {
    return;
  }
  if (now - this->last_tx_ms_ < this->command_delay_ms_) {
    return;
  }
  std::string payload = std::move(this->tx_queue_.front());
  this->tx_queue_.pop_front();
  this->uart_device_->write_array(reinterpret_cast<const uint8_t *>(payload.data()), payload.size());
  this->last_tx_ms_ = now;
}

void NeatoTransport::request_errors() { this->send_command("GetErr"); }

void NeatoTransport::request_state() {
#if defined(NEATO_GEN3)
  this->send_command("GetState");
#endif
}

void NeatoTransport::request_charger() { this->send_command("GetCharger"); }

void NeatoTransport::request_version() { this->send_command("GetVersion"); }

void NeatoTransport::request_user_settings() { this->send_command("GetUserSettings"); }

void NeatoTransport::request_warranty() {
#if defined(NEATO_GEN3)
  this->send_command("GetWarranty");
#endif
}

void NeatoTransport::request_test_mode() {
#if defined(NEATO_GEN3)
  this->send_command("TestMode");
#else
  this->send_command("SetSystemMode");
#endif
}

void NeatoTransport::request_all_data() {
  struct RequestEntry {
    void (NeatoTransport::*handler)();
  };

#if defined(NEATO_GEN3)
  static constexpr RequestEntry requests[] = {
      {&NeatoTransport::request_errors},
      {&NeatoTransport::request_state},
      {&NeatoTransport::request_charger},
      {&NeatoTransport::request_version},
      {&NeatoTransport::request_user_settings},
      {&NeatoTransport::request_warranty},
      {&NeatoTransport::request_test_mode},
  };
#else
  static constexpr RequestEntry requests[] = {
      {&NeatoTransport::request_errors},
      {&NeatoTransport::request_charger},
      {&NeatoTransport::request_version},
      {&NeatoTransport::request_user_settings},
      {&NeatoTransport::request_test_mode},
  };
#endif

  if (this->component_ == nullptr) {
    for (const auto &entry : requests) {
      (this->*entry.handler)();
    }
    return;
  }

  uint32_t delay = 0;
  for (const auto &entry : requests) {
    auto handler = entry.handler;
    this->component_->set_timeout(delay, [this, handler]() { (this->*handler)(); });
    delay += this->request_delay_ms_;
  }
}

void NeatoTransport::send_user_setting(std::string_view setting, bool enabled, bool refresh) {
  std::string command("SetUserSettings ");
  command.append(setting);
  command.append(enabled ? " ON" : " OFF");
  this->send_command(command);
  if (!refresh) {
    return;
  }
  if (this->component_ == nullptr) {
    this->request_user_settings();
    return;
  }
  this->component_->set_timeout(this->user_settings_refresh_delay_ms_,
                                [this]() { this->request_user_settings(); });
}

}  // namespace neato_connected
}  // namespace esphome
