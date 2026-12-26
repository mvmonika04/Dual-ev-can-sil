/*
 * app_can.cpp
 *
 *  Created on: 21-Dec-2026
 *      Author: acer
 */
#include "can_protocol.hpp"
#include <cstdint>
#include<array>

static std::array<uint8_t,ev_can::kCanFrameDlc> g_last_tx_frame{};
static uint32_t g_seq_counter =0;

extern "C"
{

void app_can_init(void)
{
    g_seq_counter = 0;
    g_last_tx_frame.fill(0);
}

void app_can_step_100ms(uint16_t voltage_mv ,uint8_t max_temp,uint8_t fault_flags)
{
	ev_can::BmsTelemetry msg{};

	msg.voltage_mv =voltage_mv;
	msg.max_temp = max_temp;
	msg.fault_flags=fault_flags;
	msg.seq_counter=g_seq_counter++;

	g_last_tx_frame = ev_can::pack_bms_telemetry(msg);

}
}

