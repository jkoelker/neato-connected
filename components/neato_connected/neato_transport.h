#pragma once

#include <cstdint>
#include <deque>
#include <string>
#include <string_view>

#include "esphome/components/uart/uart.h"
#include "esphome/core/component.h"

namespace esphome {
namespace neato_connected {

class NeatoConnectedComponent;

class NeatoTransport {
 public:
  void set_uart_device(uart::UARTDevice *uart_device) { this->uart_device_ = uart_device; }
  void set_component(NeatoConnectedComponent *component) { this->component_ = component; }
  void set_command_delay(uint32_t delay) { this->command_delay_ms_ = delay; }
  void set_request_delay(uint32_t delay) { this->request_delay_ms_ = delay; }
  void set_user_settings_refresh_delay(uint32_t delay) { this->user_settings_refresh_delay_ms_ = delay; }

  uint32_t command_delay_ms() const { return this->command_delay_ms_; }

  void note_rx();
  void send_command(const std::string &command);
  void flush_tx_queue();

  void request_errors();
  void request_state();
  void request_charger();
  void request_version();
  void request_user_settings();
  void request_warranty();
  void request_test_mode();
  void request_all_data();

  void send_user_setting(std::string_view setting, bool enabled, bool refresh);

 private:
  NeatoConnectedComponent *component_{nullptr};
  uart::UARTDevice *uart_device_{nullptr};
  std::deque<std::string> tx_queue_{};
  size_t max_tx_queue_{20};
  uint32_t last_rx_ms_{0};
  uint32_t last_tx_ms_{0};
  uint32_t command_delay_ms_{50};
  uint32_t request_delay_ms_{50};
  uint32_t user_settings_refresh_delay_ms_{100};
};

}  // namespace neato_connected
}  // namespace esphome
