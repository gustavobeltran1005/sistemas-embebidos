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
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "FreeRTOS.h"
#include "queue.h"
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define MAX_CMD_LEN        30
#define TIEMPO_DEFAULT     90      // 01.30 al arrancar
#define TIEMPO_MAX         5999    // 99.59
#define BUZZER_DUTY_ON     100     // 50% de Period (199) -> suena
#define BUZZER_DUTY_OFF    0       // 0% -> silencio
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim9;

UART_HandleTypeDef huart4;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */

// cola donde la ISR de la UART deja los bytes que llegan
QueueHandle_t colaUARTHandle;
uint8_t rx_byte;

const uint8_t numeros_7_segmentos[10] = {
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01100111  // 9
};

// variables que usan las tareas
volatile uint16_t tiempo_restante      = TIEMPO_DEFAULT;
volatile uint16_t tiempo_inicial       = TIEMPO_DEFAULT; // último valor de SET
volatile uint8_t  cronometro_corriendo = 0;
volatile uint8_t  alarma_activa        = 0;
volatile uint8_t  notificar_alarma     = 0; // pedido a la tarea UART de enviar "ALARMA"
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_UART4_Init(void);
static void MX_TIM9_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */
void vTareaDisplay(void *argument);
void vTareaTemporizador(void *argument);
void vTareaBotones(void *argument);
void vTareaUART(void *argument);

void Seleccionar_Display_Fisico(uint8_t numero_de_display);
void Enviar_Bits_A_Segmentos(uint8_t mapa_de_bits);
void Encender_Alarma(void);
void Apagar_Alarma(void);
void Accion_Reset(void);
static void UART_Enviar(const char *texto);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_UART4_Init();
  MX_TIM9_Init();
  /* USER CODE BEGIN 2 */

  // el PWM del buzzer queda siempre andando, se prende/apaga con el duty
  HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_2);
  __HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, BUZZER_DUTY_OFF);

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  // cola de 32 bytes para la recepcion por UART
  colaUARTHandle = xQueueCreate(32, sizeof(uint8_t));
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  // display con prioridad alta para que no parpadee
  const osThreadAttr_t attrDisplay = { .name = "Display", .priority = osPriorityAboveNormal, .stack_size = 128 * 4 };
  osThreadNew(vTareaDisplay, NULL, &attrDisplay);

  // temporizador con la mas alta, corre una vez por segundo
  const osThreadAttr_t attrTimer = { .name = "Timer", .priority = osPriorityHigh, .stack_size = 128 * 4 };
  osThreadNew(vTareaTemporizador, NULL, &attrTimer);

  // botones, polling cada 10 ms
  const osThreadAttr_t attrBotones = { .name = "Botones", .priority = osPriorityNormal, .stack_size = 128 * 4 };
  osThreadNew(vTareaBotones, NULL, &attrBotones);

  // UART con mas stack porque usa snprintf y sscanf
  const osThreadAttr_t attrUART = { .name = "UART", .priority = osPriorityNormal, .stack_size = 256 * 4 };
  osThreadNew(vTareaUART, NULL, &attrUART);

  // la recepcion arranca despues de crear la cola
  HAL_UART_Receive_IT(&huart4, &rx_byte, 1);
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM9 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM9_Init(void)
{

  /* USER CODE BEGIN TIM9_Init 0 */

  /* USER CODE END TIM9_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM9_Init 1 */
  // 16 MHz / (79+1) / (199+1) = 1 kHz de PWM para el buzzer
  /* USER CODE END TIM9_Init 1 */
  htim9.Instance = TIM9;
  htim9.Init.Prescaler = 79;
  htim9.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim9.Init.Period = 199;
  htim9.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim9.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim9) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim9, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim9) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 100;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim9, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM9_Init 2 */

  /* USER CODE END TIM9_Init 2 */
  HAL_TIM_MspPostInit(&htim9);

}

