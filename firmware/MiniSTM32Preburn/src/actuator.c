#include "actuator.h"
#include "board.h"

void actuator_init(void)
{
    led_set(LED_COMMAND, false);
}

void actuator_apply(const FollowCommand *cmd)
{
    /*
     * Safety placeholder:
     * Real vehicle IO must be mapped here later after the lower-controller or
     * driver interface is known. This preburn firmware only proves that a valid
     * follow command was parsed.
     */
    if (cmd->brake != 0U) {
        led_set(LED_COMMAND, true);
    } else {
        led_toggle(LED_COMMAND);
    }
}
