import importlib

_ESPHOME = "".join(["es", "phome"])

automation = importlib.import_module(_ESPHOME + ".automation")
cg = importlib.import_module(_ESPHOME + ".codegen")
cv = importlib.import_module(_ESPHOME + ".config_validation")

binary_sensor = importlib.import_module(_ESPHOME + ".components.binary_sensor")
button = importlib.import_module(_ESPHOME + ".components.button")
number = importlib.import_module(_ESPHOME + ".components.number")
select = importlib.import_module(_ESPHOME + ".components.select")
sensor = importlib.import_module(_ESPHOME + ".components.sensor")
switch = importlib.import_module(_ESPHOME + ".components.switch")
text_sensor = importlib.import_module(_ESPHOME + ".components.text_sensor")
time = importlib.import_module(_ESPHOME + ".components.time")
uart = importlib.import_module(_ESPHOME + ".components.uart")

const = importlib.import_module(_ESPHOME + ".const")
CONF_ENTITY_CATEGORY = const.CONF_ENTITY_CATEGORY
CONF_ICON = const.CONF_ICON
CONF_ID = const.CONF_ID
CONF_NAME = const.CONF_NAME
CONF_TIME_ID = const.CONF_TIME_ID
CONF_UNIT_OF_MEASUREMENT = const.CONF_UNIT_OF_MEASUREMENT
ENTITY_CATEGORY_DIAGNOSTIC = const.ENTITY_CATEGORY_DIAGNOSTIC

CONF_GENERATION = "generation"
CONF_ENABLE_POLLING = "enable_polling"
CONF_STATE_POLL_INTERVAL = "state_poll_interval"
CONF_CHARGER_POLL_INTERVAL = "charger_poll_interval"
CONF_INITIAL_POLL_DELAY = "initial_poll_delay"
CONF_REQUEST_DELAY = "request_delay"
CONF_USER_SETTINGS_REFRESH_DELAY = "user_settings_refresh_delay"
CONF_COMMAND_DELAY = "command_delay"
CONF_TEST_MODE_REFRESH_DELAY = "test_mode_refresh_delay"
CONF_MAX_MESSAGES_PER_LOOP = "max_messages_per_loop"
CONF_SPOT_WIDTH_DEFAULT = "spot_width_default"
CONF_SPOT_HEIGHT_DEFAULT = "spot_height_default"
CONF_PARSER_ID = "parser_id"

CONF_COMMAND = "command"
CONF_SOUND_ID = "sound_id"
CONF_MODE = "mode"
CONF_SPOT = "spot"
CONF_WIDTH = "width"
CONF_HEIGHT = "height"

CONF_CHARGER_FUEL_PERCENT = "charger_fuel_percent"
CONF_CHARGER_BATT_TEMP_AVG = "charger_batt_temp_avg"
CONF_CHARGER_VBATT_V = "charger_vbatt_v"
CONF_CHARGER_VEXT_V = "charger_vext_v"
CONF_CHARGER_CHARGER_MAH = "charger_charger_mah"
CONF_CHARGER_DISCHARGE_MAH = "charger_discharge_mah"
CONF_FILTER_CHANGE_TIME = "filter_change_time"
CONF_BRUSH_CHANGE_TIME = "brush_change_time"
CONF_DIRT_BIN_ALERT_REMINDER = "dirt_bin_alert_reminder"
CONF_CURRENT_DIRT_BIN_RUNTIME = "current_dirt_bin_runtime"
CONF_NUMBER_DUST_BIN_FULL = "number_dust_bin_full"
CONF_BATTERY_CYCLES = "battery_cycles"
CONF_LAST_CLEANING_DURATION = "last_cleaning_duration"

CONF_LAST_CLEANING_TIME = "last_cleaning_time"
CONF_LAST_CLEANING_TYPE = "last_cleaning_type"
CONF_ROBOT_ERROR = "robot_error"
CONF_ROBOT_ALERT = "robot_alert"
CONF_MAIN_BOARD_SERIAL = "main_board_serial"
CONF_MAIN_BOARD_VERSION = "main_board_version"
CONF_ROBOT_SERIAL = "robot_serial"
CONF_ROBOT_MODEL = "robot_model"
CONF_TIME_LOCAL = "time_local"
CONF_TIME_UTC = "time_utc"
CONF_UI_STATE = "ui_state"
CONF_ROBOT_STATE = "robot_state"
CONF_LANGUAGE = "language"

CONF_USB_CONNECTED = "usb_connected"
CONF_CHARGER_BATTERY_OVER_TEMP = "charger_battery_over_temp"
CONF_CHARGER_CHARGING_ACTIVE = "charger_charging_active"
CONF_CHARGER_CHARGING_ENABLED = "charger_charging_enabled"
CONF_CHARGER_CONFIDENT_ON_FUEL = "charger_confident_on_fuel"
CONF_CHARGER_ON_RESERVED_FUEL = "charger_on_reserved_fuel"
CONF_CHARGER_EMPTY_FUEL = "charger_empty_fuel"
CONF_CHARGER_BATTERY_FAILURE = "charger_battery_failure"
CONF_CHARGER_EXT_PWR_PRESENT = "charger_ext_pwr_present"
CONF_CHARGER_THERMISTOR_PRESENT = "charger_thermistor_present"

CONF_CLICK_SOUNDS = "click_sounds"
CONF_LED = "led"
CONF_WALL_ENABLE = "wall_enable"
CONF_ECO_MODE = "eco_mode"
CONF_INTENSE_CLEAN = "intense_clean"
CONF_WIFI_ON_OFF = "wifi_on_off"
CONF_MELODY_SOUNDS = "melody_sounds"
CONF_WARNING_SOUNDS = "warning_sounds"
CONF_BIN_FULL_DETECT = "bin_full_detect"
CONF_SCHEDULE_ENABLED = "schedule_enabled"
CONF_TEST_MODE = "test_mode"

CONF_TEST_MODE_SWITCH = "test_mode_switch"
CONF_CLICK_SOUNDS_SWITCH = "click_sounds_switch"
CONF_LED_SWITCH = "led_switch"
CONF_STEALTH_LED_SWITCH = "stealth_led_switch"
CONF_LED_ENABLE_SWITCH = "led_enable_switch"
CONF_AUTO_SHUTDOWN_SWITCH = "auto_shutdown_switch"
CONF_WALL_ENABLE_SWITCH = "wall_enable_switch"
CONF_ECO_MODE_SWITCH = "eco_mode_switch"
CONF_INTENSE_CLEAN_SWITCH = "intense_clean_switch"
CONF_WIFI_ON_OFF_SWITCH = "wifi_on_off_switch"
CONF_MELODY_SOUNDS_SWITCH = "melody_sounds_switch"
CONF_WARNING_SOUNDS_SWITCH = "warning_sounds_switch"
CONF_BIN_FULL_DETECT_SWITCH = "bin_full_detect_switch"
CONF_SCHEDULE_ENABLED_SWITCH = "schedule_enabled_switch"

