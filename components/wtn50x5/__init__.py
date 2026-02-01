import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome import pins
from esphome.const import CONF_ID, CONF_DATA_PIN, CONF_CLK_PIN, CONF_BUSY_PIN

wtn50x5_ns = cg.esphome_ns.namespace("wtn50x5")
WTN50X5Component = wtn50x5_ns.class_("WTN50X5Component", cg.Component)

PlayAction = wtn50x5_ns.class_("WTN50X5PlayAction", automation.Action)
StopAction = wtn50x5_ns.class_("WTN50X5StopAction", automation.Action)
SetVolumeAction = wtn50x5_ns.class_("WTN50X5SetVolumeAction", automation.Action)
LoopAction = wtn50x5_ns.class_("WTN50X5LoopAction", automation.Action)

CONF_ADDRESS = "address"
CONF_LEVEL = "level"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(WTN50X5Component),
        cv.Required(CONF_DATA_PIN): pins.gpio_output_pin_schema,
        cv.Optional(CONF_CLK_PIN): pins.gpio_output_pin_schema,
        cv.Optional(CONF_BUSY_PIN): pins.gpio_input_pin_schema,
    }
).extend(cv.COMPONENT_SCHEMA)


@automation.register_action(
    "wtn50x5.play",
    PlayAction,
    cv.maybe_simple_value(
        {
            cv.GenerateID(): cv.use_id(WTN50X5Component),
            cv.Required(CONF_ADDRESS): cv.templatable(cv.int_range(min=0, max=255)),
        },
        key=CONF_ADDRESS,
    ),
)
async def wtn50x5_play_to_code(config, action_id, template_arg, args):
    parent = await cg.get_variable(config[CONF_ID])
    var = cg.new_Pvariable(action_id, template_arg, parent)
    address = await cg.templatable(config[CONF_ADDRESS], args, int)
    cg.add(var.set_address(address))
    return var


@automation.register_action(
    "wtn50x5.stop",
    StopAction,
    cv.Schema({cv.GenerateID(): cv.use_id(WTN50X5Component)}),
)
async def wtn50x5_stop_to_code(config, action_id, template_arg, args):
    parent = await cg.get_variable(config[CONF_ID])
    var = cg.new_Pvariable(action_id, template_arg, parent)
    return var


@automation.register_action(
    "wtn50x5.set_volume",
    SetVolumeAction,
    cv.maybe_simple_value(
        {
            cv.GenerateID(): cv.use_id(WTN50X5Component),
            cv.Required(CONF_LEVEL): cv.templatable(cv.int_range(min=0, max=15)),
        },
        key=CONF_LEVEL,
    ),
)
async def wtn50x5_set_volume_to_code(config, action_id, template_arg, args):
    parent = await cg.get_variable(config[CONF_ID])
    var = cg.new_Pvariable(action_id, template_arg, parent)
    level = await cg.templatable(config[CONF_LEVEL], args, int)
    cg.add(var.set_level(level))
    return var


@automation.register_action(
    "wtn50x5.loop",
    LoopAction,
    cv.Schema({cv.GenerateID(): cv.use_id(WTN50X5Component)}),
)
async def wtn50x5_loop_to_code(config, action_id, template_arg, args):
    parent = await cg.get_variable(config[CONF_ID])
    var = cg.new_Pvariable(action_id, template_arg, parent)
    return var


async def to_code(config):
    cg.add_global(cg.RawExpression('#include "esphome/components/wtn50x5/automation.h"'))
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    data_pin = await cg.gpio_pin_expression(config[CONF_DATA_PIN])
    cg.add(var.set_data_pin(data_pin))

    if CONF_CLK_PIN in config:
        clk_pin = await cg.gpio_pin_expression(config[CONF_CLK_PIN])
        cg.add(var.set_clk_pin(clk_pin))

    if CONF_BUSY_PIN in config:
        busy_pin = await cg.gpio_pin_expression(config[CONF_BUSY_PIN])
        cg.add(var.set_busy_pin(busy_pin))
