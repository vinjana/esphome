import esphome.codegen as cg
from esphome.components.sml import CONF_OBIS_CODE, CONF_SERVER_ID, CONF_SML_ID, Sml, obis_code
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_QOS, CONF_RETAIN, CONF_TOPIC

DEPENDENCIES = ["sml", "mqtt"]
MULTI_CONF = True

# CustomMQTTDevice (esphome::mqtt::CustomMQTTDevice) has no existing Python
# binding elsewhere to import -- it's normally used by hand-written custom
# components outside the config-driven codegen pipeline. Declare our own
# reference to the existing C++ class by namespace, same as any other
# cross-component class reference.
mqtt_ns = cg.esphome_ns.namespace("mqtt")
CustomMQTTDevice = mqtt_ns.class_("CustomMQTTDevice")

sml_json_ns = cg.esphome_ns.namespace("sml_json")
SmlJsonPublisher = sml_json_ns.class_("SmlJsonPublisher", cg.Component, CustomMQTTDevice)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(SmlJsonPublisher),
        cv.GenerateID(CONF_SML_ID): cv.use_id(Sml),
        cv.Required(CONF_OBIS_CODE): obis_code,
        cv.Optional(CONF_SERVER_ID, default=""): cv.string,
        cv.Required(CONF_TOPIC): cv.publish_topic,
        cv.Optional(CONF_QOS, default=0): cv.mqtt_qos,
        # Retained by default: a newly-subscribing consumer (e.g. a bridge
        # restarting) gets each field's last-published value immediately,
        # instead of waiting for the next telegram.
        cv.Optional(CONF_RETAIN, default=True): cv.boolean,
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(
        config[CONF_ID], config[CONF_SERVER_ID], config[CONF_OBIS_CODE], config[CONF_TOPIC], config[CONF_QOS],
        config[CONF_RETAIN],
    )
    await cg.register_component(var, config)
    sml = await cg.get_variable(config[CONF_SML_ID])
    cg.add(sml.register_sml_json_listener(var))
