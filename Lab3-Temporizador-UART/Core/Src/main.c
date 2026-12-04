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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdbool.h"
#include "string.h"
#include "stdio.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define  mascarabit0 0b01         // bit 0 del numero de display -> PC0
#define  mascarabit1 0b10         // bit 1 del numero de display -> PC2
#define MAX_CMD_LEN 30            // largo maximo de un comando por UART
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim9;

UART_HandleTypeDef huart4;

/* USER CODE BEGIN PV */

// UART
uint8_t rx_byte;                     // caracter recibido (se recibe de a uno)
char rx_buffer[MAX_CMD_LEN];         // aca se va armando el comando
uint8_t rx_index = 0;                // posicion actual en rx_buffer
volatile uint8_t flag_mensaje_listo = 0; // la ISR lo pone en 1 cuando llega un enter

// eventos que puede procesar el main
typedef enum {
    EVENTO_NINGUNO,
    EVENTO_START_PAUSE,
    EVENTO_RESET,
    EVENTO_SET,
    EVENTO_STATUS,
    EVENTO_TICK_1S
} Evento_t;

Evento_t evento_actual = EVENTO_NINGUNO; // evento pendiente
uint16_t nuevo_tiempo_set = 0;           // valor que llega con "SET n" (en segundos)

// banderas que levanta la interrupcion EXTI de cada pulsador
volatile uint8_t flag_exti_sw1 = 0;
volatile uint8_t flag_exti_sw2 = 0;

// cuentan de a 10 ms para el antirrebote
uint8_t contador_debounce_sw1 = 0;
uint8_t contador_debounce_sw2 = 0;

// patrones de 7 segmentos: bit0 = a ... bit6 = g, bit7 = punto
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

// compartidas con la interrupcion del TIM2 (por eso volatile)
volatile uint8_t buffer_display[4] = {0, 0, 0, 0}; // lo que muestra cada display D0..D3
volatile uint8_t display_activo = 0;               // display que se refresca ahora
volatile uint8_t flag_10ms = 0;                    // avisa al main que pasaron 10 ms
volatile uint8_t ticks_2ms = 0;                    // cuenta interrupciones de 2 ms

uint8_t cronometro_corriendo = 0;  // 1 = descontando, 0 = pausado
uint16_t tiempo_restante = 90;     // en segundos, arranca en 01.30
uint8_t contador_1_segundo = 0;    // cuenta de a 10 ms hasta llegar a 1 s
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
static void MX_UART4_Init(void);
static void MX_TIM9_Init(void);
/* USER CODE BEGIN PFP */
void Seleccionar_Display_Fisico(uint8_t numero_de_display);
void Enviar_Bits_A_Segmentos(uint8_t mapa_de_bits);
void Procesar_Mensaje_UART(void);
void Actualizar_Base_Tiempo(void);
void Procesar_Botones(void);
void Ejecutar_Maquina_Eventos(void);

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
  MX_TIM2_Init();
  MX_UART4_Init();
  MX_TIM9_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim2);              // multiplexado cada 2 ms

  HAL_UART_Receive_IT(&huart4, &rx_byte, 1);  // queda esperando el primer caracter
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

	while (1)
	{
		// si llego un comando completo por UART lo paso a evento
		Procesar_Mensaje_UART();

		// cada 10 ms: base de 1 s, display y antirrebote
		if (flag_10ms == 1) {
			flag_10ms = 0;

			Actualizar_Base_Tiempo();
			Procesar_Botones();
		}

		// ejecuta el evento pendiente (si hay)
		Ejecutar_Maquina_Eventos();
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
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 199;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 159;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, BIT_0_Pin|BIT_1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, SEG_B_Pin|SEG_D_Pin|PD_Pin|SEG_C_Pin
                          |SEG_G_Pin|SEG_E_Pin|SEG_A_Pin|SEG_F_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : BIT_0_Pin BIT_1_Pin */
  GPIO_InitStruct.Pin = BIT_0_Pin|BIT_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : SW1_Pin SW2_Pin */
  GPIO_InitStruct.Pin = SW1_Pin|SW2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : SEG_B_Pin SEG_D_Pin PD_Pin SEG_C_Pin
                           SEG_G_Pin SEG_E_Pin SEG_A_Pin SEG_F_Pin */
  GPIO_InitStruct.Pin = SEG_B_Pin|SEG_D_Pin|PD_Pin|SEG_C_Pin
                          |SEG_G_Pin|SEG_E_Pin|SEG_A_Pin|SEG_F_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI2_IRQn);

  HAL_NVIC_SetPriority(EXTI4_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

// Se llama cada vez que llega un caracter por UART4.
// Va guardando en rx_buffer hasta que llega \r o \n, ahi avisa al main.
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == UART4) {

        if (rx_index < MAX_CMD_LEN - 1) {

            if (rx_byte == '\r' || rx_byte == '\n') {
                if (rx_index > 0) {             // ignoro enters sueltos
                    rx_buffer[rx_index] = '\0'; // cierro el string
                    flag_mensaje_listo = 1;
                    rx_index = 0;
                }
            }
            else {
                rx_buffer[rx_index] = rx_byte;
                rx_index++;
            }
        }
        else {
            // comando demasiado largo, lo descarto
            rx_index = 0;
        }

        // hay que volver a pedir la recepcion para el proximo caracter
        HAL_UART_Receive_IT(&huart4, &rx_byte, 1);
    }
}

