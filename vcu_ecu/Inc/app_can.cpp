/*
 * app_can.cpp
 *
 *  Created on: 22-Dec-2026
 *      Author: acer
 */

#include "can_protocol.hpp"
#include<array>
#include<cstdint>
#include<cstddef>

static ev_can::BmsTelemetry g_latest_bms{};
static uint32_t g_rx_count = 0;

extern "C"
{

   void app_can_rx_init(void)
   {
	   g_latest_bms ={};
	   g_rx_count = 0;
   }



   void app_can_on_bms_frame(const uint8_t data[8])
   {
       std::array<uint8_t, ev_can::kCanFrameDlc> frame{};
       for(size_t i=0;i<frame.size();++i)
       {
	      frame[i] =data[i];
       }

       g_latest_bms = ev_can::unpack_bms_telemetry(frame);
       ++g_rx_count;

   }

   uint16_t app_can_get_voltage_mv(void)
   {
        return g_latest_bms.voltage_mv;
   }

   uint8_t app_can_get_max_temp(void)
   {
         return g_latest_bms.max_temp;
   }

   uint8_t app_can_get_fault_flags(void)
   {
	   return g_latest_bms.fault_flags;
   }

   uint32_t app_can_get_seq_counter(void)
   {
         return g_latest_bms.seq_counter;
   }

}

