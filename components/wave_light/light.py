import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import light, number
from esphome.const import CONF_OUTPUT_ID

DEPENDENCIES = ["number", "esp32_rmt_led_strip"]
WaveLight = cg.esphome_ns.namespace("wave_light").class_(
    "WaveLight", light.LightOutput, cg.Component
)
CONFIG_SCHEMA = light.RGB_LIGHT_SCHEMA.extend({
    cv.GenerateID(CONF_OUTPUT_ID): cv.declare_id(WaveLight),
    cv.Required("strip"): cv.use_id(light.AddressableLightState),
    cv.Required("duration_number"): cv.use_id(number.Number),
    cv.Optional("edge_width", default=20): cv.int_range(min=1, max=65535),
    cv.Optional("reverse", default=False): cv.boolean,
}).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_OUTPUT_ID])
    await cg.register_component(var, config)
    await light.register_light(var, config)
    strip = await cg.get_variable(config["strip"])
    duration = await cg.get_variable(config["duration_number"])
    cg.add(var.configure(strip, duration, config["edge_width"], config["reverse"]))
