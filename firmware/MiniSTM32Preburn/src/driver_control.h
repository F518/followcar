#ifndef DRIVER_CONTROL_H
#define DRIVER_CONTROL_H

#include <stdbool.h>
#include <stdint.h>

#include "protocol.h"

#define DRIVER_PWM_PERIOD 1000U
#define DRIVER_SAFE_MAX_DUTY 200U

#define DRIVER_RC_MIN_US 1000U
#define DRIVER_RC_MID_US 1500U
#define DRIVER_RC_MAX_US 2000U
#define DRIVER_RC_DEADBAND_US 25U

#define DRIVER_GEAR_REVERSE 1U
#define DRIVER_GEAR_NEUTRAL 2U
#define DRIVER_GEAR_DRIVE   3U

typedef struct {
    bool armed;
    bool stop_asserted;
    bool reverse;
    bool source_rc;
    bool source_uart;
    uint16_t duty;
    uint16_t rc_pulse_us;
} DriverStatus;

void driver_control_init(void);
void driver_control_set_armed(bool armed);
bool driver_control_is_armed(void);
void driver_control_stop(void);
void driver_control_apply_rc(uint16_t pulse_us);
void driver_control_apply_uart(const FollowCommand *cmd);
DriverStatus driver_control_get_status(void);

#endif
