/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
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
#include <stdlib.h>
#include "read_uid.h"
#include "net.h"
#include "net_start.h"
#include "net_operate.h"
#include "sht31.h"
#include "monitor.h"
#include "crc_check.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define UART_CMD_LEN 1
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

I2C_HandleTypeDef hi2c1;

RTC_HandleTypeDef hrtc;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim2;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
LoRa myLoRa;
uint8_t receive_data[NUMBER_OF_RECEIVE_BYTE];
Node_t my_node;
volatile uint8_t new_data_arrived = 0;
uint8_t uid;
NetFrame_t frame_received;
NetFrame_t frame_send;
NetFrame_t frame_broadcast;
NetFrame_t frame_accept;
NetFrame_t frame_join;
uint8_t new_net = 0;
uint8_t end_of_start = 0;
uint8_t number_of_node = 0;
uint8_t end_of_recieve_data = 0;
uint8_t temp1 = 0;
uint8_t hum1 = 0;
uint8_t temp2 = 0;
uint8_t number_of_byte_receive = 0;
uint8_t lora_send_success = 0;
uint8_t lora_init_success = 0;
ID_List_t id_list;
uint8_t check1 = 0;
uint8_t check2 = 0;
uint8_t check3 = 0;
bool frame_valid = false;
// ==== Biến trạng thái/th�?i gian ====
gw_phase_t gw_phase;
uint32_t t_phase;
node_state_t node_state = N_LISTEN;
uint8_t has_joined = 0; // 0: chưa có ID; 1: đã có ID
uint32_t t_state = 0;   // mốc th�?i gian cho N_WAIT_ACCEPT
// 1..20: 1 = còn trống, 0 = đã cấp
uint8_t id_available[MAX_NODE_ID + 1];
// 1..20: 1 = đang dùng (đã cấp), 0 = chưa dùng
uint8_t id_in_use[MAX_NODE_ID + 1];
// 1..20: đánh dấu đã thấy DATA trong cửa sổ hiện tại
uint8_t data_seen[MAX_NODE_ID + 1];

uint8_t missed_cycles[MAX_NODE_ID + 1];

float temp = 0;
float hum = 0;
uint8_t data[6];

RTC_TimeTypeDef gTime;
RTC_DateTypeDef gDate;