// Selecciona uno de los 4 displays con el decodificador (PC0 = bit 0, PC2 = bit 1)
void Seleccionar_Display_Fisico(uint8_t numero_de_display) {
	HAL_GPIO_WritePin(GPIOC, BIT_0_Pin, (numero_de_display & mascarabit0) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOC, BIT_1_Pin, (numero_de_display & mascarabit1) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

// Escribe el patron en los segmentos. Como los pines del puerto D no estan
// en orden (a = PD14, b = PD8, ...) los escribo uno por uno.
void Enviar_Bits_A_Segmentos(uint8_t mapa_de_bits) {
	// apago todo primero
	HAL_GPIO_WritePin(GPIOD, SEG_A_Pin|SEG_B_Pin|SEG_C_Pin|SEG_D_Pin|
			SEG_E_Pin|SEG_F_Pin|SEG_G_Pin|PD_Pin, GPIO_PIN_RESET);

	// prendo los que tienen el bit en 1
	if(mapa_de_bits & 0b00000001) HAL_GPIO_WritePin(GPIOD, SEG_A_Pin, GPIO_PIN_SET);
	if(mapa_de_bits & 0b00000010) HAL_GPIO_WritePin(GPIOD, SEG_B_Pin, GPIO_PIN_SET);
	if(mapa_de_bits & 0b00000100) HAL_GPIO_WritePin(GPIOD, SEG_C_Pin, GPIO_PIN_SET);
	if(mapa_de_bits & 0b00001000) HAL_GPIO_WritePin(GPIOD, SEG_D_Pin, GPIO_PIN_SET);
	if(mapa_de_bits & 0b00010000) HAL_GPIO_WritePin(GPIOD, SEG_E_Pin, GPIO_PIN_SET);
	if(mapa_de_bits & 0b00100000) HAL_GPIO_WritePin(GPIOD, SEG_F_Pin, GPIO_PIN_SET);
	if(mapa_de_bits & 0b01000000) HAL_GPIO_WritePin(GPIOD, SEG_G_Pin, GPIO_PIN_SET);
	if(mapa_de_bits & 0b10000000) HAL_GPIO_WritePin(GPIOD, PD_Pin,    GPIO_PIN_SET);
}

// Interrupcion de TIM2 cada 2 ms.
// Refresca un solo display por vez y cada 5 interrupciones marca 10 ms.
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
	if (htim->Instance == TIM2) {

		// multiplexado
		Seleccionar_Display_Fisico(display_activo);
		Enviar_Bits_A_Segmentos(buffer_display[display_activo]);

		display_activo++;
		if (display_activo > 3) display_activo = 0;

		// base de 10 ms (5 x 2 ms)
		ticks_2ms++;
		if (ticks_2ms >= 5) {
			flag_10ms = 1;
			ticks_2ms = 0;
		}
	}
}

// Flanco de bajada en SW1 (PA2) o SW2 (PA4).
// Solo levanto la bandera y deshabilito esa interrupcion para que los rebotes
// no la vuelvan a disparar. La confirmacion se hace en Procesar_Botones().
void  HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){

	if (GPIO_Pin == SW1_Pin) {
		flag_exti_sw1 = 1;
		HAL_NVIC_DisableIRQ(EXTI2_IRQn);
	}
	if (GPIO_Pin == SW2_Pin) {
		flag_exti_sw2 = 1;
		HAL_NVIC_DisableIRQ(EXTI4_IRQn);
	}
}

// Compara el comando recibido con los conocidos y genera el evento
void Procesar_Mensaje_UART(void) {
    if (flag_mensaje_listo == 1) {
        flag_mensaje_listo = 0;

        if (strcmp(rx_buffer, "START") == 0 || strcmp(rx_buffer, "PAUSE") == 0) {
            evento_actual = EVENTO_START_PAUSE;
        }
        else if (strcmp(rx_buffer, "RESET") == 0) {
            evento_actual = EVENTO_RESET;
        }
        else if (strcmp(rx_buffer, "STATUS") == 0) {
            evento_actual = EVENTO_STATUS;
        }
        else if (strncmp(rx_buffer, "SET ", 4) == 0) {
            int valor_extraido;
            // saco el numero que viene despues de "SET "
            if (sscanf(rx_buffer, "SET %d", &valor_extraido) == 1) {
                // maximo 99:59 = 5999 s, que es lo que entra en MM.SS
                if (valor_extraido >= 0 && valor_extraido <= 5999) {
                    nuevo_tiempo_set = valor_extraido;
                    evento_actual = EVENTO_SET;
                } else {
                    HAL_UART_Transmit(&huart4, (uint8_t*)"ERROR RANGO\r\n", 13, 100);
                }
            }
        }
        else {
            HAL_UART_Transmit(&huart4, (uint8_t*)"COMANDO INCORRECTO\r\n", 11, 100);
        }

        // limpio el buffer para el proximo comando
        memset(rx_buffer, 0, MAX_CMD_LEN);
    }
}