/**
  * @brief UART4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART4_Init(void)
{

  /* USER CODE BEGIN UART4_Init 0 */

  /* USER CODE END UART4_Init 0 */

  /* USER CODE BEGIN UART4_Init 1 */

  /* USER CODE END UART4_Init 1 */
  huart4.Instance = UART4;
  huart4.Init.BaudRate = 115200;
  huart4.Init.WordLength = UART_WORDLENGTH_8B;
  huart4.Init.StopBits = UART_STOPBITS_1;
  huart4.Init.Parity = UART_PARITY_NONE;
  huart4.Init.Mode = UART_MODE_TX_RX;
  huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart4.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART4_Init 2 */

  /* USER CODE END UART4_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, BIT_0_Pin|BIT_1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, SEG_B_Pin|SEG_D_Pin|SEG_PD_Pin|SEG_C_Pin
                          |SEG_G_Pin|SEG_E_Pin|SEG_A_Pin|SEG_F_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : BIT_0_Pin BIT_1_Pin */
  GPIO_InitStruct.Pin = BIT_0_Pin|BIT_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : SW1_Pin SW2_Pin */
  GPIO_InitStruct.Pin = SW1_Pin|SW2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : SEG_B_Pin SEG_D_Pin SEG_PD_Pin SEG_C_Pin
                           SEG_G_Pin SEG_E_Pin SEG_A_Pin SEG_F_Pin */
  GPIO_InitStruct.Pin = SEG_B_Pin|SEG_D_Pin|SEG_PD_Pin|SEG_C_Pin
                          |SEG_G_Pin|SEG_E_Pin|SEG_A_Pin|SEG_F_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

// Solo la usa la tarea UART, asi no hay dos tareas transmitiendo a la vez
static void UART_Enviar(const char *texto)
{
    HAL_UART_Transmit(&huart4, (uint8_t*)texto, strlen(texto), 100);
}

// Prende el buzzer y le avisa a la tarea UART que mande "ALARMA"
void Encender_Alarma(void)
{
    if (alarma_activa == 0) {
        alarma_activa = 1;
        __HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, BUZZER_DUTY_ON);
        notificar_alarma = 1;
    }
}

// Apaga el buzzer
void Apagar_Alarma(void)
{
    if (alarma_activa == 1) {
        alarma_activa = 0;
        __HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, BUZZER_DUTY_OFF);
    }
}

// Reset (lo usan SW2 y el comando RESET): frena, apaga la alarma y vuelve a 01.30
void Accion_Reset(void)
{
    cronometro_corriendo = 0;
    Apagar_Alarma();
    tiempo_inicial  = TIEMPO_DEFAULT;   // 90 s
    tiempo_restante = TIEMPO_DEFAULT;
}