CONF_HOUSE_CLEAN_BUTTON = "house_clean_button"
CONF_SPOT_CLEAN_BUTTON = "spot_clean_button"
CONF_SPOT_CLEAN_AREA_BUTTON = "spot_clean_area_button"
CONF_STOP_CLEANING_BUTTON = "stop_cleaning_button"
CONF_PAUSE_CLEANING_BUTTON = "pause_cleaning_button"
CONF_RESUME_CLEANING_BUTTON = "resume_cleaning_button"
CONF_LOCATE_ROBOT_BUTTON = "locate_robot_button"
CONF_UPDATE_STATUS_BUTTON = "update_status_button"
CONF_SHUTDOWN_BUTTON = "shutdown_button"
CONF_POWER_CYCLE_BUTTON = "power_cycle_button"
CONF_SEND_TO_START_BUTTON = "send_to_start_button"

CONF_NAVIGATION_MODE_SELECT = "navigation_mode_select"
CONF_SPOT_WIDTH_NUMBER = "spot_width_number"
CONF_SPOT_HEIGHT_NUMBER = "spot_height_number"

DEPENDENCIES = ["uart"]
AUTO_LOAD = [
    "binary_sensor",
    "button",
    "number",
    "select",
    "sensor",
    "switch",
    "text_sensor",
    "time",
]

neato_connected_ns = cg.esphome_ns.namespace("neato_connected")
NeatoConnectedComponent = neato_connected_ns.class_(
    "NeatoConnectedComponent", cg.Component, uart.UARTDevice
)
SwitchType = neato_connected_ns.enum("SwitchType")
ButtonType = neato_connected_ns.enum("ButtonType")
SelectType = neato_connected_ns.enum("SelectType")
NumberType = neato_connected_ns.enum("NumberType")

NeatoConnectedSwitch = neato_connected_ns.class_("NeatoConnectedSwitch", switch.Switch)
NeatoConnectedButton = neato_connected_ns.class_("NeatoConnectedButton", button.Button)
NeatoConnectedSelect = neato_connected_ns.class_("NeatoConnectedSelect", select.Select)
NeatoConnectedNumber = neato_connected_ns.class_("NeatoConnectedNumber", number.Number)
NeatoParser = neato_connected_ns.class_("NeatoParser")

SendCommandAction = neato_connected_ns.class_("SendCommandAction", automation.Action)
PlaySoundAction = neato_connected_ns.class_("PlaySoundAction", automation.Action)
SetNavigationModeAction = neato_connected_ns.class_(
    "SetNavigationModeAction", automation.Action
)
CleanAction = neato_connected_ns.class_("CleanAction", automation.Action)
CleanSpotAreaAction = neato_connected_ns.class_(
    "CleanSpotAreaAction", automation.Action
)
StopCleaningAction = neato_connected_ns.class_("StopCleaningAction", automation.Action)
PauseCleaningAction = neato_connected_ns.class_(
    "PauseCleaningAction", automation.Action
)
ResumeCleaningAction = neato_connected_ns.class_(
    "ResumeCleaningAction", automation.Action
)
LocateRobotAction = neato_connected_ns.class_("LocateRobotAction", automation.Action)
RequestErrorsAction = neato_connected_ns.class_(
    "RequestErrorsAction", automation.Action
)
RequestStateAction = neato_connected_ns.class_("RequestStateAction", automation.Action)
RequestChargerAction = neato_connected_ns.class_(
    "RequestChargerAction", automation.Action
)
RequestVersionAction = neato_connected_ns.class_(
    "RequestVersionAction", automation.Action
)
RequestUserSettingsAction = neato_connected_ns.class_(
    "RequestUserSettingsAction", automation.Action
)
RequestWarrantyAction = neato_connected_ns.class_(
    "RequestWarrantyAction", automation.Action
)
RequestTestModeAction = neato_connected_ns.class_(
    "RequestTestModeAction", automation.Action
)
RequestAllDataAction = neato_connected_ns.class_(
    "RequestAllDataAction", automation.Action
)
SetTestModeAction = neato_connected_ns.class_("SetTestModeAction", automation.Action)
SetClickSoundsAction = neato_connected_ns.class_(
    "SetClickSoundsAction", automation.Action
)
SetLedAction = neato_connected_ns.class_("SetLedAction", automation.Action)
SetWallEnableAction = neato_connected_ns.class_(
    "SetWallEnableAction", automation.Action
)
SetEcoModeAction = neato_connected_ns.class_("SetEcoModeAction", automation.Action)
SetIntenseCleanAction = neato_connected_ns.class_(
    "SetIntenseCleanAction", automation.Action
)
SetWifiOnOffAction = neato_connected_ns.class_("SetWifiOnOffAction", automation.Action)
SetMelodySoundsAction = neato_connected_ns.class_(
    "SetMelodySoundsAction", automation.Action
)
SetWarningSoundsAction = neato_connected_ns.class_(
    "SetWarningSoundsAction", automation.Action
)
SetBinFullDetectAction = neato_connected_ns.class_(
    "SetBinFullDetectAction", automation.Action
)
SetScheduleEnabledAction = neato_connected_ns.class_(
    "SetScheduleEnabledAction", automation.Action
)
ShutdownRobotAction = neato_connected_ns.class_(
    "ShutdownRobotAction", automation.Action
)
PowerCycleRobotAction = neato_connected_ns.class_(
    "PowerCycleRobotAction", automation.Action
)


EXPOSE_OPTIONS = ["default"]

SENSOR_KEYS_SHARED = {
    CONF_CHARGER_FUEL_PERCENT,
    CONF_CHARGER_BATT_TEMP_AVG,
    CONF_CHARGER_VBATT_V,
    CONF_CHARGER_VEXT_V,
    CONF_CHARGER_CHARGER_MAH,
    CONF_CHARGER_DISCHARGE_MAH,
    CONF_LAST_CLEANING_DURATION,
}

