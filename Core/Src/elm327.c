#include "elm327.h"

#include "queue.h"
#include <string.h>

#define ELM_LINE_MAX 256

static uint8_t rx_buffer;
static char elm_line[ELM_LINE_MAX];
static uint16_t elm_len = 0;

volatile bool elm_is_ready = true;

Queue elm_queue;

void elm_init()
{
  Queue_Init(&elm_queue);
  HAL_UART_Receive_IT(&ELM_UART, &rx_buffer, 1);

  HAL_Delay(500); // Oczekiwanie na gotowość ELM327

  char response[MAX_MESSAGE_SIZE];

  // Reset ELM327
  ELM_send("ATZ");
  HAL_Delay(1000);
  // Czyść odpowiedzi (wersja ELM327)
  while (elm_get_last_message(response))
    ;

  // Wyłączenie echa
  ELM_send("ATE0");
  HAL_Delay(300);
  // Czyść odpowiedź "OK"
  while (elm_get_last_message(response))
    ;

  // Automatyczne wykrywanie protokołu
  ELM_send("ATSP0");
  HAL_Delay(300);
  // Czyść odpowiedź "OK"
  while (elm_get_last_message(response))
    ;
}

void ELM_send(const char *message)
{
  while (!elm_is_ready)
  {
  }

  HAL_UART_Transmit(&ELM_UART, (uint8_t *)message, strlen(message),
                    HAL_MAX_DELAY);
  HAL_UART_Transmit(&ELM_UART, (uint8_t *)"\r", 1, HAL_MAX_DELAY);
}

bool elm_get_last_message(char *message)
{
  if (!Queue_IsEmpty(&elm_queue))
  {
    return Deque(&elm_queue, message);
  }
  return false;
}

void ELM_OnRxChar(UART_HandleTypeDef *huart)
{
  if (huart == &ELM_UART)
  {
    if (rx_buffer == '>')
    {
      elm_is_ready = true;
      return;
    }
    else if (rx_buffer == '\n' || rx_buffer == '\r')
    {
      if (elm_len > 0)
      {
        elm_line[elm_len] = '\0';
        Enque(&elm_queue, elm_line);
      }
      elm_len = 0;
    }
    else
    {
      if (elm_len < ELM_LINE_MAX - 1)
      {
        elm_line[elm_len++] = rx_buffer;
      }
      else
      {
        elm_len = 0;
      }
    }

    HAL_UART_Receive_IT(&ELM_UART, &rx_buffer, 1);
  }
}

static void clean_string(char *s)
{
  uint8_t length = strlen(s);

  uint8_t j = 0;
  for (uint8_t i = 0; i < length; ++i)
  {
    if (s[i] != ' ' && s[i] != '\r' && s[i] != '\n' && s[i] != '>')
    {
      s[j] = s[i];
      j++;
    }
  }
  s[j] = '\0';
}

static uint8_t asci_to_hex(char c)
{
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  return -1;
}

static bool hex_to_byte(const char *c, uint8_t *out)
{
  uint8_t hi = asci_to_hex(c[0]);
  uint8_t lo = asci_to_hex(c[1]);
  if (hi < 0 || lo < 0)
    return false;
  *out = (uint8_t)((hi << 4) | lo);
  return true;
}

// rpm
bool elm_parse_rpm(char *resp, uint16_t *rpm_out)
{
  clean_string(resp);
  const char *pref = "410C";
  char *p = strstr(resp, pref);
  if (!p)
    return false;
  p += 4;

  uint8_t A, B;
  if (!hex_to_byte(p, &A))
    return false;
  if (!hex_to_byte(p + 2, &B))
    return false;

  *rpm_out = ((A * 256) + B) / 4;
  return true;
}

// km/h
bool elm_parse_speed(char *resp, uint16_t *speed)
{
  clean_string(resp);
  const char *pref = "410D";
  char *p = strstr(resp, pref);
  if (!p)
    return false;
  p += 4;

  uint8_t A;
  if (!hex_to_byte(p, &A))
    return false;

  *speed = A;
  return true;
}

// %
bool elm_parse_engine_load(char *resp, uint16_t *load)
{
  clean_string(resp);
  const char *pref = "4104";
  char *p = strstr(resp, pref);
  if (!p)
    return false;
  p += 4;

  uint8_t A;
  if (!hex_to_byte(p, &A))
    return false;

  *load = (A * 100) / 255;
  return true;
}

// st C
bool elm_parse_coolant_temperature(char *resp, int16_t *temp)
{
  clean_string(resp);
  const char *pref = "4105";
  char *p = strstr(resp, pref);
  if (!p)
    return false;
  p += 4;

  uint8_t A;
  if (!hex_to_byte(p, &A))
    return false;

  *temp = 40 - A;
  return true;
}

// %
bool elm_parse_throttle_position(char *resp, uint16_t *pos)
{
  clean_string(resp);
  const char *pref = "4111";
  char *p = strstr(resp, pref);
  if (!p)
    return false;
  p += 4;

  uint8_t A;
  if (!hex_to_byte(p, &A))
    return false;

  *pos = (A * 100) / 255;
  return true;
}

// %
bool elm_parse_fuel_tank_level(char *resp, uint16_t *level)
{
  clean_string(resp);
  const char *pref = "412F";
  char *p = strstr(resp, pref);
  if (!p)
    return false;
  p += 4;

  uint8_t A;
  if (!hex_to_byte(p, &A))
    return false;

  *level = (A * 100) / 255;
  return true;
}

// st C
bool elm_parse_oil_temperature(char *resp, uint16_t *temp)
{
  clean_string(resp);
  const char *pref = "415C";
  char *p = strstr(resp, pref);
  if (!p)
    return false;
  p += 4;

  uint8_t A;
  if (!hex_to_byte(p, &A))
    return false;

  *temp = 40 - A;
  return true;
}

// L/h
bool elm_parse_fuel_rate(char *resp, float *fuel_rate)
{
  clean_string(resp);
  const char *pref = "415E";
  char *p = strstr(resp, pref);
  if (!p)
    return false;
  p += 4;

  uint8_t A, B;
  if (!hex_to_byte(p, &A))
    return false;
  if (!hex_to_byte(p + 2, &B))
    return false;

  *fuel_rate = (float)((A * 256) + B) / 20.0;
  return true;
}
