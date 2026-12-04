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
#include "Statechart.h"
#include "Statechart_required.h"
#include <string.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DEBOUNCE_MS 30
#define MAX_CMD_LEN 30
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart4;

/* USER CODE BEGIN PV */
Statechart horno;
volatile uint8_t  flag_exti_sw1 = 0;   // la ISR avisa que hubo un flanco
volatile uint32_t t_exti_sw1 = 0;      // instante del flanco (ms)
uint8_t rx_byte;                          // caracter recibido
char rx_buffer[MAX_CMD_LEN];              // comando en armado
uint8_t rx_index = 0;
volatile uint8_t flag_mensaje_listo = 0;  // la ISR avisa: llego un enter
// Servicio temporal: un solo timer (el modelo tiene un unico 'after 2 s')
typedef struct {
    sc_eventid evid;      // identificador que nos dio el modelo
    uint32_t   inicio;    // HAL_GetTick() cuando se pidio
    uint32_t   duracion;  // en ms (2000)
    uint8_t    activo;    // 1 = corriendo, 0 = cancelado o ya vencido
} TimerAviso;
TimerAviso timer_aviso = {0};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_UART4_Init(void);
/* USER CODE BEGIN PFP */
void Actualizar_Salidas(void);
void Procesar_SW1(void);
void Procesar_Mensaje_UART(void);
void Describir_Estado(char *buf, size_t n);
void Reportar_Si_Cambio(void);
void Procesar_Timer(void);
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
  /* USER CODE BEGIN 2 */
  // el modelo se inicializa UNA vez, despues de configurar los perifericos
  statechart_init(&horno);
  statechart_enter(&horno);          // cerrada + MICROONDAS
  Actualizar_Salidas();              // LEDs coherentes con el estado inicial
  HAL_UART_Receive_IT(&huart4, &rx_byte, 1);   // espera el primer caracter
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  Procesar_Mensaje_UART();   // UART -> raise
	  Procesar_SW1();            // SW1  -> raise_modo
	  Procesar_Timer();          // vencimiento del aviso -> raise_time_event
	  Reportar_Si_Cambio();      // si cambio el estado, lo manda por UART
	  Actualizar_Salidas();      // modelo -> LEDs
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
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, LED_MICRO_Pin|LED_AVISO_Pin|LED_GRILL_Pin|LED_IND_MICRO_Pin
                          |LED_IND_GRILL_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : SW1_Pin */
  GPIO_InitStruct.Pin = SW1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(SW1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_MICRO_Pin LED_AVISO_Pin LED_GRILL_Pin LED_IND_MICRO_Pin
                           LED_IND_GRILL_Pin */
  GPIO_InitStruct.Pin = LED_MICRO_Pin|LED_AVISO_Pin|LED_GRILL_Pin|LED_IND_MICRO_Pin
                          |LED_IND_GRILL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI2_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
// El modelo la llama al ENTRAR a 'aviso'. Solo anota; no espera nada.
void statechart_set_timer(Statechart* handle, const sc_eventid evid,
                          const sc_time time_ms, const sc_boolean periodic)
{
    (void)handle; (void)periodic;          // el modelo solo usa un disparo
    timer_aviso.evid     = evid;
    timer_aviso.inicio   = HAL_GetTick();
    timer_aviso.duracion = (uint32_t)time_ms;
    timer_aviso.activo   = 1;
}

// El modelo la llama al SALIR de 'aviso' (por cualquier transicion).
void statechart_unset_timer(Statechart* handle, const sc_eventid evid)
{
    (void)handle;
    if (timer_aviso.evid == evid) {
        timer_aviso.activo = 0;
    }
}

// Super Loop: si el timer esta activo y ya paso el tiempo, avisa al modelo.
void Procesar_Timer(void)
{
    if (timer_aviso.activo &&
        (HAL_GetTick() - timer_aviso.inicio) >= timer_aviso.duracion) {
        timer_aviso.activo = 0;                              // 1) desactivar ANTES
        statechart_raise_time_event(&horno, timer_aviso.evid); // 2) notificar
    }
}
// Refleja las salidas del modelo en los LEDs (Super Loop),
// sin importar de donde vino el evento.
void Actualizar_Salidas(void)
{
    HAL_GPIO_WritePin(LED_MICRO_GPIO_Port, LED_MICRO_Pin,statechart_get_microondas_activo(&horno)    ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_GRILL_GPIO_Port, LED_GRILL_Pin,statechart_get_grill_activo(&horno)         ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_IND_MICRO_GPIO_Port, LED_IND_MICRO_Pin,statechart_get_indicador_microondas(&horno) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_IND_GRILL_GPIO_Port, LED_IND_GRILL_Pin,statechart_get_indicador_grill(&horno)      ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_AVISO_GPIO_Port, LED_AVISO_Pin,statechart_get_aviso_activo(&horno)         ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
// ISR: flanco de bajada en SW1. Solo registra y deshabilita la EXTI
// para que los rebotes no la vuelvan a disparar. No toca el modelo.
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == SW1_Pin) {
        t_exti_sw1 = HAL_GetTick();
        flag_exti_sw1 = 1;
        HAL_NVIC_DisableIRQ(EXTI2_IRQn);
    }
}

void Procesar_SW1(void)
{
    if (flag_exti_sw1 == 1 && (HAL_GetTick() - t_exti_sw1) >= DEBOUNCE_MS) {
        if (HAL_GPIO_ReadPin(SW1_GPIO_Port, SW1_Pin) == GPIO_PIN_RESET) {
            char antes[64], despues[64];
            Describir_Estado(antes, sizeof antes);      // foto antes
            statechart_raise_modo(&horno);              // entrego el evento
            Describir_Estado(despues, sizeof despues);  // foto despues
            if (strcmp(antes, despues) == 0) {
                // el modelo no acepto el cambio de modo (horno funcionando)
                const char *msg = "MODO IGNORADO\r\n";
                HAL_UART_Transmit(&huart4, (uint8_t*)msg, strlen(msg), 100);
            }
            // si cambio, el nuevo estado lo manda Reportar_Si_Cambio()
        }
        flag_exti_sw1 = 0;
        __HAL_GPIO_EXTI_CLEAR_IT(SW1_Pin);
        HAL_NVIC_EnableIRQ(EXTI2_IRQn);
    }
}
// ISR UART4: arma el comando hasta \r o \n. No toca el modelo.
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == UART4) {
        if (rx_index < MAX_CMD_LEN - 1) {
            if (rx_byte == '\r' || rx_byte == '\n') {
                if (rx_index > 0) {
                    rx_buffer[rx_index] = '\0';
                    flag_mensaje_listo = 1;
                    rx_index = 0;
                }
            } else {
                rx_buffer[rx_index++] = rx_byte;
            }
        } else {
            rx_index = 0;                       // comando demasiado largo
        }
        HAL_UART_Receive_IT(&huart4, &rx_byte, 1);
    }
}