SENSOR_KEYS_GEN3_ONLY = {
    CONF_FILTER_CHANGE_TIME,
    CONF_BRUSH_CHANGE_TIME,
    CONF_DIRT_BIN_ALERT_REMINDER,
    CONF_CURRENT_DIRT_BIN_RUNTIME,
    CONF_NUMBER_DUST_BIN_FULL,
    CONF_BATTERY_CYCLES,
}

SENSOR_KEYS_GEN2 = SENSOR_KEYS_SHARED
SENSOR_KEYS_GEN3 = SENSOR_KEYS_SHARED | SENSOR_KEYS_GEN3_ONLY
SENSOR_KEYS = SENSOR_KEYS_GEN2 | SENSOR_KEYS_GEN3

TEXT_SENSOR_KEYS_SHARED = {
    CONF_UI_STATE,
    CONF_LAST_CLEANING_TIME,
    CONF_LAST_CLEANING_TYPE,
    CONF_ROBOT_ERROR,
    CONF_MAIN_BOARD_SERIAL,
    CONF_MAIN_BOARD_VERSION,
    CONF_ROBOT_SERIAL,
    CONF_ROBOT_MODEL,
    CONF_TIME_LOCAL,
    CONF_TIME_UTC,
    CONF_LANGUAGE,
}

TEXT_SENSOR_KEYS_GEN2_ONLY = set()

TEXT_SENSOR_KEYS_GEN3_ONLY = {
    CONF_ROBOT_ALERT,
    CONF_ROBOT_STATE,
}

TEXT_SENSOR_KEYS_GEN2 = TEXT_SENSOR_KEYS_SHARED | TEXT_SENSOR_KEYS_GEN2_ONLY
TEXT_SENSOR_KEYS_GEN3 = TEXT_SENSOR_KEYS_SHARED | TEXT_SENSOR_KEYS_GEN3_ONLY
TEXT_SENSOR_KEYS = TEXT_SENSOR_KEYS_GEN2 | TEXT_SENSOR_KEYS_GEN3

BINARY_SENSOR_KEYS_SHARED = {
    CONF_CHARGER_BATTERY_OVER_TEMP,
    CONF_CHARGER_CHARGING_ACTIVE,
    CONF_CHARGER_CHARGING_ENABLED,
    CONF_CHARGER_CONFIDENT_ON_FUEL,
    CONF_CHARGER_ON_RESERVED_FUEL,
    CONF_CHARGER_EMPTY_FUEL,
    CONF_CHARGER_BATTERY_FAILURE,
    CONF_CHARGER_EXT_PWR_PRESENT,
    CONF_CHARGER_THERMISTOR_PRESENT,
}

BINARY_SENSOR_KEYS_GEN2_ONLY = set()

BINARY_SENSOR_KEYS_GEN3_ONLY = {
    CONF_USB_CONNECTED,
}

BINARY_SENSOR_KEYS_GEN2 = BINARY_SENSOR_KEYS_SHARED | BINARY_SENSOR_KEYS_GEN2_ONLY
BINARY_SENSOR_KEYS_GEN3 = BINARY_SENSOR_KEYS_SHARED | BINARY_SENSOR_KEYS_GEN3_ONLY
BINARY_SENSOR_KEYS = BINARY_SENSOR_KEYS_GEN2 | BINARY_SENSOR_KEYS_GEN3

SWITCH_KEYS_SHARED = {
    CONF_TEST_MODE_SWITCH,
    CONF_CLICK_SOUNDS_SWITCH,
    CONF_WALL_ENABLE_SWITCH,
    CONF_ECO_MODE_SWITCH,
    CONF_INTENSE_CLEAN_SWITCH,
    CONF_WIFI_ON_OFF_SWITCH,
    CONF_MELODY_SOUNDS_SWITCH,
    CONF_WARNING_SOUNDS_SWITCH,
    CONF_BIN_FULL_DETECT_SWITCH,
    CONF_SCHEDULE_ENABLED_SWITCH,
}

SWITCH_KEYS_GEN2_ONLY = {
    CONF_STEALTH_LED_SWITCH,
    CONF_LED_ENABLE_SWITCH,
    CONF_AUTO_SHUTDOWN_SWITCH,
}

SWITCH_KEYS_GEN3_ONLY = {
    CONF_LED_SWITCH,
}

SWITCH_KEYS_GEN2 = SWITCH_KEYS_SHARED | SWITCH_KEYS_GEN2_ONLY
SWITCH_KEYS_GEN3 = SWITCH_KEYS_SHARED | SWITCH_KEYS_GEN3_ONLY
SWITCH_KEYS = SWITCH_KEYS_GEN2 | SWITCH_KEYS_GEN3

SWITCH_TYPES = {
    CONF_TEST_MODE_SWITCH: SwitchType.TEST_MODE,
    CONF_CLICK_SOUNDS_SWITCH: SwitchType.CLICK_SOUNDS,
    CONF_LED_SWITCH: SwitchType.LED,
    CONF_STEALTH_LED_SWITCH: SwitchType.LED,
    CONF_LED_ENABLE_SWITCH: SwitchType.LED,
    CONF_AUTO_SHUTDOWN_SWITCH: SwitchType.SCHEDULE_ENABLED,
    CONF_WALL_ENABLE_SWITCH: SwitchType.WALL_ENABLE,
    CONF_ECO_MODE_SWITCH: SwitchType.ECO_MODE,
    CONF_INTENSE_CLEAN_SWITCH: SwitchType.INTENSE_CLEAN,
    CONF_WIFI_ON_OFF_SWITCH: SwitchType.WIFI_ON_OFF,
    CONF_MELODY_SOUNDS_SWITCH: SwitchType.MELODY_SOUNDS,
    CONF_WARNING_SOUNDS_SWITCH: SwitchType.WARNING_SOUNDS,
    CONF_BIN_FULL_DETECT_SWITCH: SwitchType.BIN_FULL_DETECT,
    CONF_SCHEDULE_ENABLED_SWITCH: SwitchType.SCHEDULE_ENABLED,
}

