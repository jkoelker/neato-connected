#include "neato_actions.h"

#include "neato_connected.h"

namespace esphome {
namespace neato_connected {

void NeatoConnectedSwitch::write_state(bool state) {
  if (this->parent_ == nullptr) {
    return;
  }

  this->parent_->set_user_setting(this->type_, state);

  if (this->optimistic_) {
    this->publish_state(state);
  }
}

void NeatoConnectedButton::press_action() {
  if (this->parent_ == nullptr) {
    return;
  }

  struct CleanHandler {
    ButtonType type;
    bool spot;
  };
  struct ButtonHandler {
    ButtonType type;
    void (NeatoConnectedComponent::*handler)();
  };

  static constexpr CleanHandler clean_handlers[] = {
      {ButtonType::HOUSE_CLEAN, false},
      {ButtonType::SPOT_CLEAN, true},
  };
  static constexpr ButtonHandler handlers[] = {
      {ButtonType::PAUSE_CLEANING, &NeatoConnectedComponent::pause_cleaning},
      {ButtonType::RESUME_CLEANING, &NeatoConnectedComponent::resume_cleaning},
      {ButtonType::LOCATE_ROBOT, &NeatoConnectedComponent::locate_robot},
      {ButtonType::UPDATE_STATUS, &NeatoConnectedComponent::request_all_data},
      {ButtonType::SHUTDOWN, &NeatoConnectedComponent::shutdown_robot},
      {ButtonType::POWER_CYCLE, &NeatoConnectedComponent::power_cycle_robot},
  };

  if (this->type_ == ButtonType::SPOT_CLEAN_AREA) {
    this->parent_->clean_spot_area(this->parent_->get_spot_width_value(),
                                   this->parent_->get_spot_height_value());
    return;
  }

#if defined(NEATO_GEN2)
  if (this->type_ == ButtonType::SEND_TO_START) {
    this->parent_->send_to_start();
    return;
  }
#endif

  if (this->type_ == ButtonType::STOP_CLEANING) {
    this->parent_->stop_cleaning();
#if defined(NEATO_GEN3)
    this->parent_->power_cycle_robot();
#endif
    return;
  }

  for (const auto &entry : clean_handlers) {
    if (entry.type == this->type_) {
      this->parent_->clean(entry.spot);
      return;
    }
  }

  for (const auto &entry : handlers) {
    if (entry.type == this->type_) {
      (this->parent_->*entry.handler)();
      return;
    }
  }
}

void NeatoConnectedSelect::control(const std::string &value) {
  if (this->parent_ == nullptr) {
    return;
  }

  struct SelectHandler {
    SelectType type;
    void (NeatoConnectedComponent::*handler)(const std::string &);
  };

#if defined(NEATO_GEN3)
  static constexpr SelectHandler handlers[] = {
      {SelectType::NAVIGATION_MODE, &NeatoConnectedComponent::set_navigation_mode},
  };
#else
  static constexpr SelectHandler handlers[] = {};
#endif

  for (const auto &entry : handlers) {
    if (entry.type == this->type_) {
      (this->parent_->*entry.handler)(value);
      this->publish_state(value);
      return;
    }
  }
}

void NeatoConnectedNumber::control(float value) {
  if (this->parent_ == nullptr) {
    return;
  }

  struct NumberHandler {
    NumberType type;
    void (NeatoConnectedComponent::*handler)(float);
  };

  static constexpr NumberHandler handlers[] = {
      {NumberType::SPOT_WIDTH, &NeatoConnectedComponent::set_spot_width_value},
      {NumberType::SPOT_HEIGHT, &NeatoConnectedComponent::set_spot_height_value},
  };

  for (const auto &entry : handlers) {
    if (entry.type == this->type_) {
      (this->parent_->*entry.handler)(value);
      this->publish_state(value);
      return;
    }
  }
}

}
}