uint8_t g_sample_period_ms = 15; // chu kỳ trích mẫu (ms)
uint8_t uart_rx[UART_CMD_LEN];
bool uart_cmd_received = false;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM2_Init(void);
static void MX_ADC1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_RTC_Init(void);
/* USER CODE BEGIN PFP */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == myLoRa.DIO0_pin)
  {
    new_data_arrived = 1;
  }
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART1)
  {
    uart_cmd_received = true;
    // Khởi động lại nhận ngắt UART
    HAL_UART_Receive_IT(&huart1, uart_rx, UART_CMD_LEN);
  }
}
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
  MX_SPI1_Init();
  MX_I2C1_Init();
  MX_TIM2_Init();
  MX_ADC1_Init();
  MX_USART1_UART_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
  RTC_SetTimeDate_Once();
  // read UID
  uid = read_uid();

  // init node
  my_node = New_node(1, 0);
  // init frame
  frame_send = New_frame();
  frame_received = New_frame();
  frame_broadcast = New_frame();
  frame_accept = New_frame();
  frame_join = New_frame();
  // init id list
  id_list.count_number_id_reuse = 0;
  id_list.count_number_id_not_use = 0;

  // init check
  check1 = 0;
  check2 = 0;
  check3 = 0;

  // init
  gw_phase = GW_BOOT_SEND_JOIN_BC;
  t_phase = 0;

  for (uint8_t i = 1; i <= MAX_NODE_ID; ++i)
  {
    id_available[i] = 1;
    id_in_use[i] = 0;
    data_seen[i] = 0;
    missed_cycles[i] = 0;
  }

  // MODULE SETTINGS ----------------------------------------------
  myLoRa = newLoRa();

  myLoRa.hSPIx = &hspi1;
  myLoRa.CS_port = NSS_GPIO_Port;
  myLoRa.CS_pin = NSS_Pin;
  myLoRa.reset_port = RST_GPIO_Port;
  myLoRa.reset_pin = RST_Pin;
  myLoRa.DIO0_port = DIO0_GPIO_Port;
  myLoRa.DIO0_pin = DIO0_Pin;

  myLoRa.frequency = 433;             // default = 433 MHz
  myLoRa.spredingFactor = SF_7;       // default = SF_7
  myLoRa.bandWidth = BW_125KHz;       // default = BW_125KHz
  myLoRa.crcRate = CR_4_5;            // default = CR_4_5
  myLoRa.power = POWER_20db;          // default = 20 dB
  myLoRa.overCurrentProtection = 100; // default = 100 mA
  myLoRa.preamble = 12;               // default = 8

  LoRa_reset(&myLoRa);
  uint8_t init_result = LoRa_init(&myLoRa);
  if (init_result == LORA_OK)
  {
    lora_init_success = 1;
  }
  // START CONTINUOUS RECEIVING -----------------------------------
  LoRa_startReceiving(&myLoRa);
  //---------------------------------------------------------------
  HAL_UART_Receive_IT(&huart1, uart_rx, UART_CMD_LEN);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    //	  SHT31_Read(&temp, &hum);
    //	  HAL_Delay(500);

    //===== GATEWAY FLOW =====
    // HAL_Delay(200);

    // HAL_RTC_GetTime(&hrtc, &gTime, RTC_FORMAT_BIN);
    // HAL_RTC_GetDate(&hrtc, &gDate, RTC_FORMAT_BIN);
    //
    //
    if (uart_cmd_received == true)
    {
      uint8_t val = uart_rx[0];
      g_sample_period_ms = val; // giây chuyển ms
      uart_cmd_received = false;
    }
    my_node.node_id = GATEWAY_ID; // chỉ để tái dùng struct có sẵn

    // Xử lý theo state machine
    switch (gw_phase)
    {
    case GW_BOOT_SEND_JOIN_BC:
      // 1) Khởi động: phát broadcast m�?i join
      gateway_send_broadcast_to_create_id();
      LoRa_startReceiving(&myLoRa); // v�? RX ngay
      t_phase = HAL_GetTick();      // bắt đầu cửa sổ join
      // clear c�? im lặng nếu bạn đang dùng
      end_of_start = 0;
      end_of_recieve_data = 0;
      gw_phase = GW_BOOT_JOIN_WINDOW;
      break;

    case GW_BOOT_JOIN_WINDOW:
      // 2) Cửa sổ join 1s (khởi động)
      if ((uint32_t)(HAL_GetTick() - t_phase) >= JOIN_WINDOW_MS)
      {
        gw_phase = GW_RUN_SEND_TAKE_BC; // hết cửa sổ -> sang lấy dữ liệu
        break;
      }

      if (new_data_arrived)
      {
        new_data_arrived = 0;
        number_of_byte_receive = LoRa_receive(&myLoRa, (uint8_t *)&frame_received, NUMBER_OF_RECEIVE_BYTE);
        if (number_of_byte_receive == NUMBER_OF_RECEIVE_BYTE)
        {
          if (check_join_request(frame_received))
          {
            uint8_t new_id = give_id_to_new_node(); // cấp ID bé nhất còn trống
            if (new_id != 0)
            {
              // chuẩn bị JOIN_ACCEPT: dest = thằng vừa xin; payload chứa ID mới
              frame_accept.type = JOIN_ACCEPT;
              frame_accept.source_id = GATEWAY_ID;
              frame_accept.dest_id = frame_received.source_id;
              frame_accept.temp1 = new_id;                                   // dùng 1 byte payload để mang ID mới
              frame_accept.end_of_frame = calculate_check_sum(frame_accept); // nếu bạn có checksum/cksum thì set sau

              LoRa_transmit(&myLoRa, (uint8_t *)&frame_accept, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
              LoRa_startReceiving(&myLoRa);
              number_of_node++;
              check1 = 1;
            }
            else
            {
              // hết ID: có thể b�? qua hoặc gửi NACK tuỳ bạn
            }
          }
          else if (frame_received.type == DATA_MESSAGE)
          {
            // nếu đã có node gửi data sớm, vẫn nhận
            take_data_from_node(&frame_received);
            check2 = 1;
          }
        }
      }
      break;

    case GW_RUN_SEND_TAKE_BC:
      // 3) Phát yêu cầu gửi dữ liệu cho tất cả node
      gateway_send_broadcast_to_take_data();
      LoRa_startReceiving(&myLoRa);
      start_data_window_clear_seen(); // <<< XÓA c�? “đã thấy data�? cho ID đang dùng
      t_phase = HAL_GetTick();        // bắt đầu cửa sổ data
      gw_phase = GW_RUN_DATA_WINDOW;
      break;

    case GW_RUN_DATA_WINDOW:
      // 4) Cửa sổ dữ liệu 1s
      if (new_data_arrived)
      {
        new_data_arrived = 0;
        number_of_byte_receive = LoRa_receive(&myLoRa, (uint8_t *)&frame_received, NUMBER_OF_RECEIVE_BYTE);
        if (number_of_byte_receive == NUMBER_OF_RECEIVE_BYTE)
        {
          // if (check_join_request(frame_received))
          // {
          //   uint8_t new_id = give_id_to_new_node(); // cấp ID bé nhất còn trống
          //   if (new_id != 0)
          //   {
          //     // chuẩn bị JOIN_ACCEPT: dest = thằng vừa xin; payload chứa ID mới
          //     frame_accept.type = JOIN_ACCEPT;
          //     frame_accept.source_id = GATEWAY_ID;
          //     frame_accept.dest_id = frame_received.source_id;
          //     frame_accept.temp1 = new_id;   // dùng 1 byte payload để mang ID mới
          //     frame_accept.end_of_frame = 0; // nếu bạn có checksum/cksum thì set sau

          //     LoRa_transmit(&myLoRa, (uint8_t *)&frame_accept, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
          //     LoRa_startReceiving(&myLoRa);
          //     number_of_node++;
          //     check1 = 1;
          //   }
          //   else
          //   {
          //     // hết ID: có thể b�? qua hoặc gửi NACK tuỳ bạn
          //   }
          // }
          if (frame_received.type == DATA_MESSAGE)
          {
            take_data_from_node(&frame_received);
            if (frame_received.source_id >= 1 && frame_received.source_id <= MAX_NODE_ID)
            {
              data_seen[frame_received.source_id] = 1; // <<< �?�?NH DẤU
              id_in_use[frame_received.source_id] = 1;
              id_available[frame_received.source_id] = 0;
            }
            check2 = 1;
            if (verify_check_sum(frame_received) == true)
            {
              frame_valid = true;
            }
            else
            {
              frame_valid = false;
            }
            uart_print_frame(&frame_received, frame_valid);
          }
        }
      }

      if ((uint32_t)(HAL_GetTick() - t_phase) >= DATA_WINDOW_MS)
      {
        end_data_window_reclaim_absent(); // <<< THU HỒI các ID không gửi data
        // hết cửa sổ data -> m�?i node mới (nếu có) rồi quay vòng
        gw_phase = GW_RUN_SEND_TAKE_NEW_BC;
      }
      break;

    case GW_RUN_SEND_TAKE_NEW_BC:
      // 5) Phát broadcast m�?i node mới sau chu kỳ data
      gateway_send_broadcast_to_take_new_node(); // tên hàm của bạn
      LoRa_startReceiving(&myLoRa);
      t_phase = HAL_GetTick(); // cửa sổ join ngắn
      gw_phase = GW_RUN_QUICK_JOIN_WINDOW;
      break;

    case GW_RUN_QUICK_JOIN_WINDOW:
    {
      // CÒN TRONG CỬA SỔ JOIN NHANH?
      if ((uint32_t)(HAL_GetTick() - t_phase) < QUICK_JOIN_WINDOW_MS)
      {

        // Chỉ khi có gói mới thì mới đ�?c & xử lý
        if (new_data_arrived)
        {
          new_data_arrived = 0;

          number_of_byte_receive = LoRa_receive(&myLoRa, (uint8_t *)&frame_received, NUMBER_OF_RECEIVE_BYTE);
          LoRa_startReceiving(&myLoRa);

          if (number_of_byte_receive == NUMBER_OF_RECEIVE_BYTE)
          {
            // (tuỳ ch�?n) verify checksum ở đây

            // Chỉ xử lý JOIN_REQUEST trong QUICK_JOIN window
            if (check_join_request(frame_received))
            {
              uint8_t new_id = give_id_to_new_node(); // lấy ID nh�? nhất còn trống 1..20
              if (new_id != 0)
              {
                // Gửi JOIN_ACCEPT đích danh UID vừa xin
                frame_accept.type = JOIN_ACCEPT;
                frame_accept.source_id = GATEWAY_ID;
                frame_accept.dest_id = frame_received.source_id; // UID node
                frame_accept.temp1 = new_id;                     // ID cấp
                frame_accept.end_of_frame = calculate_check_sum(frame_accept);
                LoRa_transmit(&myLoRa, (uint8_t *)&frame_accept, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
                LoRa_startReceiving(&myLoRa);

                // Cập nhật bảng
                id_in_use[new_id] = 1;
                id_available[new_id] = 0;
                missed_cycles[new_id] = 0;
                data_seen[new_id] = 0;

                number_of_node++;
                check1 = 1;
              }
            }
            // (tuỳ ch�?n) else if (frame_received.type == DATA_MESSAGE) take_data_from_node(&frame_received);
          }
        }

        break; // vẫn ở QUICK_JOIN cho đến khi hết th�?i gian
      }

      // HẾT CỬA SỔ → chuyển phase kế
      gw_phase = GW_RUN_SEND_TAKE_BC;
      break;
    }

      // // // ===== NODE STATE MACHINE =====
      // if (!new_data_arrived)
      // {
      //   node_sleep_until_packet(); // ngủ tới khi có packet
      // }
      // new_data_arrived = 0;

      // NetFrame_t frame;
      // uint8_t number_of_byte_receive = LoRa_receive(&myLoRa, (uint8_t *)&frame_received, NUMBER_OF_RECEIVE_BYTE);
      // LoRa_startReceiving(&myLoRa);
      // switch (frame_received.type)
      // {
      // case BROADCAST_NEW_NET:
      //   // 1) Nhận NEW_NET -> xin JOIN
      //   wait_to_send_to_gateway_at_start(uid);
      //   request_join(uid);
      //   LoRa_startReceiving(&myLoRa);
      //   break;

      // case JOIN_ACCEPT:
      //   // 2) Nhận JOIN_ACCEPT -> nếu dành cho mình thì process
      //   if (frame_received.dest_id == uid)
      //   {
      //     process_join_accept(&my_node, frame_received); // phải gán my_node.node_id = frame.temp1
      //     has_joined = 1;
      //     LoRa_startReceiving(&myLoRa);
      //   }
      //   break;

      // case BROADCAST_TAKE_DATA:
      //   // 3) Nhận TAKE_DATA -> nếu đã có ID thì gửi DATA
      //   if (has_joined && my_node.node_id >= 1 && my_node.node_id <= MAX_NODE_ID)
      //   {
      //     wait_to_send_to_gateway(my_node.node_id);
      //     send_data_to_gateway(&my_node); // frame.source_id phải = my_node.node_id
      //     LoRa_startReceiving(&myLoRa);
      //   }
      //   break;

      // case BROADCAST_TAKE_NEW_NODE:
      //   // 4) Nhận TAKE_NEW_NODE -> nếu CHƯA có ID thì xin JOIN
      //   if (!has_joined)
      //   {
      //     request_join(uid);
      //     LoRa_startReceiving(&myLoRa);
      //   }
      //   break;

      // default:
      //   // B�? qua các loại khác
      //   break;
    }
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC | RCC_PERIPHCLK_ADC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
 * @brief ADC1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
   */
  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
   */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */
}

/**
 * @brief I2C1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */
}

