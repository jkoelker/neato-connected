#pragma once

#include <string>

#include "esphome/components/button/button.h"
#include "esphome/components/number/number.h"
#include "esphome/components/select/select.h"
#include "esphome/components/switch/switch.h"
#include "esphome/core/automation.h"

#include "neato_connected.h"
#include "neato_types.h"

namespace esphome {
namespace neato_connected {

class NeatoConnectedSwitch : public switch_::Switch {
 public:
  NeatoConnectedSwitch(NeatoConnectedComponent *parent, SwitchType type, bool optimistic)
      : parent_(parent), type_(type), optimistic_(optimistic) {}

 protected:
  void write_state(bool state) override;

  NeatoConnectedComponent *parent_{};
  SwitchType type_{};
  bool optimistic_{true};
};

class NeatoConnectedButton : public button::Button {
 public:
  NeatoConnectedButton(NeatoConnectedComponent *parent, ButtonType type) : parent_(parent), type_(type) {}

 protected:
  void press_action() override;

  NeatoConnectedComponent *parent_{};
  ButtonType type_{};
};

class NeatoConnectedSelect : public select::Select {
 public:
  NeatoConnectedSelect(NeatoConnectedComponent *parent, SelectType type) : parent_(parent), type_(type) {}

 protected:
  void control(const std::string &value) override;

  NeatoConnectedComponent *parent_{};
  SelectType type_{};
};

class NeatoConnectedNumber : public number::Number {
 public:
  NeatoConnectedNumber(NeatoConnectedComponent *parent, NumberType type) : parent_(parent), type_(type) {}

 protected:
  void control(float value) override;

  NeatoConnectedComponent *parent_{};
  NumberType type_{};
};

template<typename... Ts> class SendCommandAction : public Action<Ts...>, public Parented<NeatoConnectedComponent> {
 public:
  TEMPLATABLE_VALUE(std::string, command)

  void play(const Ts &...x) override { this->parent_->send_command(this->command_.value(x...)); }
};

template<void (NeatoConnectedComponent::*Fn)(), typename... Ts>
class SimpleAction : public Action<Ts...>, public Parented<NeatoConnectedComponent> {
 public:
  void play(const Ts &...x) override { (this->parent_->*Fn)(); }
};

template<SwitchType Type, typename... Ts>
class SetSwitchAction : public Action<Ts...>, public Parented<NeatoConnectedComponent> {
 public:
  TEMPLATABLE_VALUE(bool, enabled)

  void play(const Ts &...x) override { this->parent_->set_user_setting(Type, this->enabled_.value(x...)); }
};

template<typename... Ts>
using RequestErrorsAction = SimpleAction<&NeatoConnectedComponent::request_errors, Ts...>;

#if defined(NEATO_GEN3)
template<typename... Ts>
using RequestStateAction = SimpleAction<&NeatoConnectedComponent::request_state, Ts...>;
#endif

template<typename... Ts>
using RequestChargerAction = SimpleAction<&NeatoConnectedComponent::request_charger, Ts...>;

template<typename... Ts>
using RequestVersionAction = SimpleAction<&NeatoConnectedComponent::request_version, Ts...>;

template<typename... Ts>
using RequestUserSettingsAction = SimpleAction<&NeatoConnectedComponent::request_user_settings, Ts...>;

#if defined(NEATO_GEN3)
template<typename... Ts>
using RequestWarrantyAction = SimpleAction<&NeatoConnectedComponent::request_warranty, Ts...>;
#endif

template<typename... Ts>
using RequestTestModeAction = SimpleAction<&NeatoConnectedComponent::request_test_mode, Ts...>;

template<typename... Ts>
using RequestAllDataAction = SimpleAction<&NeatoConnectedComponent::request_all_data, Ts...>;

template<typename... Ts>
using SetTestModeAction = SetSwitchAction<SwitchType::TEST_MODE, Ts...>;

template<typename... Ts>
using SetClickSoundsAction = SetSwitchAction<SwitchType::CLICK_SOUNDS, Ts...>;

template<typename... Ts>
using SetLedAction = SetSwitchAction<SwitchType::LED, Ts...>;

template<typename... Ts>
using SetWallEnableAction = SetSwitchAction<SwitchType::WALL_ENABLE, Ts...>;

template<typename... Ts>
using SetEcoModeAction = SetSwitchAction<SwitchType::ECO_MODE, Ts...>;

template<typename... Ts>
using SetIntenseCleanAction = SetSwitchAction<SwitchType::INTENSE_CLEAN, Ts...>;

template<typename... Ts>
using SetWifiOnOffAction = SetSwitchAction<SwitchType::WIFI_ON_OFF, Ts...>;

template<typename... Ts>
using SetMelodySoundsAction = SetSwitchAction<SwitchType::MELODY_SOUNDS, Ts...>;

template<typename... Ts>
using SetWarningSoundsAction = SetSwitchAction<SwitchType::WARNING_SOUNDS, Ts...>;

template<typename... Ts>
using SetBinFullDetectAction = SetSwitchAction<SwitchType::BIN_FULL_DETECT, Ts...>;

template<typename... Ts>
using SetScheduleEnabledAction = SetSwitchAction<SwitchType::SCHEDULE_ENABLED, Ts...>;

template<typename... Ts>
using ShutdownRobotAction = SimpleAction<&NeatoConnectedComponent::shutdown_robot, Ts...>;

template<typename... Ts>
using PowerCycleRobotAction = SimpleAction<&NeatoConnectedComponent::power_cycle_robot, Ts...>;

template<typename... Ts> class PlaySoundAction : public Action<Ts...>, public Parented<NeatoConnectedComponent> {
 public:
  TEMPLATABLE_VALUE(int, sound_id)

  void play(const Ts &...x) override { this->parent_->play_sound(this->sound_id_.value(x...)); }
};

#if defined(NEATO_GEN3)
template<typename... Ts>
class SetNavigationModeAction : public Action<Ts...>, public Parented<NeatoConnectedComponent> {
 public:
  TEMPLATABLE_VALUE(std::string, mode)

  void play(const Ts &...x) override { this->parent_->set_navigation_mode(this->mode_.value(x...)); }
};
#endif

template<typename... Ts> class CleanAction : public Action<Ts...>, public Parented<NeatoConnectedComponent> {
 public:
  TEMPLATABLE_VALUE(bool, spot)

  void play(const Ts &...x) override { this->parent_->clean(this->spot_.value(x...)); }
};

template<typename... Ts>
class CleanSpotAreaAction : public Action<Ts...>, public Parented<NeatoConnectedComponent> {
 public:
  TEMPLATABLE_VALUE(float, width)
  TEMPLATABLE_VALUE(float, height)

  void play(const Ts &...x) override {
    this->parent_->clean_spot_area(this->width_.value(x...), this->height_.value(x...));
  }
};

template<typename... Ts>
using StopCleaningAction = SimpleAction<&NeatoConnectedComponent::stop_cleaning, Ts...>;

template<typename... Ts>
using PauseCleaningAction = SimpleAction<&NeatoConnectedComponent::pause_cleaning, Ts...>;

template<typename... Ts>
using ResumeCleaningAction = SimpleAction<&NeatoConnectedComponent::resume_cleaning, Ts...>;

template<typename... Ts>
using LocateRobotAction = SimpleAction<&NeatoConnectedComponent::locate_robot, Ts...>;

}  // namespace neato_connected
}  // namespace esphome
