#include "llc_event_system.h"

#ifndef LLC_EVENT_DEVICE_H_23627
#define LLC_EVENT_DEVICE_H_23627

nmsp  llc
{

    GDEFINE_ENUM_TYPE (RESULT, s0_t);
    GDEFINE_ENUM_VALUE(RESULT, Ok                ,  0);
    GDEFINE_ENUM_VALUE(RESULT, Error             ,  1);
    GDEFINE_ENUM_VALUE(RESULT, Busy              ,  2);
    GDEFINE_ENUM_VALUE(RESULT, Timeout           ,  3);
    GDEFINE_ENUM_VALUE(RESULT, Full              ,  4);
    GDEFINE_ENUM_VALUE(RESULT, Empty             ,  5);
    GDEFINE_ENUM_VALUE(RESULT, Overrun           ,  6);
    GDEFINE_ENUM_VALUE(RESULT, Not_available     ,  7);
    GDEFINE_ENUM_VALUE(RESULT, Not_found         ,  8);
    GDEFINE_ENUM_VALUE(RESULT, Invalid_parameter ,  9);
    GDEFINE_ENUM_VALUE(RESULT, Forbidden         , 10);
    GDEFINE_ENUM_VALUE(RESULT, Restart           , 11);
    GDEFINE_ENUM_VALUE(RESULT, Wake_up           , 12);
    GDEFINE_ENUM_VALUE(RESULT, Sleep             , 13);
    GDEFINE_ENUM_VALUE(RESULT, Offline           , 14);
    GDEFINE_ENUM_VALUE(RESULT, Disconnected      , 15);
    GDEFINE_ENUM_VALUE(RESULT, Connecting        , 16);
    GDEFINE_ENUM_VALUE(RESULT, Connected         , 17);
    GDEFINE_ENUM_VALUE(RESULT, Missing_data      , 18);
    GDEFINE_ENUM_VALUE(RESULT, No_Memory         , 19);
    GDEFINE_ENUM_VALUE(RESULT, Read              , 20);
    GDEFINE_ENUM_VALUE(RESULT, Write             , 21);

    GDEFINE_ENUM_TYPE (COMMAND, s0_t);
    GDEFINE_ENUM_VALUE(COMMAND, Ok                , RESULT_Ok                * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Error             , RESULT_Error             * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Busy              , RESULT_Busy              * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Timeout           , RESULT_Timeout           * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Full              , RESULT_Full              * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Empty             , RESULT_Empty             * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Overrun           , RESULT_Overrun           * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Not_available     , RESULT_Not_available     * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Not_found         , RESULT_Not_found         * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Invalid_parameter , RESULT_Invalid_parameter * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Forbidden         , RESULT_Forbidden         * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Restart           , RESULT_Restart           * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Wake_up           , RESULT_Wake_up           * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Sleep             , RESULT_Sleep             * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Offline           , RESULT_Offline           * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Disconnected      , RESULT_Disconnected      * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Connecting        , RESULT_Connecting        * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Connected         , RESULT_Connected         * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Missing_data      , RESULT_Missing_data      * -1);
    GDEFINE_ENUM_VALUE(COMMAND, No_Memory         , RESULT_No_Memory         * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Read              , RESULT_Read              * -1);
    GDEFINE_ENUM_VALUE(COMMAND, Write             , RESULT_Write             * -1);
	tplt<tpnm _t>
	stin	err_t eventEnqueueChild	(apobj<SEventSystem> & queue, RESULT eventType, _t & eventData)	{ 
		return eventEnqueueChild(queue, EVENT_SYSTEM_Device, eventType, eventData); 
	}

#pragma pack(push, 1)
	stct SDeviceResult {
		cnst EVENT_SYSTEM	SystemEvent 	= {};
		cnst u0_t			TailWidth		: 2;
		cnst u0_t			Multiplier		: 6;
		RESULT				DeviceEvent		= {};

		cxpr						SDeviceResult	(RESULT deviceEvent = RESULT_Error)
			: SystemEvent {EVENT_SYSTEM_Device}
			, TailWidth   {uint_tail_width<u2_t>((u2_t)szof(RESULT))}
			, Multiplier  {uint_tail_multiplier<u2_t>((u2_t)szof(RESULT))}
			, DeviceEvent {deviceEvent}
			{}
	};
	stct SDeviceCommand {
		cnst EVENT_SYSTEM	SystemEvent 	= {};
		u0_c				TailWidth		: 2;
		u0_c				Multiplier		: 6;
		COMMAND				DeviceEvent		= {};

		cxpr						SDeviceCommand	(COMMAND deviceEvent = COMMAND_Ok)
			: SystemEvent {EVENT_SYSTEM_Device}
			, TailWidth   {uint_tail_width<u2_t>((u2_t)szof(COMMAND))}
			, Multiplier  {uint_tail_multiplier<u2_t>((u2_t)szof(COMMAND))}
			, DeviceEvent {deviceEvent}
			{}
	};
#pragma pack(pop)
	tydf SEvent            <RESULT>		SEventResult;
	tydf SEventView        <RESULT>		SEViewResult;
	tydf FEventHandler     <RESULT>		FEventResult;
	tydf FEventHandlerConst<RESULT>		FEventResultConst;
	tydf SEvent            <COMMAND>	SEventCommand;
	tydf SEventView        <COMMAND>	SEViewCommand;
	tydf FEventHandler     <COMMAND>	FEventCommand;
	tydf FEventHandlerConst<COMMAND>	FEventCommandConst;

	//stin	llc::err_t eventEnqueueRuntimeInit			(TQueueSystemEvent & queue)	{ return eventEnqueueChild(queue, EVENT_SYSTEM_Runtime, EVENT_RUNTIME_Init			, EVENT_RUNTIME_Init			); }
	//stin	llc::err_t eventEnqueueRuntimeExit			(TQueueSystemEvent & queue)	{ return eventEnqueueChild(queue, EVENT_SYSTEM_Runtime, EVENT_RUNTIME_Exit			, EVENT_RUNTIME_Exit			); }
	//stin	llc::err_t eventEnqueueRuntimeProcessQueue	(TQueueSystemEvent & queue)	{ return eventEnqueueChild(queue, EVENT_SYSTEM_Runtime, EVENT_RUNTIME_Process_queue, EVENT_RUNTIME_Process_queue); }
	//stin	llc::err_t eventEnqueueRuntimeProcessEvent	(TQueueSystemEvent & queue)	{ return eventEnqueueChild(queue, EVENT_SYSTEM_Runtime, EVENT_RUNTIME_Process_event, EVENT_RUNTIME_Process_event); }

	enum OPCODE_SET : u0_t
		{ OPCODE_SET_UNKNOWN
		, OPCODE_SET_ARM32
		, OPCODE_SET_ARM64
		, OPCODE_SET_AVR
		, OPCODE_SET_PIC16F
		, OPCODE_SET_PIC18F
		, OPCODE_SET_STM32
		, OPCODE_SET_X86
		, OPCODE_SET_X86_64
		, OPCODE_SET_XTENSA_LX6_SINGLE
		, OPCODE_SET_XTENSA_LX6_DUAL
		, OPCODE_SET_XTENSA_LX7
		, OPCODE_SET_CUSTOM		 = 0x40U
		};
	enum OPCODE_EXT : u0_t
		{ OPCODE_EXT_NONE
		, OPCODE_EXT_AVX
		, OPCODE_EXT_MMX
		, OPCODE_EXT_SSE
		, OPCODE_EXT_SSE2
		, OPCODE_EXT_SSE3
		, OPCODE_EXT_SSE4
		, OPCODE_EXT_CUSTOM		 = 0x40U
		};
	enum DEVICE_TYPE : u0_t
		{ DEVICE_TYPE_UNKNOWN
		, DEVICE_TYPE_ANDROID
		, DEVICE_TYPE_IPHONE
		, DEVICE_TYPE_PC
		, DEVICE_TYPE_RASPBERRY_PI_3
		, DEVICE_TYPE_RASPBERRY_PI_4
		, DEVICE_TYPE_MAC
		, DEVICE_TYPE_CUSTOM		= 0x40U
		};
	enum OS_FAMILY : u0_t
		{ OS_FAMILY_UNKNOWN
		, OS_FAMILY_ANDROID
		, OS_FAMILY_ARDUINO
		, OS_FAMILY_FREERTOS
		, OS_FAMILY_IOS
		, OS_FAMILY_LINUX
		, OS_FAMILY_MACOS
		, OS_FAMILY_NO_OS
		, OS_FAMILY_PI
		, OS_FAMILY_RTOS
		, OS_FAMILY_WINDOWS
		, OS_FAMILY_CUSTOM		  = 0x40U
		};

#define GDEFINE_ENUM_NAMEP(TEnum)	\
	nsix	sc_c*		get_enum_namep	(cnst TEnum&)	nxpt	{ rtrn #TEnum; } \
	ndsc	sc_c*		get_value_namep (TEnum value)	nxpt;
	GDEFINE_ENUM_NAMEP(DEVICE_TYPE  );
	GDEFINE_ENUM_NAMEP(OPCODE_SET   );
	GDEFINE_ENUM_NAMEP(OPCODE_EXT   );
	GDEFINE_ENUM_NAMEP(OS_FAMILY	);
#define llc_enum_value_log(printf_fn, enumVal)	printf_fn("'%s':(0x%X)(%" LLC_FMT_S2 ")(%c)'%s'", get_enum_namep LLCREP3(enumVal) ? char(enumVal) : '?', get_value_namep(enumVal))
#define GDEFINE_ENUM_CASE_DEFAULT(TEnum, TValue)    default                 : rtrn #TValue
#define GDEFINE_ENUM_CASE(TEnum, TValue)            case TEnum##_##TValue   : rtrn #TValue

} // namespace

#endif // LLC_EVENT_DEVICE_H_23627
