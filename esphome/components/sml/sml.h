#pragma once

#include <optional>
#include <string>
#include <vector>
#include "esphome/core/component.h"
#include "esphome/core/helpers.h"
#include "esphome/components/uart/uart.h"
#include "sml_parser.h"

namespace esphome::sml {

class SmlListener {
 public:
  std::string server_id;
  std::string obis_code;
  SmlListener(std::string server_id, std::string obis_code);
  virtual void publish_val(const ObisInfo &obis_info){};
};

// Like SmlListener, but for listeners that publish a field's
// value/scaler/unit together with its telegram's secIndex (see
// ObisInfo::sec_index) as a single unit, instead of one at a time via the
// sensor/text_sensor entity model.
class SmlJsonListener {
 public:
  std::string server_id;
  std::string obis_code;
  SmlJsonListener(std::string server_id, std::string obis_code);
  virtual void publish_val(const ObisInfo &obis_info){};
};

class Sml final : public Component, public uart::UARTDevice {
 public:
  void register_sml_listener(SmlListener *listener);
  void register_sml_json_listener(SmlJsonListener *listener);
  void loop() override;
  void dump_config() override;
  template<typename F> void add_on_data_callback(F &&callback) { this->data_callbacks_.add(std::forward<F>(callback)); }

 protected:
  void process_sml_file_(const BytesView &sml_data);
  void log_obis_info_(const std::vector<ObisInfo> &obis_info_vec);
  void publish_obis_info_(const std::vector<ObisInfo> &obis_info_vec);
  void publish_json_info_(const std::vector<ObisInfo> &obis_info_vec);
  char check_start_end_bytes_(uint8_t byte);
  void publish_value_(const ObisInfo &obis_info);
  static bool listener_matches_(const ObisInfo &obis_info, const std::string &obis_code,
                                 const std::string &server_id);

  std::vector<SmlListener *> sml_listeners_{};
  std::vector<SmlJsonListener *> sml_json_listeners_{};

  // Serial parser
  bool record_ = false;
  uint16_t incoming_mask_ = 0;
  bytes sml_data_;

  CallbackManager<void(const std::vector<uint8_t> &, bool)> data_callbacks_{};
};

bool check_sml_data(const bytes &buffer);

uint8_t get_code(uint8_t byte);
}  // namespace esphome::sml
