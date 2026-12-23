/*
 * stepper.h
 *
 *  Created on: 29. 11. 2026
 *      Author: dell
 */

#ifndef INC_STEPPER_H_
#define INC_STEPPER_H_

#include "main.h"
#include <stdint.h>

#define STEPPER_STEPS_PER_REV  4096

void    Stepper_Init(void);
void    Stepper_Move(int32_t steps);
uint8_t Stepper_IsBusy(void);
void    Stepper_Tick(void);
void    Stepper_Release(void);
int32_t Stepper_GetPosition(void);
void    Stepper_MoveToAngle(float angle_deg);

#endif /* INC_STEPPER_H_ */
