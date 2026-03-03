	#ifndef MYFUNC_H
	#define MYFUNC_H
#include "main.h"

#define sector9							9
#define START_ADDR_sector9				0x080A0000	//sector9
#define sector10						10
#define START_ADDR_sector10				0x080C0000	//sector10
#define sector11						11
#define START_ADDR_BLOCK  				0x080E0000 //sector11
#define AllEvent	1
#define NOAllEvent	0
#define NEXT	1
#define PREVIOUS	0

#define NORM 		0	// длительность мкс для нормы после вычета 15 мкс
#define FIRE 		65	// длительность мкс для пожара

#define cycleEvent		6 	// количество циклов для события

#define PowerVoltageNorm 21.6
#define PowerVoltageLow  19.6

#define PowerBatteryNorm 21.6
#define PowerBatteryLow  20.4



extern float adc_power_voltage;		// напряжение питания
extern float adc_battery_voltage;	// напряжение батареи

#include "main.h"//подкл HAL, как минимум
#include "menu.h"
#include "name.h"

#include "stdint.h"
#include "stm32f4xx_hal_rtc.h"
#include "pushButtom.h"
#include "stdint.h"
#include "stdio.h"
#include <stdlib.h>
#include "LCD_i2c.h"
#include "namerooms.h"


//#define START_ADDR  				0x080A0000 // адрес, с которого будет начинаться циклическая запись во флеш (адрес начала сектора)
#define SECTOR_SIZE	  			128*1024                           			  	// размер сектора флеша вы
#define MAX_QUANTITY_EVENT	SECTORS*SECTOR_SIZE/(BUFF_SIZE*DATA_WIDTH)		// максимальное количество записей за проход
//#define END_MEMORY  				START_ADDR + SECTOR_SIZE*SECTORS        		// последняя ячейка флеша для записи (не использовать последнюю страницу!)
#define QUANTITY_EVENT 			256 																				// количество событий, которые должно храниться в памяти и выводиться на экран из памяти
#define SECTORS 		  			2																						// количество секторов для циклической записи
#define BUFF_SIZE   			  20                             			  			// размер буфера для записи данных (степень 2)
#define DATA_WIDTH  				2                              			  			// размерность данных буфера 16 бит - 2, 32 бита - 4
#define WIDTH_WRITE 				FLASH_TYPEPROGRAM_HALFWORD     			 				// длина слова (16 бит) для записи в функции HAL_FLASH_Program(...), если 32бита тогда FLASH_TYPEPROGRAM_WORD
#define DEBUG 		 					1

#define READ	0
#define SAVE	1

typedef uint16_t myBuf_t;


typedef enum
 {
	vvod,
	scrol
 }STpos;


 typedef enum
  {
 	down,
 	up
  }UpOrDown;


typedef enum
{
	no_event,
	low,
	medium,
	high
}event_priority;


struct StatePriority {
	_Bool low;
	_Bool medium;
	_Bool high;
};



typedef enum
{
	open,
	close
}StateDev;

typedef enum
{
	go_mem,
	start,
	stop,
	reboot
}StateBuz;

typedef enum
 {
	unlock,
	lock
 } block;

 typedef enum
  {
 	fire_event,
	alarm_event,
	firePushReset,
	fault_event,
	faultPushReset,
	defect_event,
	resetEvent,
	protection_event,
	battary_event,
	end_adress_event,
	block_event,
	mainPowerOff,
	reservePowerOff,
	deviceON,
	cleareArchive,
	blockAddrLINE1,
	blockAddrLINE2,
	blockAddrLINE3,
	blockAddrLINE4,
	endAddrEventLine1,
	endAddrEventLine2,
	endAddrEventLine3,
	endAddrEventLine4,
	line1Analog,
	line1Digital,
	line2Analog,
	line2Digital,
	line3Analog,
	line3Digital,
	line4Analog,
	line4Digital,
	KZline1,
	KZline2,
	KZline3,
	KZline4
  }event_name_ST;


typedef enum
 {
	norm=1,
	defect,
	fire
 }state;

 typedef enum
  {
 	ringFire,
	ringFault,
  }ring;

 typedef enum
  {
 	noMake,
 	makeWrite,
	waitingForReset,
	addrBlockState
  }statusEvent;

  typedef enum
    {
   	smoke,
   	temperature,
	manual,
	noSet
    }sensorType;

