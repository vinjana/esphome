#include "esphome/core/log.h"
#include "sml_sensor.h"
#include "../sml_parser.h"

namespace esphome::sml {

static const char *const TAG = "sml_sensor";

SmlSensor::SmlSensor(std::string server_id, std::string obis_code)
    : SmlListener(std::move(server_id), std::move(obis_code)) {}

void SmlSensor::publish_val(const ObisInfo &obis_info) {
  if (this->field_ == SmlSensorField::SML_SENSOR_FIELD_SCALER) {
    // ObisInfo.scaler is a plain `char`, whose signedness is
    // implementation-defined in C++ (unsigned on this RISC-V toolchain).
    // The scaler is always meant to be a signed SML exponent (e.g. 0xFE
    // must read as -2, not 254) -- cast explicitly rather than relying on
    // the platform's ambient char signedness.
    publish_state(static_cast<int8_t>(obis_info.scaler));
    return;
  }
  if (this->field_ == SmlSensorField::SML_SENSOR_FIELD_UNIT) {
    // DLMS/COSEM unit codes are an unsigned enumeration (0-255); cast
    // explicitly for the same reason as scaler above, even though no
    // observed code so far exercises the signed/unsigned difference.
    publish_state(static_cast<uint8_t>(obis_info.unit));
    return;
  }
  switch (obis_info.value_type) {
    case SML_INT: {
      publish_state(bytes_to_int(obis_info.value));
      break;
    }
    case SML_BOOL:
    case SML_UINT: {
      publish_state(bytes_to_uint(obis_info.value));
      break;
    }
    case SML_OCTET: {
      ESP_LOGW(TAG, "No number conversion for (%s) %s. Consider using SML TextSensor instead.",
               bytes_repr(obis_info.server_id).c_str(), obis_info.code_repr().c_str());
      break;
    }
  }
}

void SmlSensor::dump_config() {
  LOG_SENSOR("", "SML", this);
  if (!this->server_id.empty()) {
    ESP_LOGCONFIG(TAG, "  Server ID: %s", this->server_id.c_str());
  }
  ESP_LOGCONFIG(TAG, "  OBIS Code: %s", this->obis_code.c_str());
}

}  // namespace esphome::sml