// Se llama cada 10 ms. Cada 100 llamadas (1 s) genera el evento de tick
// y ademas pasa tiempo_restante a MM.SS en el buffer del display.
void Actualizar_Base_Tiempo(void) {
    contador_1_segundo++;
    if (contador_1_segundo >= 100) {
        contador_1_segundo = 0;

        // solo si no hay otro evento pendiente
        if (evento_actual == EVENTO_NINGUNO) {
            evento_actual = EVENTO_TICK_1S;
        }
    }

    uint8_t minutos_mostrar = tiempo_restante / 60;
    uint8_t segundos_mostrar = tiempo_restante % 60;

    buffer_display[0] = numeros_7_segmentos[segundos_mostrar % 10];              // unidad seg
    buffer_display[1] = numeros_7_segmentos[segundos_mostrar / 10];              // decena seg
    buffer_display[2] = numeros_7_segmentos[minutos_mostrar % 10] | 0b10000000;  // unidad min + punto
    buffer_display[3] = numeros_7_segmentos[minutos_mostrar / 10];               // decena min
}

// Antirrebote: despues de que salta el EXTI espero 30 ms (3 x 10 ms) y leo el pin
// Si sigue en 0 la pulsacion es valida. Despues limpio el flag pendiente del EXTI (los rebotes lo pudieron dejar en 1) y lo vuelvo a habilitar.

void Procesar_Botones(void) {
    // SW1: start / pause
    if (flag_exti_sw1 == 1) {
        contador_debounce_sw1++;
        if (contador_debounce_sw1 >= 3) {
            if (HAL_GPIO_ReadPin(GPIOA, SW1_Pin) == GPIO_PIN_RESET) {
                evento_actual = EVENTO_START_PAUSE;
            }
            flag_exti_sw1 = 0;
            contador_debounce_sw1 = 0;
            __HAL_GPIO_EXTI_CLEAR_IT(SW1_Pin);
            HAL_NVIC_EnableIRQ(EXTI2_IRQn);
        }
    }

    // SW2: reset
    if (flag_exti_sw2 == 1 ) {
        contador_debounce_sw2++;
        if (contador_debounce_sw2 >= 3) {
            if (HAL_GPIO_ReadPin(GPIOA, SW2_Pin) == GPIO_PIN_RESET) {
                evento_actual = EVENTO_RESET;
            }
            flag_exti_sw2 = 0;
            contador_debounce_sw2 = 0;
            __HAL_GPIO_EXTI_CLEAR_IT(SW2_Pin);
            HAL_NVIC_EnableIRQ(EXTI4_IRQn);
        }
    }
}

// Ejecuta el evento pendiente. Todas las acciones pasan por aca, vengan
// de la UART, de los pulsadores o del tick de 1 s.
void Ejecutar_Maquina_Eventos(void) {
    if (evento_actual != EVENTO_NINGUNO) {

        switch (evento_actual) {

            case EVENTO_START_PAUSE:
                cronometro_corriendo = !cronometro_corriendo;
                HAL_UART_Transmit(&huart4, (uint8_t*)("OK\n"), strlen("OK\n"), 100);
                break;

            case EVENTO_RESET:
                cronometro_corriendo = 0;
                tiempo_restante = 90;      // vuelve a 01.30
                // apago el buzzer por si estaba sonando
                HAL_TIM_PWM_Stop(&htim9,TIM_CHANNEL_2);
                HAL_UART_Transmit(&huart4, (uint8_t*)("OK\n"), strlen("OK\n"), 100);
                break;

            case EVENTO_SET:
                tiempo_restante = nuevo_tiempo_set;
                cronometro_corriendo = 0;  // queda en pausa despues de cargar el tiempo
                HAL_UART_Transmit(&huart4, (uint8_t*)("OK\n"), strlen("OK\n"), 100);
                break;

            case EVENTO_STATUS:
                {
                    char msg_status[25];
                    // mando el tiempo como MM.SS
                    sprintf(msg_status, "TIEMPO: %02d.%02d\r\n", tiempo_restante / 60, tiempo_restante % 60);
                    HAL_UART_Transmit(&huart4, (uint8_t*)msg_status, strlen(msg_status), 100);
                    HAL_UART_Transmit(&huart4, (uint8_t*)("OK\n"), strlen("OK\n"), 100);
                }
                break;

            case EVENTO_TICK_1S:  // llega cada 1 s
                if (cronometro_corriendo == 1) {
                    if (tiempo_restante > 0) {
                        tiempo_restante--;
                    } else {
                        // llego a 00.00: freno, aviso por UART y suena el buzzer
                        cronometro_corriendo = 0;
                        HAL_UART_Transmit(&huart4, (uint8_t*)"ALARMA\r\n", 8, 100);
                        HAL_TIM_PWM_Start(&htim9,TIM_CHANNEL_2);
                    }
                }
                break;

            default:
                break;
        }

        // evento atendido
        evento_actual = EVENTO_NINGUNO;
    }
}
/* USER CODE END 4 */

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