SWITCH_OPTIMISTIC = {
    CONF_TEST_MODE_SWITCH: False,
    CONF_CLICK_SOUNDS_SWITCH: True,
    CONF_LED_SWITCH: True,
    CONF_STEALTH_LED_SWITCH: True,
    CONF_LED_ENABLE_SWITCH: True,
    CONF_AUTO_SHUTDOWN_SWITCH: True,
    CONF_WALL_ENABLE_SWITCH: True,
    CONF_ECO_MODE_SWITCH: True,
    CONF_INTENSE_CLEAN_SWITCH: True,
    CONF_WIFI_ON_OFF_SWITCH: True,
    CONF_MELODY_SOUNDS_SWITCH: True,
    CONF_WARNING_SOUNDS_SWITCH: True,
    CONF_BIN_FULL_DETECT_SWITCH: True,
    CONF_SCHEDULE_ENABLED_SWITCH: True,
}

SWITCH_KEY_TO_SETTER = {
    CONF_TEST_MODE_SWITCH: "set_test_mode_switch",
    CONF_CLICK_SOUNDS_SWITCH: "set_click_sounds_switch",
    CONF_LED_SWITCH: "set_led_switch",
    CONF_STEALTH_LED_SWITCH: "set_led_switch",
    CONF_LED_ENABLE_SWITCH: "set_led_switch",
    CONF_AUTO_SHUTDOWN_SWITCH: "set_schedule_enabled_switch",
    CONF_WALL_ENABLE_SWITCH: "set_wall_enable_switch",
    CONF_ECO_MODE_SWITCH: "set_eco_mode_switch",
    CONF_INTENSE_CLEAN_SWITCH: "set_intense_clean_switch",
    CONF_WIFI_ON_OFF_SWITCH: "set_wifi_on_off_switch",
    CONF_MELODY_SOUNDS_SWITCH: "set_melody_sounds_switch",
    CONF_WARNING_SOUNDS_SWITCH: "set_warning_sounds_switch",
    CONF_BIN_FULL_DETECT_SWITCH: "set_bin_full_detect_switch",
    CONF_SCHEDULE_ENABLED_SWITCH: "set_schedule_enabled_switch",
}

BUTTON_KEYS_SHARED = {
    CONF_HOUSE_CLEAN_BUTTON,
    CONF_SPOT_CLEAN_BUTTON,
    CONF_SPOT_CLEAN_AREA_BUTTON,
    CONF_STOP_CLEANING_BUTTON,
    CONF_PAUSE_CLEANING_BUTTON,
    CONF_RESUME_CLEANING_BUTTON,
    CONF_LOCATE_ROBOT_BUTTON,
    CONF_UPDATE_STATUS_BUTTON,
    CONF_SHUTDOWN_BUTTON,
    CONF_POWER_CYCLE_BUTTON,
}

BUTTON_KEYS_GEN2_ONLY = {
    CONF_SEND_TO_START_BUTTON,
}
BUTTON_KEYS_GEN3_ONLY = set()

BUTTON_KEYS_GEN2 = BUTTON_KEYS_SHARED | BUTTON_KEYS_GEN2_ONLY
BUTTON_KEYS_GEN3 = BUTTON_KEYS_SHARED | BUTTON_KEYS_GEN3_ONLY
BUTTON_KEYS = BUTTON_KEYS_GEN2 | BUTTON_KEYS_GEN3

