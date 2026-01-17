#pragma once

#include <cstdint>

#if !defined(NEATO_GEN2) && !defined(NEATO_GEN3)
#error "Define exactly one of NEATO_GEN2 or NEATO_GEN3"
#endif
#if defined(NEATO_GEN2) && defined(NEATO_GEN3)
#error "Define only one of NEATO_GEN2 or NEATO_GEN3"
#endif

namespace esphome {
namespace neato_connected {

enum SwitchType : uint8_t {
  TEST_MODE = 0,
  CLICK_SOUNDS = 1,
  LED = 2,
  WALL_ENABLE = 3,
  ECO_MODE = 4,
  INTENSE_CLEAN = 5,
  WIFI_ON_OFF = 6,
  MELODY_SOUNDS = 7,
  WARNING_SOUNDS = 8,
  BIN_FULL_DETECT = 9,
  SCHEDULE_ENABLED = 10,
};

enum ButtonType : uint8_t {
  HOUSE_CLEAN = 0,
  SPOT_CLEAN = 1,
  SPOT_CLEAN_AREA = 2,
  STOP_CLEANING = 3,
  PAUSE_CLEANING = 4,
  RESUME_CLEANING = 5,
  LOCATE_ROBOT = 6,
  UPDATE_STATUS = 7,
  SHUTDOWN = 8,
  POWER_CYCLE = 9,
#if defined(NEATO_GEN2)
  SEND_TO_START = 10,
#endif
};

enum SelectType : uint8_t {
  NAVIGATION_MODE = 0,
};

enum NumberType : uint8_t {
  SPOT_WIDTH = 0,
  SPOT_HEIGHT = 1,
};

}
}
