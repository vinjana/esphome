#pragma once
#include "esphome/components/sml/sml.h"
#include "esphome/components/sensor/sensor.h"

namespace esphome::sml {

// Which part of a parsed SML_ListEntry a SmlSensor instance publishes.
// VALUE (the default) preserves exactly the component's original
// behavior: the raw, unscaled integer value, no interpretation applied.
// SCALER/UNIT publish the field's own SML scaler exponent / DLMS-COSEM
// unit code as reported in that telegram, so scaling/unit-labeling can be
// done downstream from live, per-telegram protocol data instead of a
// hardcoded assumption.
enum class SmlSensorField {
  SML_SENSOR_FIELD_VALUE,
  SML_SENSOR_FIELD_SCALER,
  SML_SENSOR_FIELD_UNIT,
};

class SmlSensor final : public SmlListener, public sensor::Sensor, public Component {
 public:
  SmlSensor(std::string server_id, std::string obis_code);
  void publish_val(const ObisInfo &obis_info) override;
  void dump_config() override;
  void set_field(SmlSensorField field) { this->field_ = field; }

 protected:
  SmlSensorField field_{SmlSensorField::SML_SENSOR_FIELD_VALUE};
};

}  // namespace esphome::sml