struct Sensor
	  {
		int Line;
		int number;
		_Bool   block;
		int  	answer_ms;
		_Bool kvit;
		state 	state;
		statusEvent fire;
		uint8_t fire_cnt;
		uint8_t fireCntTreshold;
		uint8_t fireTreshold;

		sensorType type;
		statusEvent		defect;
		uint8_t defect_cnt;
		uint8_t defectCntTreshold;
		_Bool checkLineAnswer;
};

typedef enum {
digital,
analog
}type;

typedef enum {
line1_,
line2_,
line3_,
line4_
}line_;

struct Line {
	struct Sensor addressStructSensor [QUANTITY_ADDRESS];
	_Bool typeLine;	//аналог / цифра
	_Bool typeLineSave;
	uint8_t address;
	statusEvent	KZline;
	uint8_t countKZline;
};

struct StateBlockingAddr {
	union End_address{
		uint8_t addr8 [4];		// конечный адрес 4 байта
		uint32_t addr32;
	}end_address;

			union End_address_Save{
					uint8_t addr8 [4];		// конечный адрес 4 байта
					uint32_t addr32;
				}end_address_save;

	union BlockingAddress{
		_Bool Addrbool	[4][64];
		uint32_t Addr32 [64];
	}blockingAddress;			// 256 байт на bool

			union BlockingAddressSave{
				_Bool Addrbool	[4][64];
				uint32_t Addr32 [64];
			}blockingAddressSave;			// 256 байт на bool
};

struct ViewEvent {
	uint32_t numberEvent;
	uint32_t maxEvent;
	uint32_t lastViewAddress;

	uint8_t viewValueLine;
	uint8_t viewValueAddress;
};
  typedef enum
  {
  	off,
  	on
  }OffOn;
  struct BuzzEvent
   {
  	OffOn fire;
  	OffOn fault;
  	OffOn mainPower;
  	OffOn reservePower;
   };

struct StatePower{
	 OffOn switchToReservePower;
 };

	void exit1();

	void back1();
	void CleareArchive();
	void CopyArchive ();

	void viewTypeLineS ();
	void viewTypeLine (uint8_t);
	void setTypeLine (struct Line*,_Bool);

	void Viewing_Events();
	void Blocking_Addresses();
	void printBlockingAddress (struct  Sensor *,_Bool);
	void runFireAddress (struct  Sensor *);
	void runFaultAddress (struct  Sensor *,_Bool);
	void printAddress (struct  Sensor *);
	void checkBlockAddress (struct  Sensor *);

	void Start_fun();
	void While_funk();
	void Sensor_Polling();
	void viewValueAddress (uint8_t);
	void Setting_The_End_Address();
	void Alarm_Check();
	void Open_Device();
	void Protection();
	void resetState();

	void blockAddressesLINE (uint8_t);
	void setEndAddrLINE(uint8_t);

	void SetTimeInMenu ();
	void SetDateInMenu ();
	void viewTime (uint8_t*,uint8_t);
	void viewTimeUpOrDown (uint8_t *,uint8_t, uint8_t);
	uint8_t checkCorrectDate (uint8_t, uint8_t, RTC_DateTypeDef *);

	void readBlockingAddress (void);								//чтение типа линий, заблокированных адресов
	uint32_t searshNewDataAddress (uint32_t,uint16_t);
	uint32_t searshNextEventAddress (uint32_t,uint16_t,_Bool);
	void eraseBank (_Bool *);
	uint32_t searshPreviousDataAddress (uint32_t,uint16_t,_Bool);
	uint32_t writeflesh(uint32_t, uint32_t, uint8_t);
	uint32_t searshAllEvent (uint32_t);
	uint32_t checkAddrViewEvent (uint32_t,_Bool);
	void checkDataLockUnlock (uint8_t, char*);
	void startCycle (uint8_t*);
	void exit_line (uint8_t);
	void state_comparator (uint8_t ,uint8_t );

	void relayOnOff (uint8_t,_Bool);
	void ringerSet (uint8_t,_Bool);

	void copyParamAddressUSB (void);

	void viewErrorMK (uint8_t);

	void lineAnalysis (uint8_t);
	void saveAnswer (uint8_t);

	typedef enum
	{
		flash

	}errorMK;

	typedef enum
		{
	inputLine,
	outputLine
		}directLine;

	typedef enum
		{
	relayFault,
	relayFire,
	relayAlarm
	}relayName;




	#endif /* MYFUNC_H */