// Elige el display con el decodificador (PC0 = bit 0, PC2 = bit 1)
void Seleccionar_Display_Fisico(uint8_t numero_de_display)
{
    HAL_GPIO_WritePin(GPIOC, BIT_0_Pin, (numero_de_display & 0b01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, BIT_1_Pin, (numero_de_display & 0b10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

// Escribe el patron en los segmentos, bit 0 = a ... bit 7 = punto
void Enviar_Bits_A_Segmentos(uint8_t mapa_de_bits)
{
    // apago todo primero
    HAL_GPIO_WritePin(GPIOD, SEG_A_Pin|SEG_B_Pin|SEG_C_Pin|SEG_D_Pin|
                             SEG_E_Pin|SEG_F_Pin|SEG_G_Pin|SEG_PD_Pin, GPIO_PIN_RESET);

    // prendo los segmentos que tienen el bit en 1
    if (mapa_de_bits & 0b00000001) HAL_GPIO_WritePin(GPIOD, SEG_A_Pin,  GPIO_PIN_SET);
    if (mapa_de_bits & 0b00000010) HAL_GPIO_WritePin(GPIOD, SEG_B_Pin,  GPIO_PIN_SET);
    if (mapa_de_bits & 0b00000100) HAL_GPIO_WritePin(GPIOD, SEG_C_Pin,  GPIO_PIN_SET);
    if (mapa_de_bits & 0b00001000) HAL_GPIO_WritePin(GPIOD, SEG_D_Pin,  GPIO_PIN_SET);
    if (mapa_de_bits & 0b00010000) HAL_GPIO_WritePin(GPIOD, SEG_E_Pin,  GPIO_PIN_SET);
    if (mapa_de_bits & 0b00100000) HAL_GPIO_WritePin(GPIOD, SEG_F_Pin,  GPIO_PIN_SET);
    if (mapa_de_bits & 0b01000000) HAL_GPIO_WritePin(GPIOD, SEG_G_Pin,  GPIO_PIN_SET);
    if (mapa_de_bits & 0b10000000) HAL_GPIO_WritePin(GPIOD, SEG_PD_Pin, GPIO_PIN_SET);
}

// Tarea display: cada 5 ms muestra un digito (MM.SS)
void vTareaDisplay(void *argument)
{
    uint8_t display_activo = 0;
    uint8_t buffer_display[4];
    uint32_t tick_ref = osKernelGetTickCount();

    for (;;) {
        uint16_t t = tiempo_restante;   // copia para no leerla dos veces
        uint8_t minutos  = t / 60;
        uint8_t segundos = t % 60;

        buffer_display[0] = numeros_7_segmentos[segundos % 10];
        buffer_display[1] = numeros_7_segmentos[segundos / 10];
        buffer_display[2] = numeros_7_segmentos[minutos % 10] | 0b10000000; // punto MM.SS
        buffer_display[3] = numeros_7_segmentos[minutos / 10];

        Seleccionar_Display_Fisico(display_activo);
        Enviar_Bits_A_Segmentos(buffer_display[display_activo]);

        display_activo++;
        if (display_activo > 3) display_activo = 0;

        // osDelayUntil para que el periodo sea fijo
        tick_ref += pdMS_TO_TICKS(5);
        osDelayUntil(tick_ref);
    }
}

// Tarea temporizador: descuenta 1 s. Con osDelayUntil no se acumula error
void vTareaTemporizador(void *argument)
{
    uint32_t tick_ref = osKernelGetTickCount();

    for (;;) {
        if (cronometro_corriendo == 1 && tiempo_restante > 0) {
            tiempo_restante--;

            if (tiempo_restante == 0) {
                cronometro_corriendo = 0;
                Encender_Alarma();
            }
        }

        tick_ref += pdMS_TO_TICKS(1000);
        osDelayUntil(tick_ref);
    }
}

// Tarea botones: polling cada 10 ms con antirrebote
// SW1 = start/pause, SW2 = reset
void vTareaBotones(void *argument)
{
    GPIO_PinState estado_sw1_ant = GPIO_PIN_SET;
    GPIO_PinState estado_sw2_ant = GPIO_PIN_SET;

    for (;;) {
        GPIO_PinState estado_sw1 = HAL_GPIO_ReadPin(GPIOA, SW1_Pin);
        GPIO_PinState estado_sw2 = HAL_GPIO_ReadPin(GPIOA, SW2_Pin);

        // SW1: flanco de bajada, espero 30 ms y confirmo
        if (estado_sw1 == GPIO_PIN_RESET && estado_sw1_ant == GPIO_PIN_SET) {
            osDelay(pdMS_TO_TICKS(30));
            if (HAL_GPIO_ReadPin(GPIOA, SW1_Pin) == GPIO_PIN_RESET) {
                if (cronometro_corriendo == 1) {
                    cronometro_corriendo = 0;                       // pausa
                } else if (alarma_activa == 0 && tiempo_restante > 0) {
                    cronometro_corriendo = 1;                       // arranca
                }
            }
        }

        // SW2: reset, solo si esta en pausa
        if (estado_sw2 == GPIO_PIN_RESET && estado_sw2_ant == GPIO_PIN_SET) {
            osDelay(pdMS_TO_TICKS(30));
            if (HAL_GPIO_ReadPin(GPIOA, SW2_Pin) == GPIO_PIN_RESET) {
                if (cronometro_corriendo == 0) {
                    Accion_Reset();
                }
            }
        }

        // guardo el estado actual para detectar el proximo flanco
        estado_sw1_ant = HAL_GPIO_ReadPin(GPIOA, SW1_Pin);
        estado_sw2_ant = HAL_GPIO_ReadPin(GPIOA, SW2_Pin);

        osDelay(pdMS_TO_TICKS(10));
    }
}

// Callback de recepcion: mete el byte en la cola y vuelve a habilitar la recepcion
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == UART4) {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        xQueueSendFromISR(colaUARTHandle, &rx_byte, &xHigherPriorityTaskWoken);
        HAL_UART_Receive_IT(&huart4, &rx_byte, 1);

    }
}

// Tarea UART: arma el comando hasta \r o \n y lo interpreta
// (SET, START, PAUSE, RESET, STATUS). Tambien manda el aviso de ALARMA.
void vTareaUART(void *argument)
{
    char buffer_comando[MAX_CMD_LEN];
    uint8_t indice = 0;
    uint8_t byte_recibido;

    for (;;) {
        // timeout de 20 ms para revisar el aviso de alarma aunque no llegue nada
        if (xQueueReceive(colaUARTHandle, &byte_recibido, pdMS_TO_TICKS(20)) == pdPASS) {

            if (byte_recibido == '\r' || byte_recibido == '\n') {
                if (indice > 0) {
                    buffer_comando[indice] = '\0';

                    // START
                    if (strcmp(buffer_comando, "START") == 0) {
                        if (alarma_activa == 0 && tiempo_restante > 0) {
                            cronometro_corriendo = 1;
                            UART_Enviar("OK\r\n");
                        } else {
                            UART_Enviar("ERROR\r\n");
                        }
                    }
                    // PAUSE
                    else if (strcmp(buffer_comando, "PAUSE") == 0) {
                        cronometro_corriendo = 0;
                        UART_Enviar("OK\r\n");
                    }
                    // RESET (solo en pausa)
                    else if (strcmp(buffer_comando, "RESET") == 0) {
                        if (cronometro_corriendo == 0) {
                            Accion_Reset();
                            UART_Enviar("OK\r\n");
                        } else {
                            UART_Enviar("ERROR: DEBE PAUSAR\r\n");
                        }
                    }
                    // SET <segundos>
                    else if (strncmp(buffer_comando, "SET ", 4) == 0) {
                        int valor;
                        if (sscanf(buffer_comando, "SET %d", &valor) == 1 &&
                            valor >= 0 && valor <= TIEMPO_MAX) {
                            cronometro_corriendo = 0;
                            Apagar_Alarma();
                            tiempo_inicial  = (uint16_t)valor;
                            tiempo_restante = (uint16_t)valor;
                            UART_Enviar("OK\r\n");
                        } else {
                            UART_Enviar("ERROR\r\n");
                        }
                    }
                    // STATUS: estado y tiempo
                    else if (strcmp(buffer_comando, "STATUS") == 0) {
                        char respuesta[32];
                        const char *estado;
                        uint16_t t = tiempo_restante;

                        if (alarma_activa == 1)             estado = "ALARMA";
                        else if (cronometro_corriendo == 1) estado = "CORRIENDO";
                        else if (t == tiempo_inicial)       estado = "STOP";
                        else                                estado = "PAUSADO";

                        snprintf(respuesta, sizeof(respuesta), "%s %02u.%02u\r\n",
                                 estado, (unsigned)(t / 60), (unsigned)(t % 60));
                        UART_Enviar(respuesta);
                    }
                    // comando desconocido
                    else {
                        UART_Enviar("ERROR\r\n");
                    }

                    indice = 0;
                    memset(buffer_comando, 0, MAX_CMD_LEN);
                }
            } else {
                if (indice < MAX_CMD_LEN - 1) {
                    buffer_comando[indice++] = (char)byte_recibido;
                } else {
                    // comando muy largo, lo descarto
                    indice = 0;
                }
            }
        }

        // aviso de alarma que pidio la tarea temporizador
        if (notificar_alarma == 1) {
            notificar_alarma = 0;
            UART_Enviar("ALARMA\r\n");
        }
    }
}
/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  // no se usa
  for(;;)
  {
    osDelay(1000);
  }
  /* USER CODE END 5 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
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
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