DEFAULT_SENSOR_CONFIGS = {
    CONF_CHARGER_FUEL_PERCENT: {
        CONF_NAME: "Fuel Percent",
        CONF_UNIT_OF_MEASUREMENT: "%",
    },
    CONF_CHARGER_BATT_TEMP_AVG: {
        CONF_NAME: "Battery Temp C Avg",
        CONF_UNIT_OF_MEASUREMENT: "°C",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_VBATT_V: {
        CONF_NAME: "Battery Voltage V",
        CONF_UNIT_OF_MEASUREMENT: "V",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_VEXT_V: {
        CONF_NAME: "External Voltage V",
        CONF_UNIT_OF_MEASUREMENT: "V",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_CHARGER_MAH: {
        CONF_NAME: "Charger mAh",
        CONF_UNIT_OF_MEASUREMENT: "mAh",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_DISCHARGE_MAH: {
        CONF_NAME: "Discharge mAh",
        CONF_UNIT_OF_MEASUREMENT: "mAh",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_FILTER_CHANGE_TIME: {
        CONF_NAME: "Filter Change Time",
        CONF_UNIT_OF_MEASUREMENT: "s",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_BRUSH_CHANGE_TIME: {
        CONF_NAME: "Brush Change Time",
        CONF_UNIT_OF_MEASUREMENT: "s",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_DIRT_BIN_ALERT_REMINDER: {
        CONF_NAME: "Dirt Bin Alert Reminder",
        CONF_UNIT_OF_MEASUREMENT: "min",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CURRENT_DIRT_BIN_RUNTIME: {
        CONF_NAME: "Current Dirt Bin Runtime",
        CONF_UNIT_OF_MEASUREMENT: "s",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_NUMBER_DUST_BIN_FULL: {
        CONF_NAME: "Number of Full Dust Bin Cleanings",
        CONF_UNIT_OF_MEASUREMENT: "count",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_BATTERY_CYCLES: {
        CONF_NAME: "Battery Cycles",
        CONF_UNIT_OF_MEASUREMENT: "cycles",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_LAST_CLEANING_DURATION: {
        CONF_NAME: "Last cleaning duration",
        CONF_UNIT_OF_MEASUREMENT: "min",
    },
}

DEFAULT_TEXT_SENSOR_CONFIGS = {
    CONF_LAST_CLEANING_TIME: {CONF_NAME: "Last cleaning time"},
    CONF_LAST_CLEANING_TYPE: {CONF_NAME: "Last cleaning type"},
    CONF_ROBOT_ERROR: {CONF_NAME: "Robot Error"},
    CONF_ROBOT_ALERT: {CONF_NAME: "Robot Alert"},
    CONF_MAIN_BOARD_SERIAL: {
        CONF_NAME: "MainBoard Serial Number",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_MAIN_BOARD_VERSION: {
        CONF_NAME: "MainBoard Version",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_ROBOT_SERIAL: {
        CONF_NAME: "Serial Number",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_ROBOT_MODEL: {
        CONF_NAME: "Model",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_TIME_LOCAL: {
        CONF_NAME: "Time Local",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_TIME_UTC: {
        CONF_NAME: "Time UTC",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_UI_STATE: {CONF_NAME: "UI State"},
    CONF_ROBOT_STATE: {CONF_NAME: "Robot State"},
    CONF_LANGUAGE: {
        CONF_NAME: "Language",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
}

DEFAULT_BINARY_SENSOR_CONFIGS = {
    CONF_USB_CONNECTED: {
        CONF_NAME: "USB Connected",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_BATTERY_OVER_TEMP: {
        CONF_NAME: "Battery Over Temp",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_CHARGING_ACTIVE: {
        CONF_NAME: "Charging Active",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_CHARGING_ENABLED: {
        CONF_NAME: "Charging Enabled",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_CONFIDENT_ON_FUEL: {
        CONF_NAME: "Confident On Fuel",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_ON_RESERVED_FUEL: {
        CONF_NAME: "On Reserved Fuel",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_EMPTY_FUEL: {
        CONF_NAME: "Empty Fuel",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_BATTERY_FAILURE: {
        CONF_NAME: "Battery Failure",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_EXT_PWR_PRESENT: {
        CONF_NAME: "Ext Power Present",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGER_THERMISTOR_PRESENT: {
        CONF_NAME: "Thermistor Present",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
}

GEN2_ENTITY_KEYS = (
    SENSOR_KEYS_GEN2
    | TEXT_SENSOR_KEYS_GEN2
    | BINARY_SENSOR_KEYS_GEN2
    | SWITCH_KEYS_GEN2
    | BUTTON_KEYS_GEN2
)

GEN3_ENTITY_KEYS = (
    SENSOR_KEYS_GEN3
    | TEXT_SENSOR_KEYS_GEN3
    | BINARY_SENSOR_KEYS_GEN3
    | SWITCH_KEYS_GEN3
    | BUTTON_KEYS_GEN3
)

BASE_KEYS = {
    CONF_ID,
    CONF_PARSER_ID,
    CONF_GENERATION,
    CONF_ENABLE_POLLING,
    CONF_STATE_POLL_INTERVAL,
    CONF_CHARGER_POLL_INTERVAL,
    CONF_INITIAL_POLL_DELAY,
    CONF_REQUEST_DELAY,
    CONF_COMMAND_DELAY,
    CONF_USER_SETTINGS_REFRESH_DELAY,
    CONF_TEST_MODE_REFRESH_DELAY,
    CONF_MAX_MESSAGES_PER_LOOP,
    CONF_SPOT_WIDTH_DEFAULT,
    CONF_SPOT_HEIGHT_DEFAULT,
    CONF_TIME_ID,
    const.CONF_UART_ID,
    const.CONF_SETUP_PRIORITY,
}

SELECT_KEYS_GEN2 = set()
SELECT_KEYS_GEN3 = {
    CONF_NAVIGATION_MODE_SELECT,
}

NUMBER_KEYS_GEN2 = {
    CONF_SPOT_WIDTH_NUMBER,
    CONF_SPOT_HEIGHT_NUMBER,
}

NUMBER_KEYS_GEN3 = NUMBER_KEYS_GEN2

GEN2_ENTITY_KEYS |= SELECT_KEYS_GEN2 | NUMBER_KEYS_GEN2
GEN3_ENTITY_KEYS |= SELECT_KEYS_GEN3 | NUMBER_KEYS_GEN3

ENTITY_KEYS_BY_GENERATION = {
    "gen2": GEN2_ENTITY_KEYS,
    "gen3": GEN3_ENTITY_KEYS,
}

EXPOSE_KEYS_BY_GENERATION = {
    "gen2": {
        "default": GEN2_ENTITY_KEYS,
    },
    "gen3": {
        "default": GEN3_ENTITY_KEYS,
    },
}


def validate_generation_keys(config):
    generation = config.get(CONF_GENERATION)
    if generation not in ENTITY_KEYS_BY_GENERATION:
        raise cv.Invalid("Invalid generation")

    allowed = BASE_KEYS | ENTITY_KEYS_BY_GENERATION[generation]
    extra_keys = set(config.keys()) - allowed
    if extra_keys:
        raise cv.Invalid(
            f"Invalid keys for generation {generation}: {', '.join(sorted(extra_keys))}"
        )

    if generation == "gen2":
        if CONF_LED_SWITCH in config:
            raise cv.Invalid(f"{CONF_LED_SWITCH} is gen3 only")
        if CONF_NAVIGATION_MODE_SELECT in config:
            raise cv.Invalid(f"{CONF_NAVIGATION_MODE_SELECT} is gen3 only")

    if generation == "gen3":
        for key in (
            CONF_STEALTH_LED_SWITCH,
            CONF_LED_ENABLE_SWITCH,
            CONF_AUTO_SHUTDOWN_SWITCH,
            CONF_SEND_TO_START_BUTTON,
        ):
            if key in config:
                raise cv.Invalid(f"{key} is gen2 only")

    return config


SWITCH_DEFAULTS = {
    CONF_TEST_MODE_SWITCH: {
        CONF_NAME: "Test Mode",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CLICK_SOUNDS_SWITCH: {
        CONF_NAME: "Click sounds",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_LED_SWITCH: {
        CONF_NAME: "LED",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_STEALTH_LED_SWITCH: {
        CONF_NAME: "Stealth LED",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_LED_ENABLE_SWITCH: {
        CONF_NAME: "LED Enable",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_AUTO_SHUTDOWN_SWITCH: {
        CONF_NAME: "Auto Shutdown",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_WALL_ENABLE_SWITCH: {
        CONF_NAME: "Wall Enable",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_ECO_MODE_SWITCH: {
        CONF_NAME: "Eco Mode",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_INTENSE_CLEAN_SWITCH: {
        CONF_NAME: "IntenseClean",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_WIFI_ON_OFF_SWITCH: {
        CONF_NAME: "WiFi",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_MELODY_SOUNDS_SWITCH: {
        CONF_NAME: "Melody Sounds",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_WARNING_SOUNDS_SWITCH: {
        CONF_NAME: "Warning Sounds",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_BIN_FULL_DETECT_SWITCH: {
        CONF_NAME: "Bin Full Detect",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SCHEDULE_ENABLED_SWITCH: {
        CONF_NAME: "Schedule",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
}

BUTTON_DEFAULTS = {
    CONF_HOUSE_CLEAN_BUTTON: {
        CONF_NAME: "House Clean",
        CONF_ICON: "mdi:home",
    },
    CONF_SEND_TO_START_BUTTON: {
        CONF_NAME: "Send to Start",
        CONF_ICON: "mdi:home-import-outline",
    },
    CONF_SPOT_CLEAN_BUTTON: {
        CONF_NAME: "Spot Clean",
        CONF_ICON: "mdi:target",
    },
    CONF_SPOT_CLEAN_AREA_BUTTON: {
        CONF_NAME: "Spot Clean (Height & Width)",
        CONF_ICON: "mdi:target",
    },
    CONF_STOP_CLEANING_BUTTON: {
        CONF_NAME: "Stop Cleaning",
        CONF_ICON: "mdi:stop",
    },
    CONF_PAUSE_CLEANING_BUTTON: {
        CONF_NAME: "Pause Cleaning",
        CONF_ICON: "mdi:pause",
    },
    CONF_RESUME_CLEANING_BUTTON: {
        CONF_NAME: "Resume Cleaning",
        CONF_ICON: "mdi:play",
    },
    CONF_LOCATE_ROBOT_BUTTON: {
        CONF_NAME: "Locate Robot",
        CONF_ICON: "mdi:volume-high",
    },
    CONF_UPDATE_STATUS_BUTTON: {
        CONF_NAME: "Update status",
        CONF_ICON: "mdi:refresh",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SHUTDOWN_BUTTON: {
        CONF_NAME: "Shutdown",
        CONF_ICON: "mdi:power",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_POWER_CYCLE_BUTTON: {
        CONF_NAME: "PowerCycle",
        CONF_ICON: "mdi:restart",
        CONF_ENTITY_CATEGORY: ENTITY_CATEGORY_DIAGNOSTIC,
    },
}

BUTTON_TYPES = {
    CONF_HOUSE_CLEAN_BUTTON: ButtonType.HOUSE_CLEAN,
    CONF_SEND_TO_START_BUTTON: ButtonType.HOUSE_CLEAN,
    CONF_SPOT_CLEAN_BUTTON: ButtonType.SPOT_CLEAN,
    CONF_SPOT_CLEAN_AREA_BUTTON: ButtonType.SPOT_CLEAN_AREA,
    CONF_STOP_CLEANING_BUTTON: ButtonType.STOP_CLEANING,
    CONF_PAUSE_CLEANING_BUTTON: ButtonType.PAUSE_CLEANING,
    CONF_RESUME_CLEANING_BUTTON: ButtonType.RESUME_CLEANING,
    CONF_LOCATE_ROBOT_BUTTON: ButtonType.LOCATE_ROBOT,
    CONF_UPDATE_STATUS_BUTTON: ButtonType.UPDATE_STATUS,
    CONF_SHUTDOWN_BUTTON: ButtonType.SHUTDOWN,
    CONF_POWER_CYCLE_BUTTON: ButtonType.POWER_CYCLE,
}

SELECT_DEFAULTS = {
    CONF_NAVIGATION_MODE_SELECT: {
        CONF_NAME: "Navigation Mode",
        CONF_ICON: "mdi:robot-vacuum",
    }
}

SELECT_TYPES = {
    CONF_NAVIGATION_MODE_SELECT: SelectType.NAVIGATION_MODE,
}


NUMBER_DEFAULTS = {
    CONF_SPOT_WIDTH_NUMBER: {
        CONF_NAME: "Spot Clean Width",
        CONF_UNIT_OF_MEASUREMENT: "cm",
        CONF_ICON: "mdi:arrow-left-right",
    },
    CONF_SPOT_HEIGHT_NUMBER: {
        CONF_NAME: "Spot Clean Height",
        CONF_UNIT_OF_MEASUREMENT: "cm",
        CONF_ICON: "mdi:arrow-up-down",
    },
}

NUMBER_TYPES = {
    CONF_SPOT_WIDTH_NUMBER: NumberType.SPOT_WIDTH,
    CONF_SPOT_HEIGHT_NUMBER: NumberType.SPOT_HEIGHT,
}


def apply_default_entities(config):
    config = config.copy()
    generation = config[CONF_GENERATION]
    keys = EXPOSE_KEYS_BY_GENERATION[generation]["default"]

    for key in keys:
        if key in DEFAULT_SENSOR_CONFIGS and key not in config:
            config[key] = DEFAULT_SENSOR_CONFIGS[key]
        if key in DEFAULT_TEXT_SENSOR_CONFIGS and key not in config:
            config[key] = DEFAULT_TEXT_SENSOR_CONFIGS[key]
        if key in DEFAULT_BINARY_SENSOR_CONFIGS and key not in config:
            config[key] = DEFAULT_BINARY_SENSOR_CONFIGS[key]

    switch_keys = SWITCH_KEYS_GEN2 if generation == "gen2" else SWITCH_KEYS_GEN3
    for key in switch_keys:
        if key not in config:
            config[key] = SWITCH_DEFAULTS[key]

    button_keys = BUTTON_KEYS_GEN2 if generation == "gen2" else BUTTON_KEYS_GEN3
    for key in button_keys:
        if key not in config:
            config[key] = BUTTON_DEFAULTS[key]

    if generation == "gen3":
        if CONF_NAVIGATION_MODE_SELECT not in config:
            config[CONF_NAVIGATION_MODE_SELECT] = SELECT_DEFAULTS[
                CONF_NAVIGATION_MODE_SELECT
            ]

    for key in NUMBER_DEFAULTS:
        if key not in config:
            config[key] = NUMBER_DEFAULTS[key]

    return config


# This component is single-instance (not MULTI_CONF); `generation` selects a
# global compile-time define for the whole firmware build.
CONFIG_SCHEMA = cv.All(
    apply_default_entities,
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(NeatoConnectedComponent),
            cv.GenerateID(CONF_PARSER_ID): cv.declare_id(NeatoParser),
            cv.Required(CONF_GENERATION): cv.one_of("gen2", "gen3", lower=True),
            cv.Optional(CONF_ENABLE_POLLING, default=True): cv.boolean,
            cv.Optional(
                CONF_STATE_POLL_INTERVAL, default="2s"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(
                CONF_CHARGER_POLL_INTERVAL, default="2min"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(
                CONF_INITIAL_POLL_DELAY, default="5s"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(
                CONF_REQUEST_DELAY, default="50ms"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(
                CONF_COMMAND_DELAY, default="50ms"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(
                CONF_USER_SETTINGS_REFRESH_DELAY, default="100ms"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(
                CONF_TEST_MODE_REFRESH_DELAY, default="500ms"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(CONF_MAX_MESSAGES_PER_LOOP, default=4): cv.positive_int,
            cv.Optional(CONF_SPOT_WIDTH_DEFAULT, default=200): cv.float_,
            cv.Optional(CONF_SPOT_HEIGHT_DEFAULT, default=200): cv.float_,
            cv.Optional(CONF_TIME_ID): cv.use_id(time.RealTimeClock),
            **{cv.Optional(key): sensor.sensor_schema() for key in SENSOR_KEYS},
            **{
                cv.Optional(key): text_sensor.text_sensor_schema()
                for key in TEXT_SENSOR_KEYS
            },
            **{
                cv.Optional(key): binary_sensor.binary_sensor_schema()
                for key in BINARY_SENSOR_KEYS
            },
            **{
                cv.Optional(key): switch.switch_schema(NeatoConnectedSwitch)
                for key in SWITCH_KEYS
            },
            **{
                cv.Optional(key): button.button_schema(NeatoConnectedButton)
                for key in BUTTON_KEYS
            },
            **{
                cv.Optional(key): select.select_schema(NeatoConnectedSelect)
                for key in SELECT_DEFAULTS
            },
            **{
                cv.Optional(key): number.number_schema(NeatoConnectedNumber)
                for key in NUMBER_DEFAULTS
            },
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(uart.UART_DEVICE_SCHEMA),
    validate_generation_keys,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])

    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)

    parser = cg.new_Pvariable(config[CONF_PARSER_ID], var)
    cg.add(var.set_parser(parser))

    if config[CONF_GENERATION] == "gen2":
        cg.add_define("NEATO_GEN2")
    else:
        cg.add_define("NEATO_GEN3")

    cg.add(var.set_enable_polling(config[CONF_ENABLE_POLLING]))
    cg.add(var.set_state_poll_interval(config[CONF_STATE_POLL_INTERVAL]))
    cg.add(var.set_charger_poll_interval(config[CONF_CHARGER_POLL_INTERVAL]))
    cg.add(var.set_initial_poll_delay(config[CONF_INITIAL_POLL_DELAY]))
    cg.add(var.set_request_delay(config[CONF_REQUEST_DELAY]))
    cg.add(var.set_command_delay(config[CONF_COMMAND_DELAY]))
    cg.add(
        var.set_user_settings_refresh_delay(config[CONF_USER_SETTINGS_REFRESH_DELAY])
    )
    cg.add(var.set_test_mode_refresh_delay(config[CONF_TEST_MODE_REFRESH_DELAY]))
    cg.add(var.set_max_messages_per_loop(config[CONF_MAX_MESSAGES_PER_LOOP]))
    cg.add(var.set_spot_width_default(config[CONF_SPOT_WIDTH_DEFAULT]))
    cg.add(var.set_spot_height_default(config[CONF_SPOT_HEIGHT_DEFAULT]))

    if CONF_TIME_ID in config:
        time_ref = await cg.get_variable(config[CONF_TIME_ID])
        cg.add(var.set_time(time_ref))

    for key, setter in {
        CONF_CHARGER_FUEL_PERCENT: "set_charger_fuel_percent",
        CONF_CHARGER_BATT_TEMP_AVG: "set_charger_batt_temp_avg",
        CONF_CHARGER_VBATT_V: "set_charger_vbatt_v",
        CONF_CHARGER_VEXT_V: "set_charger_vext_v",
        CONF_CHARGER_CHARGER_MAH: "set_charger_charger_mah",
        CONF_CHARGER_DISCHARGE_MAH: "set_charger_discharge_mah",
        CONF_FILTER_CHANGE_TIME: "set_filter_change_time",
        CONF_BRUSH_CHANGE_TIME: "set_brush_change_time",
        CONF_DIRT_BIN_ALERT_REMINDER: "set_dirt_bin_alert_reminder",
        CONF_CURRENT_DIRT_BIN_RUNTIME: "set_current_dirt_bin_runtime",
        CONF_NUMBER_DUST_BIN_FULL: "set_number_dust_bin_full",
        CONF_BATTERY_CYCLES: "set_battery_cycles",
        CONF_LAST_CLEANING_DURATION: "set_last_cleaning_duration",
    }.items():
        if key in config:
            sensor_obj = await sensor.new_sensor(config[key])
            cg.add(getattr(var, setter)(sensor_obj))

    for key, setter in {
        CONF_LAST_CLEANING_TIME: "set_last_cleaning_time",
        CONF_LAST_CLEANING_TYPE: "set_last_cleaning_type",
        CONF_ROBOT_ERROR: "set_robot_error",
        CONF_ROBOT_ALERT: "set_robot_alert",
        CONF_MAIN_BOARD_SERIAL: "set_main_board_serial",
        CONF_MAIN_BOARD_VERSION: "set_main_board_version",
        CONF_ROBOT_SERIAL: "set_robot_serial",
        CONF_ROBOT_MODEL: "set_robot_model",
        CONF_TIME_LOCAL: "set_time_local",
        CONF_TIME_UTC: "set_time_utc",
        CONF_UI_STATE: "set_ui_state",
        CONF_ROBOT_STATE: "set_robot_state",
        CONF_LANGUAGE: "set_language",
    }.items():
        if key in config:
            sensor_obj = await text_sensor.new_text_sensor(config[key])
            cg.add(getattr(var, setter)(sensor_obj))

    for key, setter in {
        CONF_USB_CONNECTED: "set_usb_connected",
        CONF_CHARGER_BATTERY_OVER_TEMP: "set_charger_battery_over_temp",
        CONF_CHARGER_CHARGING_ACTIVE: "set_charger_charging_active",
        CONF_CHARGER_CHARGING_ENABLED: "set_charger_charging_enabled",
        CONF_CHARGER_CONFIDENT_ON_FUEL: "set_charger_confident_on_fuel",
        CONF_CHARGER_ON_RESERVED_FUEL: "set_charger_on_reserved_fuel",
        CONF_CHARGER_EMPTY_FUEL: "set_charger_empty_fuel",
        CONF_CHARGER_BATTERY_FAILURE: "set_charger_battery_failure",
        CONF_CHARGER_EXT_PWR_PRESENT: "set_charger_ext_pwr_present",
        CONF_CHARGER_THERMISTOR_PRESENT: "set_charger_thermistor_present",
    }.items():
        if key in config:
            sensor_obj = await binary_sensor.new_binary_sensor(config[key])
            cg.add(getattr(var, setter)(sensor_obj))

    switch_keys = (
        SWITCH_KEYS_GEN2 if config[CONF_GENERATION] == "gen2" else SWITCH_KEYS_GEN3
    )
    for key in switch_keys:
        switch_obj = await switch.new_switch(
            config[key],
            var,
            SWITCH_TYPES[key],
            SWITCH_OPTIMISTIC[key],
        )
        setter = SWITCH_KEY_TO_SETTER.get(key)
        if setter is not None:
            cg.add(getattr(var, setter)(switch_obj))

    button_keys = (
        BUTTON_KEYS_GEN2 if config[CONF_GENERATION] == "gen2" else BUTTON_KEYS_GEN3
    )
    for key in button_keys:
        await button.new_button(config[key], var, BUTTON_TYPES[key])

    if config[CONF_GENERATION] == "gen3":
        await select.new_select(
            config[CONF_NAVIGATION_MODE_SELECT],
            var,
            SELECT_TYPES[CONF_NAVIGATION_MODE_SELECT],
            options=["Normal", "Gentle", "Deep", "Quick"],
        )

    spot_width = await number.new_number(
        config[CONF_SPOT_WIDTH_NUMBER],
        var,
        NUMBER_TYPES[CONF_SPOT_WIDTH_NUMBER],
        min_value=100,
        max_value=400,
        step=1,
    )
    cg.add(var.set_spot_width_number(spot_width))

    spot_height = await number.new_number(
        config[CONF_SPOT_HEIGHT_NUMBER],
        var,
        NUMBER_TYPES[CONF_SPOT_HEIGHT_NUMBER],
        min_value=100,
        max_value=400,
        step=1,
    )
    cg.add(var.set_spot_height_number(spot_height))


ACTION_SCHEMA = cv.Schema({cv.GenerateID(CONF_ID): cv.use_id(NeatoConnectedComponent)})

SEND_COMMAND_SCHEMA = ACTION_SCHEMA.extend(
    {cv.Required(CONF_COMMAND): cv.templatable(cv.string)}
)
PLAY_SOUND_SCHEMA = ACTION_SCHEMA.extend(
    {cv.Required(CONF_SOUND_ID): cv.templatable(cv.int_)}
)
SET_NAVIGATION_MODE_SCHEMA = ACTION_SCHEMA.extend(
    {cv.Required(CONF_MODE): cv.templatable(cv.string)}
)
CLEAN_SCHEMA = ACTION_SCHEMA.extend(
    {cv.Optional(CONF_SPOT, default=False): cv.templatable(cv.boolean)}
)
CLEAN_SPOT_AREA_SCHEMA = ACTION_SCHEMA.extend(
    {
        cv.Required(CONF_WIDTH): cv.templatable(cv.float_),
        cv.Required(CONF_HEIGHT): cv.templatable(cv.float_),
    }
)
ENABLE_SCHEMA = ACTION_SCHEMA.extend(
    {cv.Required("enabled"): cv.templatable(cv.boolean)}
)


@automation.register_action(
    "neato_connected.send_command", SendCommandAction, SEND_COMMAND_SCHEMA
)
async def send_command_action_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    template_ = await cg.templatable(config[CONF_COMMAND], args, cg.std_string)
    cg.add(var.set_command(template_))
    return var


@automation.register_action(
    "neato_connected.play_sound", PlaySoundAction, PLAY_SOUND_SCHEMA
)
async def play_sound_action_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    template_ = await cg.templatable(config[CONF_SOUND_ID], args, cg.int_)
    cg.add(var.set_sound_id(template_))
    return var


@automation.register_action(
    "neato_connected.set_navigation_mode",
    SetNavigationModeAction,
    SET_NAVIGATION_MODE_SCHEMA,
)
async def set_navigation_mode_action_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    template_ = await cg.templatable(config[CONF_MODE], args, cg.std_string)
    cg.add(var.set_mode(template_))
    return var


@automation.register_action("neato_connected.clean", CleanAction, CLEAN_SCHEMA)
async def clean_action_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    template_ = await cg.templatable(config[CONF_SPOT], args, cg.bool_)
    cg.add(var.set_spot(template_))
    return var


@automation.register_action(
    "neato_connected.clean_spot_area", CleanSpotAreaAction, CLEAN_SPOT_AREA_SCHEMA
)
async def clean_spot_area_action_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    width = await cg.templatable(config[CONF_WIDTH], args, cg.float_)
    height = await cg.templatable(config[CONF_HEIGHT], args, cg.float_)
    cg.add(var.set_width(width))
    cg.add(var.set_height(height))
    return var


@automation.register_action(
    "neato_connected.stop_cleaning", StopCleaningAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.pause_cleaning", PauseCleaningAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.resume_cleaning", ResumeCleaningAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.locate_robot", LocateRobotAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.request_errors", RequestErrorsAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.request_state", RequestStateAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.request_charger", RequestChargerAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.request_version", RequestVersionAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.request_user_settings", RequestUserSettingsAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.request_warranty", RequestWarrantyAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.request_test_mode", RequestTestModeAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.request_all_data", RequestAllDataAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.shutdown_robot", ShutdownRobotAction, ACTION_SCHEMA
)
@automation.register_action(
    "neato_connected.power_cycle_robot", PowerCycleRobotAction, ACTION_SCHEMA
)
async def simple_action_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    return var


@automation.register_action(
    "neato_connected.set_test_mode", SetTestModeAction, ENABLE_SCHEMA
)
@automation.register_action(
    "neato_connected.set_click_sounds", SetClickSoundsAction, ENABLE_SCHEMA
)
@automation.register_action("neato_connected.set_led", SetLedAction, ENABLE_SCHEMA)
@automation.register_action(
    "neato_connected.set_wall_enable", SetWallEnableAction, ENABLE_SCHEMA
)
@automation.register_action(
    "neato_connected.set_eco_mode", SetEcoModeAction, ENABLE_SCHEMA
)
@automation.register_action(
    "neato_connected.set_intense_clean", SetIntenseCleanAction, ENABLE_SCHEMA
)
@automation.register_action(
    "neato_connected.set_wifi_on_off", SetWifiOnOffAction, ENABLE_SCHEMA
)
@automation.register_action(
    "neato_connected.set_melody_sounds", SetMelodySoundsAction, ENABLE_SCHEMA
)
@automation.register_action(
    "neato_connected.set_warning_sounds", SetWarningSoundsAction, ENABLE_SCHEMA
)
@automation.register_action(
    "neato_connected.set_bin_full_detect", SetBinFullDetectAction, ENABLE_SCHEMA
)
@automation.register_action(
    "neato_connected.set_schedule_enabled", SetScheduleEnabledAction, ENABLE_SCHEMA
)
async def enabled_action_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    template_ = await cg.templatable(config["enabled"], args, cg.bool_)
    cg.add(var.set_enabled(template_))
    return var
