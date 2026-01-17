#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace esphome {
namespace neato_connected {

class UartParser {
 public:
  void configure(size_t ring_capacity, uint8_t terminator = 0x1A);
  void reserve_message(size_t capacity);
  void ingest_bytes(const uint8_t *data, size_t len);
  bool next_message(std::string &out);

  static std::string_view next_line(std::string_view &input, std::string_view eol = "\r\n");
  static std::string_view trim(std::string_view value);
  static std::string_view after_prefix(std::string_view value, std::string_view prefix);
  static bool parse_key_value(std::string_view line, std::string_view &key, std::string_view &value,
                              char separator = ',');
  static bool starts_with(std::string_view value, std::string_view prefix);
  static bool contains(std::string_view value, std::string_view needle);
  static float parse_float(std::string_view value);
  static uint32_t parse_hex(std::string_view value);

 private:
  void init_ring_buffer_(size_t capacity);
  void write_ring_(const uint8_t *data, size_t len);
  bool extract_message_(std::string &out);

  std::vector<uint8_t> ring_{};
  size_t head_{0};
  size_t tail_{0};
  size_t count_{0};
  size_t message_reserve_{0};
  uint8_t terminator_{0x1A};
};

}
}
