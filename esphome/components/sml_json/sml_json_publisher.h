#pragma once

#include "esphome/core/component.h"
#include "esphome/components/mqtt/custom_mqtt_device.h"
#include "esphome/components/sml/sml.h"

namespace esphome::sml_json {

// Publishes one OBIS field's value/scaler/unit (already unified in one
// ObisInfo, one telegram) together with the telegram's own secIndex as a
// single JSON MQTT message -- so a downstream consumer never has to prove
// that a raw reading and the scaler/unit applied to it came from the same
// telegram, because they were never split apart to begin with.
class SmlJsonPublisher final : public sml::SmlJsonListener, public mqtt::CustomMQTTDevice, public Component {
 public:
  SmlJsonPublisher(std::string server_id, std::string obis_code, std::string topic, uint8_t qos, bool retain);
  void publish_val(const sml::ObisInfo &obis_info) override;
  void dump_config() override;

 protected:
  std::string topic_;
  uint8_t qos_;
  bool retain_;
};

}  // namespace esphome::sml_json
