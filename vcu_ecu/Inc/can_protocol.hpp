#pragma once
#include<array>
#include<cstdint>

namespace ev_can
{
   //define protocol const
   constexpr uint16_t BmsTelemetryCanId=0x101;
   constexpr uint8_t kCanFrameDlc=8;

   //multiple flag combined in one byte   
   enum FaultFlag:uint8_t{
      kFaultNone  =0x00,
      kFaultOverTemp=(1U<<0),
      kFaultOverVolt=(1U<<1),
      kFaultUnderVolt=(1U<<2),
      kFaultCommTimeout=(1U<<3)
   };

   //structure for differnt kind of faults
   struct BmsTelemetry
   {
     uint16_t voltage_mv{0};
     uint8_t max_temp{0};
     uint8_t fault_flags{0};
     uint32_t seq_counter{0};
   };

   inline std :: array<uint8_t,kCanFrameDlc> pack_bms_telemetry(const BmsTelemetry& msg)
   {  
	  std :: array<uint8_t,kCanFrameDlc> frame{};

	  frame[0] =static_cast<uint8_t>(( msg.voltage_mv>>8)&0xFFU);
	  frame[1] =static_cast<uint8_t>((msg.voltage_mv & 0xFFU));
	  frame[2]=msg.max_temp;
	  frame[3]=msg.fault_flags;
	  frame[4]=static_cast<uint8_t>((msg.seq_counter >> 24 )&0xFFU);
          frame[5]=static_cast<uint8_t>((msg.seq_counter >> 16 )&0xFFU);
          frame[6]=static_cast<uint8_t>((msg.seq_counter >> 8 )&0xFFU);
          frame[7]=static_cast<uint8_t>((msg.seq_counter)&0xFFU);


	  return frame;
  
   }  
   inline BmsTelemetry unpack_bms_telemetry(const std::array<uint8_t,kCanFrameDlc>&frame)
   {
          BmsTelemetry msg{};
          
	  msg.voltage_mv = static_cast<uint16_t>((static_cast<uint16_t>(frame[0] << 8U)) | static_cast<uint16_t>(frame[1]));
          msg.max_temp=frame[2];
          msg.fault_flags=frame[3];
          
          msg.seq_counter = (static_cast<uint32_t>(frame[4] )<< 24U)| 
		            (static_cast<uint32_t>(frame[5] )<< 16U)| 
                            (static_cast<uint32_t>(frame[6] )<< 8U)| 
                            (static_cast<uint32_t>(frame[7])); 
  
	   return msg;
   }
       
   

};   

