#include "uart_parser.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace esphome {
namespace neato_connected {

void UartParser::configure(size_t ring_capacity, uint8_t terminator) {
  this->terminator_ = terminator;
  this->init_ring_buffer_(ring_capacity);
}

void UartParser::reserve_message(size_t capacity) { this->message_reserve_ = capacity; }

void UartParser::ingest_bytes(const uint8_t *data, size_t len) { this->write_ring_(data, len); }

bool UartParser::next_message(std::string &out) { return this->extract_message_(out); }

void UartParser::init_ring_buffer_(size_t capacity) {
  if (capacity == 0) {
    return;
  }
  this->ring_.assign(capacity, 0);
  this->head_ = 0;
  this->tail_ = 0;
  this->count_ = 0;
}

void UartParser::write_ring_(const uint8_t *data, size_t len) {
  if (len == 0 || data == nullptr) {
    return;
  }
  if (this->ring_.empty()) {
    return;
  }

  size_t capacity = this->ring_.size();
  if (len > capacity) {
    data += len - capacity;
    len = capacity;
    this->head_ = 0;
    this->tail_ = 0;
    this->count_ = 0;
  }

  size_t free = capacity - this->count_;
  if (len > free) {
    size_t drop = len - free;
    this->tail_ = (this->tail_ + drop) % capacity;
    this->count_ -= drop;
  }

  for (size_t i = 0; i < len; i++) {
    this->ring_[this->head_] = data[i];
    this->head_ = (this->head_ + 1) % capacity;
  }
  this->count_ += len;
}

bool UartParser::extract_message_(std::string &out) {
  if (this->count_ == 0 || this->ring_.empty()) {
    return false;
  }

  size_t capacity = this->ring_.size();
  size_t index = this->tail_;
  size_t count = this->count_;

  for (size_t i = 0; i < count; i++) {
    if (this->ring_[index] == this->terminator_) {
      out.clear();
      size_t reserve = i;
      if (this->message_reserve_ > reserve) {
        reserve = this->message_reserve_;
      }
      if (reserve > 0) {
        out.reserve(reserve);
      }
      if (i > 0) {
        for (size_t j = 0; j < i; j++) {
          size_t pos = (this->tail_ + j) % capacity;
          out.push_back(static_cast<char>(this->ring_[pos]));
        }
      }
      this->tail_ = (this->tail_ + i + 1) % capacity;
      this->count_ -= (i + 1);
      return true;
    }
    index = (index + 1) % capacity;
  }

  return false;
}

std::string_view UartParser::next_line(std::string_view &input, std::string_view eol) {
  if (input.empty()) {
    return {};
  }
  size_t end = input.find(eol);
  if (end == std::string_view::npos) {
    std::string_view line = input;
    input = {};
    return line;
  }
  std::string_view line = input.substr(0, end);
  input.remove_prefix(end + eol.size());
  return line;
}

std::string_view UartParser::trim(std::string_view value) {
  while (!value.empty()) {
    char ch = value.front();
    if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
      break;
    }
    value.remove_prefix(1);
  }
  while (!value.empty()) {
    char ch = value.back();
    if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
      break;
    }
    value.remove_suffix(1);
  }
  return value;
}

std::string_view UartParser::after_prefix(std::string_view value, std::string_view prefix) {
  if (!starts_with(value, prefix)) {
    return {};
  }
  return trim(value.substr(prefix.size()));
}

bool UartParser::parse_key_value(std::string_view line, std::string_view &key, std::string_view &value,
                                 char separator) {
  size_t comma = line.find(separator);
  if (comma == std::string_view::npos) {
    return false;
  }
  key = trim(line.substr(0, comma));
  value = trim(line.substr(comma + 1));
  return true;
}

bool UartParser::starts_with(std::string_view value, std::string_view prefix) {
  return value.size() >= prefix.size() && value.compare(0, prefix.size(), prefix) == 0;
}

bool UartParser::contains(std::string_view value, std::string_view needle) {
  return value.find(needle) != std::string_view::npos;
}

float UartParser::parse_float(std::string_view value) {
  if (value.empty()) {
    return 0.0f;
  }
  char buffer[32];
  if (value.size() < sizeof(buffer)) {
    std::memcpy(buffer, value.data(), value.size());
    buffer[value.size()] = '\0';
    return std::strtof(buffer, nullptr);
  }
  std::string temp(value);
  return std::strtof(temp.c_str(), nullptr);
}

uint32_t UartParser::parse_hex(std::string_view value) {
  if (value.empty()) {
    return 0;
  }
  char buffer[32];
  if (value.size() < sizeof(buffer)) {
    std::memcpy(buffer, value.data(), value.size());
    buffer[value.size()] = '\0';
    return static_cast<uint32_t>(std::strtoul(buffer, nullptr, 16));
  }
  std::string temp(value);
  return static_cast<uint32_t>(std::strtoul(temp.c_str(), nullptr, 16));
}

}
}
