#include "esphome/core/log.h"
#include "sml_json_publisher.h"
#include "esphome/components/sml/sml_parser.h"

namespace esphome::sml_json {

static const char *const TAG = "sml_json";

SmlJsonPublisher::SmlJsonPublisher(std::string server_id, std::string obis_code, std::string topic, uint8_t qos,
                                    bool retain)
    : SmlJsonListener(std::move(server_id), std::move(obis_code)),
      topic_(std::move(topic)),
      qos_(qos),
      retain_(retain) {}

void SmlJsonPublisher::publish_val(const sml::ObisInfo &obis_info) {
  // value/scaler/unit come straight from one already-parsed ObisInfo -- no
  // arithmetic, no interpretation, same "protocol data only" policy this
  // fork already applies elsewhere. sec_index rides along as supplementary
  // telemetry; a consumer decides what, if anything, to do with a value
  // that isn't strictly increasing (e.g. a meter power-cycle).
  int64_t value;
  switch (obis_info.value_type) {
    case sml::SML_INT:
      value = sml::bytes_to_int(obis_info.value);
      break;
    case sml::SML_BOOL:
    case sml::SML_UINT:
      value = static_cast<int64_t>(sml::bytes_to_uint(obis_info.value));
      break;
    default:
      ESP_LOGW(TAG, "No number conversion for (%s) %s", sml::bytes_repr(obis_info.server_id).c_str(),
                obis_info.code_repr().c_str());
      return;
  }

  // publish_json() builds and sends the payload synchronously, so
  // capturing obis_info by reference is safe -- it outlives the call.
  this->publish_json(
      this->topic_,
      [value, &obis_info](JsonObject root) {
        root["value"] = value;
        // ObisInfo.scaler/.unit are plain `char`, whose signedness is
        // implementation-defined -- cast explicitly rather than relying
        // on the platform's ambient char signedness (same reasoning as
        // SmlSensor's existing SCALER/UNIT field handling).
        root["scaler"] = static_cast<int8_t>(obis_info.scaler);
        root["unit"] = static_cast<uint8_t>(obis_info.unit);
        if (obis_info.sec_index.has_value()) {
          root["sec_index"] = *obis_info.sec_index;
        }
      },
      this->qos_, this->retain_);
}

void SmlJsonPublisher::dump_config() {
  ESP_LOGCONFIG(TAG, "SML JSON Publisher:");
  if (!this->server_id.empty()) {
    ESP_LOGCONFIG(TAG, "  Server ID: %s", this->server_id.c_str());
  }
  ESP_LOGCONFIG(TAG, "  OBIS Code: %s", this->obis_code.c_str());
  ESP_LOGCONFIG(TAG, "  Topic: %s", this->topic_.c_str());
}

}  // namespace esphome::sml_json