/**
 * @brief RTC Initialization Function
 * @param None
 * @retval None
 */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef DateToUpdate = {0};

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
   */
  hrtc.Instance = RTC;
  hrtc.Init.AsynchPrediv = RTC_AUTO_1_SECOND;
  hrtc.Init.OutPut = RTC_OUTPUTSOURCE_ALARM;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN Check_RTC_BKUP */

  /* USER CODE END Check_RTC_BKUP */

  /** Initialize RTC and set the Time and Date
   */
  sTime.Hours = 0;
  sTime.Minutes = 0;
  sTime.Seconds = 0;

  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  DateToUpdate.WeekDay = RTC_WEEKDAY_MONDAY;
  DateToUpdate.Month = RTC_MONTH_JANUARY;
  DateToUpdate.Date = 1;
  DateToUpdate.Year = 0;

  if (HAL_RTC_SetDate(&hrtc, &DateToUpdate, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */
}

/**
 * @brief SPI1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */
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
  htim2.Init.Prescaler = 36000;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 4000;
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
 * @brief USART1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */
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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(RST_GPIO_Port, RST_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : NSS_Pin */
  GPIO_InitStruct.Pin = NSS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(NSS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : RST_Pin */
  GPIO_InitStruct.Pin = RST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(RST_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : DIO0_Pin */
  GPIO_InitStruct.Pin = DIO0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(DIO0_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI1_IRQn, 1, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
