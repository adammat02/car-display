/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "usart.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "elm327.h"
#include "queue.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define MAX_LENGTH 100
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static char rx_buffer[MAX_LENGTH];
static uint8_t uart_rx_buffer;
static uint32_t line_length = 0;
volatile uint8_t is_recived = 0;

Queue queue;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int __io_putchar(int ch) {
  HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
  return 1;
}

void line_append(uint8_t ch, Queue *queue) {
  if (ch == '\n' || ch == '\r') {
    rx_buffer[line_length] = '\0';
    line_length = 0;
    Enque(queue, rx_buffer);
  } else {
    if (line_length < MAX_LENGTH) {
      rx_buffer[line_length++] = ch;
    } else {
      line_length = 0;
      rx_buffer[0] = '\0';
    }
  }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
  ELM_OnRxChar(huart);

  if (huart == &huart2) {
    line_append(uart_rx_buffer, &queue);
    HAL_UART_Receive_IT(&huart2, &uart_rx_buffer, 1);
  }
}

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick.
   */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  HAL_UART_Receive_IT(&huart2, &uart_rx_buffer, 1);
  Queue_Init(&queue);
  elm_init();

  /* USER CODE END 2 */

  /* Initialize leds */
  BSP_LED_Init(LED_GREEN);

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  char message[MAX_MESSAGE_SIZE];
  char elm_response[MAX_MESSAGE_SIZE];
  uint16_t value_u16;
  int16_t value_i16;

  printf("System gotowy. Dostepne komendy: speed, rpm, load, temp, throttle, "
         "fuel\n");

  while (1) {
    /* Odbieranie komend z terminala (UART2) */
    if (!Queue_IsEmpty(&queue)) {
      Deque(&queue, message);
      printf("Komenda: %s\n", message);

      if (strcmp(message, "speed") == 0) {
        ELM_send("010D");
        HAL_Delay(200);
        if (elm_get_last_message(elm_response)) {
          if (elm_parse_speed(elm_response, &value_u16)) {
            printf("Predkosc: %d km/h\n", value_u16);
          } else {
            printf("Blad parsowania\n");
          }
        } else {
          printf("Brak odpowiedzi\n");
        }
      } else if (strcmp(message, "rpm") == 0) {
        ELM_send("010C");
        HAL_Delay(200);
        if (elm_get_last_message(elm_response)) {
          if (elm_parse_rpm(elm_response, &value_u16)) {
            printf("Obroty: %d RPM\n", value_u16);
          } else {
            printf("Blad parsowania\n");
          }
        } else {
          printf("Brak odpowiedzi\n");
        }
      } else if (strcmp(message, "load") == 0) {
        ELM_send("0104");
        HAL_Delay(200);
        if (elm_get_last_message(elm_response)) {
          if (elm_parse_engine_load(elm_response, &value_u16)) {
            printf("Obciazenie silnika: %d%%\n", value_u16);
          } else {
            printf("Blad parsowania\n");
          }
        } else {
          printf("Brak odpowiedzi\n");
        }
      } else if (strcmp(message, "temp") == 0) {
        ELM_send("0105");
        HAL_Delay(200);
        if (elm_get_last_message(elm_response)) {
          if (elm_parse_coolant_temperature(elm_response, &value_i16)) {
            printf("Temperatura chlodzenia: %d C\n", value_i16);
          } else {
            printf("Blad parsowania\n");
          }
        } else {
          printf("Brak odpowiedzi\n");
        }
      } else if (strcmp(message, "throttle") == 0) {
        ELM_send("0111");
        HAL_Delay(200);
        if (elm_get_last_message(elm_response)) {
          if (elm_parse_throttle_position(elm_response, &value_u16)) {
            printf("Pozycja przepustnicy: %d%%\n", value_u16);
          } else {
            printf("Blad parsowania\n");
          }
        } else {
          printf("Brak odpowiedzi\n");
        }
      } else if (strcmp(message, "fuel") == 0) {
        ELM_send("012F");
        HAL_Delay(200);
        if (elm_get_last_message(elm_response)) {
          if (elm_parse_fuel_tank_level(elm_response, &value_u16)) {
            printf("Poziom paliwa: %d%%\n", value_u16);
          } else {
            printf("Blad parsowania\n");
          }
        } else {
          printf("Brak odpowiedzi\n");
        }
      } else {
        printf("Nieznana komenda. Dostepne: speed, rpm, load, temp, throttle, "
               "fuel\n");
      }
    }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
   */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */

/**
 * @}
 */

/**
 * @}
 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state
   */
  __disable_irq();
  while (1) {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line) {
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line
     number, ex: printf("Wrong parameters value: file %s on line %d\r\n",
     file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