// Arma un texto con el estado actual, preguntandole al modelo
void Describir_Estado(char *buf, size_t n)
{
    const char *op;
    if      (statechart_is_state_active(&horno, Statechart_operacion_FUNCIONANDO))
        op = "FUNCIONANDO";
    else if (statechart_is_state_active(&horno, Statechart_operacion_DETENIDO_sub_estadosdetenido_aviso))
        op = "DETENIDO, AVISO ACTIVO";
    else if (statechart_is_state_active(&horno, Statechart_operacion_DETENIDO_sub_estadosdetenido_abierta))
        op = "DETENIDO, PUERTA ABIERTA";
    else
        op = "DETENIDO, PUERTA CERRADA";

    const char *modo = statechart_is_state_active(&horno, Statechart_seleccion_GRILL)
                       ? "GRILL" : "MICROONDAS";
    snprintf(buf, n, "%s | modo %s\r\n", op, modo);
}

// Manda el estado solo cuando cambia (sirve para UART, SW1 y el timer)
void Reportar_Si_Cambio(void)
{
    static char ultimo[64] = "";
    char actual[64];
    Describir_Estado(actual, sizeof actual);
    if (strcmp(actual, ultimo) != 0) {
        HAL_UART_Transmit(&huart4, (uint8_t*)actual, strlen(actual), 100);
        strcpy(ultimo, actual);
    }
}

// Super Loop: comando -> evento. Responde segun como reacciono el modelo.
// Se llama en cada vuelta del Super Loop.
// Si llego un comando por UART, lo convierte en evento del modelo
// y responde segun como reacciono el horno.
void Procesar_Mensaje_UART(void)
{
    // 1) ¿La ISR aviso que llego un comando completo (con enter)?
    //    Si no, no hay nada que hacer.
    if (flag_mensaje_listo == 1) {
        flag_mensaje_listo = 0;          // lo bajo para no procesarlo dos veces

        char antes[64];                  // texto del estado ANTES del evento
        char despues[64];                // texto del estado DESPUES del evento
        uint8_t valido = 1;              // 1 = el comando existe, 0 = no lo conozco

        // 2) Foto del estado antes de tocar el modelo.
        //    Ej: "DETENIDO, PUERTA ABIERTA | modo MICROONDAS"
        Describir_Estado(antes, sizeof antes);

        // 3) Segun el texto recibido, entrego el evento al modelo.
        //    Con @EventDriven, cuando el raise vuelve, la reaccion ya ocurrio.
        if (strcmp(rx_buffer, "SS") == 0) {
            statechart_raise_startStop(&horno);
        }
        else if (strcmp(rx_buffer, "ABRIR") == 0) {
            statechart_raise_abrir_puerta(&horno);
        }
        else if (strcmp(rx_buffer, "CERRAR") == 0) {
            statechart_raise_cerrar_puerta(&horno);
        }
        else {
            valido = 0;                  // texto desconocido: no entrego nada
        }

        // 4) Foto del estado despues del evento.
        Describir_Estado(despues, sizeof despues);

        // 5) Elijo la respuesta comparando las dos fotos:
        char *resp;
        if (valido == 0) {
            // no era ningun comando conocido
            resp = "COMANDO INCORRECTO\r\n";
        }
        else if (strcmp(antes, despues) == 0) {
            // el evento llego, pero el estado quedo IGUAL:
            // el modelo no lo acepto en ese estado
            // (ej: SS con la puerta abierta, ABRIR con la puerta ya abierta)
            resp = "IGNORADO\r\n";
        }
        else {
            // el estado cambio: el modelo acepto el evento
            resp = "OK\r\n";
        }

        // 6) Mando la respuesta al celular.
        HAL_UART_Transmit(&huart4, (uint8_t*)resp, strlen(resp), 100);

        // 7) Limpio el buffer para el proximo comando.
        memset(rx_buffer, 0, MAX_CMD_LEN);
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
