	#ifndef MENU_H
	#define MENU_H

#include "myfunc.h"

	#define Y 4//кол-во строк
	#include "main.h"
	#include "stdint.h"
	#include "stm32f4xx_hal.h"
	#include "string.h"
	#include "math.h"
	//#include "myrtc.h"
	//#include "rtc.h"
	#include <stdlib.h>
	#include "myfunc.h"
	#include "RUS_WORD.h"
	#include "pushButtom.h"

	#include "stdio.h"
	#include "LCD_i2c.h"

	void cleareMenuCheckHundler (void);
	void settingInFuncMenu (void);

void nextMenu (void);
typedef enum
		 {
				N,
				start_scr,
					menuMain,
						blocking_addresses,
								blockAddressesLINE1,
								blockAddressesLINE2,
								blockAddressesLINE3,
								blockAddressesLINE4,
								backblocking,
						sensor_polling,
								sensPolLINE1,
								sensPolLINE2,
								sensPolLINE3,
								sensPolLINE4,
								backSensorPolling,
						viewing_events,
						reset_State,
						serviceMenu,
							setting_the_end_address,
									setEndAddrLINE1,
									setEndAddrLINE2,
									setEndAddrLINE3,
									setEndAddrLINE4,
									backSetEndaddress,
							typeLine_,
									typeLine1,
									typeLine2,
									typeLine3,
									typeLine4,
									backtypeLine_,
							setting_date_and_time,
									time_setting,
										setHours,
										setMinuts,
										backSettingDate,
									date_setting,
										setDay,
										setMonth,
										setYear,
										backDateSetting,
									back,
							clearArchiv,
							copyArchiv,
						    backServiceMenu,
						alarm_check,
						home

					//communication_with_pc,
					//M1,
					//M2,
					//communicationWithPcBack
			}MenuKey;			//

typedef enum
	 {
			wait,
			push,
			scrol_down,
			scrol_up,
			function,
			print,
			out_func,
			back_menu,
			back_menuPushUpDown,
			exit_start_scr
	 }MenuState;			//требование к действию в меню

typedef struct
		{
			MenuKey  Parent;       		// Ключ родителя
			MenuKey  Key;          		// Ключ
			char      *Caption;     	// Название пункта меню
			void      (*Handler)(); // Обработчик
			_Bool checkHandler;		//1 - Для частичного обновления экрана
			int8_t prevCursorPosition;						//
		}sMenuItem;					//структура каждого меню

		typedef struct
				{
		uint8_t numbInFuncSetAddr[4];

		uint8_t coordinateCoursor;
				}ViewInMenu;

#endif /* MENU_H */




		


		
