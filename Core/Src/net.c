#include "net.h"
uint8_t timmer_flag = 0;
volatile uint8_t tim2_wakeup = 0;   // <-- thêm cái này
uint32_t time_wait_to_reply_gateway()
{
    return get_UID_ID() % 1000;
}
Node_t New_node(uint8_t net_id, uint8_t node_id)
{
    Node_t node;
    node.net_id = net_id;
    node.node_id = read_uid();
    return node;
}
NetFrame_t New_frame()
{
    NetFrame_t frame;
    frame.source_id = 0x00;    // Example source ID
    frame.dest_id = 0x00;      // Example destination ID
    frame.type = 0x00;         // Example type
    frame.temp1 = 0x00;        // Example temperature
    frame.hum1 = 0x00;         // Example humidity
    frame.temp2 = 0x00;        // Example temperature
    frame.end_of_frame = 0xFF; // Example end of frame
    return frame;
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2) // Kiểm tra nếu ngắt từ Timer 2
    {
        tim2_wakeup = 1;
        HAL_TIM_Base_Stop_IT(&htim2);
        //LoRa_gotoMode(&myLoRa, STNBY_MODE);   // hoặc RXCONTIN_MODE tuỳ flow

    }
}
void enter_low_power_mode(uint8_t time_s)
{
    tim2_wakeup = 0;

    // 1) tắt SysTick để khỏi dậy mỗi 1ms
    HAL_SuspendTick();

    // 2) clear timer flag + reset counter để tránh ngắt bắn ngay
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    __HAL_TIM_SET_AUTORELOAD(&htim2, time_s*2000);
    // 3) (KHUYẾN NGHỊ) disable EXTI của DIO0 LoRa để nó khỏi wake linh tinh
    // Mày phải sửa đúng IRQ/pin của mày
    // HAL_NVIC_DisableIRQ(EXTI0_IRQn);
    // __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_0);

    HAL_TIM_Base_Start_IT(&htim2);

    // 4) Ngủ cho tới khi TIM2 thật sự wake
    // Nếu bị IRQ khác đánh thức -> tim2_wakeup vẫn =0 -> ngủ lại
    while (tim2_wakeup == 0)
    {
        HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
        LoRa_gotoMode(&myLoRa, SLEEP_MODE);
        // dậy ra đây có thể do IRQ khác hoặc do TIM2
    }

    // 5) bật lại SysTick
    HAL_ResumeTick();
    LoRa_gotoMode(&myLoRa, STNBY_MODE);
    // 6) enable lại EXTI nếu đã disable
    // HAL_NVIC_EnableIRQ(EXTI0_IRQn);

    // (tuỳ flow) dậy xong đưa LoRa về STDBY/RX rồi mới send
    // LoRa_gotoMode(&myLoRa, STNBY_MODE);
}

void wait_to_send_to_gateway(uint8_t id)
{
//    uint32_t wait_time = id ;
    enter_low_power_mode(id);
//	HAL_Delay(2000);
}
void wait_to_send_to_gateway_at_start(uint8_t id)
{
//    uint32_t wait_time = uid ;
    enter_low_power_mode(id);
//	HAL_Delay(2000);
}
void check_if_no_data_receive(uint8_t new_data_arrived)
{
    static uint32_t t_last = 0;
    uint32_t now = HAL_GetTick();
    if (t_last == 0)
        t_last = now;

    if (new_data_arrived)
    {
        end_of_start = 0;
        end_of_recieve_data = 0;
        t_last = now;
        return;
    }

    end_of_start = ((uint32_t)(now - t_last) >= TIME_WAIT_FOR_NEW_NODE) ? 1 : 0;
    end_of_recieve_data = ((uint32_t)(now - t_last) >= TIME_WAIT_FOR_NEW_NODE) ? 1 : 0;
}
void receive_data_from_gateway(NetFrame_t *frame_receive_from_gateway)
{
    uint8_t data_msg[NUMBER_OF_RECEIVE_BYTE];
    LoRa_startReceiving(&myLoRa);
    LoRa_receive(&myLoRa, data_msg, NUMBER_OF_RECEIVE_BYTE);
    if (data_msg[0] == GATEWAY_ID)
    {
        frame_receive_from_gateway->source_id = data_msg[0];
        frame_receive_from_gateway->dest_id = data_msg[1];
        frame_receive_from_gateway->type = data_msg[2];
        frame_receive_from_gateway->temp1 = data_msg[3];
        frame_receive_from_gateway->hum1 = data_msg[4];
        frame_receive_from_gateway->temp2 = data_msg[5];
        frame_receive_from_gateway->end_of_frame = data_msg[6];
    }
}
uint8_t give_id_to_new_node(void)
{
    for (uint8_t id = 1; id <= MAX_NODE_ID; ++id)
    {
        if (id_available[id])
        { // lấy ID bé nhất còn trống
            id_available[id] = 0;
            id_in_use[id] = 1;
            data_seen[id] = 0;
            return id;
        }
    }
    return 0; // hết ID
}

void reclaim_id(uint8_t id)
{
    if (id >= 1 && id <= MAX_NODE_ID)
    {
        id_available[id] = 1;
        id_in_use[id] = 0;
        data_seen[id] = 0;
    }
}

void start_data_window_clear_seen(void)
{
    for (uint8_t id = 1; id <= MAX_NODE_ID; ++id)
        if (id_in_use[id])
            data_seen[id] = 0;
}

void end_data_window_reclaim_absent(void)
{
    for (uint8_t id = 1; id <= MAX_NODE_ID; ++id)
    {
        if (!id_in_use[id])
            continue;

        if (data_seen[id])
        {
            missed_cycles[id] = 0;
        }
        else if (++missed_cycles[id] >= MISSED_CYCLES_BEFORE_RECLAIM)
        {
            reclaim_id(id);
            if (number_of_node > 0)
                --number_of_node;
            missed_cycles[id] = 0;
        }
        data_seen[id] = 0;
    }
}
