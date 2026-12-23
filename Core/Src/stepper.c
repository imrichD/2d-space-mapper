#include "stepper.h"
#include <math.h>

static const uint8_t seq[8][4] = {
    {1,0,0,0},
    {1,1,0,0},
    {0,1,0,0},
    {0,1,1,0},
    {0,0,1,0},
    {0,0,1,1},
    {0,0,0,1},
    {1,0,0,1}
};

static volatile int32_t steps_remaining = 0;
static volatile int8_t  direction = 1;
static volatile int32_t position  = 0;
static uint8_t phase = 0;

static void write_phase(uint8_t p)
{
    HAL_GPIO_WritePin(STEPPER_IN1_GPIO_Port, STEPPER_IN1_Pin, seq[p][0] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN2_GPIO_Port, STEPPER_IN2_Pin, seq[p][1] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN3_GPIO_Port, STEPPER_IN3_Pin, seq[p][2] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN4_GPIO_Port, STEPPER_IN4_Pin, seq[p][3] ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void Stepper_Release(void)
{
    HAL_GPIO_WritePin(STEPPER_IN1_GPIO_Port, STEPPER_IN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN2_GPIO_Port, STEPPER_IN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN3_GPIO_Port, STEPPER_IN3_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN4_GPIO_Port, STEPPER_IN4_Pin, GPIO_PIN_RESET);
}

void Stepper_Init(void)
{
    steps_remaining = 0;
    position = 0;
    phase = 0;
    write_phase(0);
}

void Stepper_Move(int32_t steps)
{
    if (steps == 0) return;

    if (steps > 0) {
        direction = 1;
    } else {
        direction = -1;
        steps = -steps;
    }
    steps_remaining = steps;
}

uint8_t Stepper_IsBusy(void)
{
    return steps_remaining > 0;
}

int32_t Stepper_GetPosition(void)
{
    return position;
}

void Stepper_Tick(void)
{
    if (steps_remaining > 0) {
        phase = (phase + direction) & 0x07;
        write_phase(phase);
        position += direction;
        steps_remaining--;
    }
}

void Stepper_MoveToAngle(float angle_deg)
{
    int32_t target = lroundf(angle_deg * STEPPER_STEPS_PER_REV / 360.0f);
    Stepper_Move(target - position);
}
