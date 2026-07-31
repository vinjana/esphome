import esphome.codegen as cg
from esphome.components import sensor
import esphome.config_validation as cv
from esphome.const import CONF_ID

from .. import CONF_OBIS_CODE, CONF_SERVER_ID, CONF_SML_ID, Sml, obis_code, sml_ns

AUTO_LOAD = ["sml"]

SmlSensor = sml_ns.class_("SmlSensor", sensor.Sensor, cg.Component)

CONF_FIELD = "field"
SmlSensorField = sml_ns.enum("SmlSensorField", is_class=True)
# VALUE (the default) is exactly this component's original behavior: the
# raw, unscaled integer value. SCALER/UNIT expose the field's own SML
# scaler exponent / DLMS-COSEM unit code as reported in that telegram,
# instead of the (raw, unlabeled) measurement value itself.
SML_SENSOR_FIELDS = {
    "VALUE": SmlSensorField.SML_SENSOR_FIELD_VALUE,
    "SCALER": SmlSensorField.SML_SENSOR_FIELD_SCALER,
    "UNIT": SmlSensorField.SML_SENSOR_FIELD_UNIT,
}


CONFIG_SCHEMA = (
    sensor.sensor_schema()
    .extend(
        {
            cv.GenerateID(): cv.declare_id(SmlSensor),
            cv.GenerateID(CONF_SML_ID): cv.use_id(Sml),
            cv.Required(CONF_OBIS_CODE): obis_code,
            cv.Optional(CONF_SERVER_ID, default=""): cv.string,
            cv.Optional(CONF_FIELD, default="VALUE"): cv.enum(
                SML_SENSOR_FIELDS, upper=True
            ),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = cg.new_Pvariable(
        config[CONF_ID], config[CONF_SERVER_ID], config[CONF_OBIS_CODE]
    )
    await cg.register_component(var, config)
    await sensor.register_sensor(var, config)
    sml = await cg.get_variable(config[CONF_SML_ID])
    cg.add(sml.register_sml_listener(var))
    cg.add(var.set_field(config[CONF_FIELD]))
