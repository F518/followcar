#ifndef ACTUATOR_H
#define ACTUATOR_H

#include "protocol.h"

void actuator_init(void);
void actuator_apply(const FollowCommand *cmd);

#endif
