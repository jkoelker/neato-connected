#pragma once

#include <string_view>

namespace esphome {
namespace neato_connected {

class NeatoConnectedComponent;

class NeatoParser {
 public:
  NeatoParser() = default;
  explicit NeatoParser(NeatoConnectedComponent *component) : component_(component) {}

  void set_component(NeatoConnectedComponent *component) { this->component_ = component; }
  void handle_message_view_(std::string_view message);

 private:
  NeatoConnectedComponent *component_{nullptr};

  void handle_get_err_view_(std::string_view message);
  void handle_get_charger_view_(std::string_view message);
  void handle_get_warranty_view_(std::string_view message);
  void handle_get_version_view_(std::string_view message);
  void handle_test_mode_view_(std::string_view message);
  void handle_get_state_view_(std::string_view message);
  void handle_get_user_settings_view_(std::string_view message);
};

}
}

