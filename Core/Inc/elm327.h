#ifndef ELM327_H
#define ELM327_H

#include "main.h"
#include "usart.h"
#include <stdbool.h>

#define ELM_UART huart1

void elm_init();

void ELM_OnRxChar(UART_HandleTypeDef *huart);

void ELM_send(const char *message);

bool elm_get_last_message(char *message);

bool elm_parse_rpm(char *resp, uint16_t *rpm_out);
bool elm_parse_speed(char *resp, uint16_t *speed);
bool elm_parse_engine_load(char *resp, uint16_t *load);
bool elm_parse_coolant_temperature(char *resp, int16_t *temp);
bool elm_parse_throttle_position(char *resp, uint16_t *pos);
bool elm_parse_fuel_tank_level(char *resp, uint16_t *level);
bool elm_parse_oil_temperature(char *resp, uint16_t *temp);
bool elm_parse_fuel_rate(char *resp, float *fuel_rate);

#endif