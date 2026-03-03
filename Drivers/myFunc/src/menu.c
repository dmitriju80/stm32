	#include "menu.h"

	extern RTC_TimeTypeDef sTime;
	extern RTC_DateTypeDef sDate;
	extern RTC_HandleTypeDef hrtc;

	extern struct ViewEvent viewEvent;
	extern uint32_t freeAddressNextEvent;
	extern uint32_t lastViewAddressEvent;
	int ggg=0;

	int number_of_menu_titles;

	int array[100][32] = {0,};//кол-во меню и подменю. переделать на динамич массив
	extern char message[32]; // сообщение на экран
	extern struct StatePriority statePriority;
	extern uint8_t viewSensNumbLine [4];
	extern struct Line line [4];


	extern struct StateBlockingAddr stateBlockingAddr;
	extern uint8_t eventData[BUFF_SIZE];

	int allSubmenuInThisMenu=0; // количество элементов подменю в данной странице
	uint8_t last_heading_number_on_screen=0;
	// номер из структуры последнего отрисованного на странице заголовка

	uint8_t subMenuNumbArray=0; // номер подменю в массиве array
	int snumber_in_the_array=0;

	int u=0;

	_Bool ret=0;
//	extern event_priority priority;
	extern void View_Date(void);
	extern void View_Time(void);
	extern struct Buttom buttom_ [4];

	extern LCD_I2C_t lcd;
	extern uint8_t sensor_number;

	void bbb();

	sMenuItem Menu[] = //массив меню
			/*
			MenuKey  Parent;       // Ключ родителя
			MenuKey  Key;          // Ключ
			char      *Caption;     // Название пункта меню
			void      (*Handler)(); // Обработчик
		}sMenuItem;					//структура каждого меню
			 * */
			{
				{N,N,NULL,NULL},
					{N, start_scr, NULL, NULL},
						{start_scr, menuMain, NULL, NULL},
							{menuMain, blocking_addresses, "БЛОКИРОВКА", NULL},
								{blocking_addresses, blockAddressesLINE1, "БЛОК ЛИНИИ1", Blocking_Addresses},//переделать в подменю
								{blocking_addresses, blockAddressesLINE2, "БЛОК ЛИНИИ2", Blocking_Addresses},
								{blocking_addresses, blockAddressesLINE3, "БЛОК ЛИНИИ3", Blocking_Addresses},
								{blocking_addresses, blockAddressesLINE4, "БЛОК ЛИНИИ4", Blocking_Addresses},
								{blocking_addresses, backblocking, "НАЗАД", back1},
							{menuMain, sensor_polling, "ОПРОС АДРЕСА", NULL},
								{sensor_polling, sensPolLINE1, "Опр адр линии1", Sensor_Polling},
								{sensor_polling, sensPolLINE2, "Опр адр линии2", Sensor_Polling},
								{sensor_polling, sensPolLINE3, "Опр адр линии3", Sensor_Polling},
								{sensor_polling, sensPolLINE4, "Опр адр линии4", Sensor_Polling},
								{sensor_polling, backSensorPolling, "НАЗАД", back1},
							{menuMain, viewing_events, "СОБЫТИЯ", Viewing_Events},
							{menuMain, reset_State, "СБРОС", resetState},
							//{start_scr, communication_with_pc, "PC", NULL},
								//{communication_with_pc, M1, "BLOK", NULL},
								//{communication_with_pc, M2, "BLOK", NULL},
							{menuMain, serviceMenu, "СЕРВИСНОЕ МЕНЮ", NULL},
								{serviceMenu, setting_the_end_address, "КОНЕЧНЫЙ АДРЕС", NULL},
										{setting_the_end_address, setEndAddrLINE1, "Кон адр линии1", Setting_The_End_Address},
										{setting_the_end_address, setEndAddrLINE2, "Кон адр линии2", Setting_The_End_Address},
										{setting_the_end_address, setEndAddrLINE3, "Кон адр линии3", Setting_The_End_Address},
										{setting_the_end_address, setEndAddrLINE4, "Кон адр линии4", Setting_The_End_Address},
										{setting_the_end_address, backSetEndaddress, "НАЗАД", back1},
								{serviceMenu, typeLine_, "УСТ.ТИПА ЛИНИИ ", NULL},
										{typeLine_, typeLine1, "УСТ.ТИП ЛИНИИ 1", viewTypeLineS},
										{typeLine_, typeLine2, "УСТ.ТИП ЛИНИИ 2", viewTypeLineS},
										{typeLine_, typeLine3, "УСТ.ТИП ЛИНИИ 3", viewTypeLineS},
										{typeLine_, typeLine4, "УСТ.ТИП ЛИНИИ 4", viewTypeLineS},
										{typeLine_, backtypeLine_, "НАЗАД", back1},
								{serviceMenu, setting_date_and_time, "ВРЕМЯ/ДАТА", NULL},
									{setting_date_and_time, time_setting, "ВРЕМЯ", NULL},
										{time_setting, setHours, "Часы", SetTimeInMenu},
										{time_setting, setMinuts, "Минуты", SetTimeInMenu},
										{time_setting, backSettingDate, "НАЗАД", back1},
									{setting_date_and_time, date_setting, "ДАТА", NULL},
										{date_setting, setDay, "Число", SetDateInMenu},
										{date_setting, setMonth, "Месяц", SetDateInMenu},
										{date_setting, setYear, "Год", SetDateInMenu},
										{date_setting, backDateSetting, "НАЗАД", back1},
									{setting_date_and_time, back, "НАЗАД", back1},
								{serviceMenu, clearArchiv, "ОЧИСТКА АРХИВА", CleareArchive},
								{serviceMenu, copyArchiv, "КОПИР-Е АРХИВА  ", CopyArchive},
								{serviceMenu, backServiceMenu, "НАЗАД", back1},
							{menuMain, alarm_check, "ПРОВЕРКА ЦПК", Alarm_Check},

							{menuMain, home, "ВЫХОД", exit1}
						//new//
							//{communication_with_pc, communicationWithPcBack, "НАЗАД", back1}
			};

		MenuKey menu_view = start_scr;

		MenuState menu_st = wait;

		ViewInMenu viewInMenu;

		void nextMenu (){

		}
void Rus_Menu()
{
	char messageTemp[100][32]={0,};//кол-во меню - подменю и символов в строке (16 символов = 32 char ^-^)
	//следить за кол-вом в [] при увеличении кол-ва подменю
for(int i=0; i<(sizeof(Menu)/sizeof(Menu[0]));i++)
{
	sprintf(messageTemp[i],Menu[i].Caption);

	Rus_Word(messageTemp[i]);

	Menu[i].Caption=messageTemp[i];
}
}

void button( uint8_t *CR, 	uint8_t *FORWARD, uint8_t *BACK)
{
	if (*FORWARD==1)
	{
		if ((menu_view != start_scr) && (menu_view != N))
		{
			*FORWARD=0;
			menu_st=scrol_down;
		}
		else
			*BACK=0;
	}

	if (*BACK==1)
	{
		if (menu_view != start_scr  && menu_view != N)
		{
			*BACK=0;
			menu_st=scrol_up;
		}
		else
			*BACK=0;
	}

	if (*CR==1)
	{
		*CR=0;
		menu_st=push;
	}
}

void cursor(int y) // функция рисования курсора для страниц меню
{

	y = y-Y*((y-1)/Y);

	for (int i=1;i<Y+1;i++)
	{
		if (i!=y)
		{
			sprintf(message," ");
			LCD_SetCursor(&lcd, 0, i-1);
			LCD_SendString(&lcd, message);
		}
	}
	LCD_SetCursor(&lcd, 0, (y-1));
	LCD_SendString(&lcd, ">");
}

void bbb()
{
	LCD_SetCursor(&lcd, 5, 2);
	LCD_SendString(&lcd, "*98*");

	if ( buttom_[buttomCR].state == enable )
	{
		buttom_[buttomCR].state=disable;
		menu_st=out_func;
	}
}


void menu(int thisMenu)//номер меню
{
	char messageMenu [32] = {0,};
	allSubmenuInThisMenu=0;
	int numbLine=0;


	//number_of_menu_titles =	sizeof(Menu)/sizeof(Menu[0]);	//вычисление кол-ва страниц меню - 15 - перенесено

	switch(menu_st)
	{
		case wait:
			switch (menu_view){

			case time_setting:
				viewTime (sTime.Hours,0);
				viewTime (sTime.Minutes,1);
				break;

			case setHours:
				viewTime (sTime.Hours,0);
				break;

			case setMinuts:
				viewTime (sTime.Minutes,1);
				break;

			case date_setting:
				viewTime (sDate.Date,0);
				viewTime (sDate.Month,1);
				viewTime (sDate.Year,2);
				break;

			case setDay:
				viewTime (sDate.Date,0);
				break;

			case setMonth:
				viewTime (sDate.Month,1);
				break;

			case setYear:
				viewTime (sDate.Year,2);
				break;
			}


			break;
		case push:
	// выполнить
			switch (thisMenu){//для того, чтобы не тратить время на обновление страницы полностью

						case blockAddressesLINE1:
						case blockAddressesLINE2:
						case blockAddressesLINE3:
						case blockAddressesLINE4:
						break;

						case sensPolLINE1:
						case sensPolLINE2:
						case sensPolLINE3:
						case sensPolLINE4:
						if (Menu [thisMenu].checkHandler)
							{menu_st=out_func;}
							break;
						case viewing_events:
						case setHours:
						case setMinuts:
						case setDay:
						case setMonth:
						case setYear:

						menu_st=out_func;
						break;

						case typeLine1:
						case typeLine2:
						case typeLine3:
						case typeLine4:



								switch (viewInMenu.coordinateCoursor){
								case 3:
										switch (thisMenu){
										uint8_t n;
										case typeLine1:
										n=0;
										line [n].typeLineSave^=1;
											break;
										case typeLine2:
										n=1;
										line [n].typeLineSave^=1;
											break;
										case typeLine3:
										n=2;
										line [n].typeLineSave^=1;
											break;
										case typeLine4:
										n=3;
										line [n].typeLineSave^=1;
											break;
										}
										Menu [thisMenu].checkHandler=0;
								break;
								case 4:
								menu_st=out_func;
								break;
								}
						break;
						default:
						LCD_Clear (&lcd);
						break;
			}

			if ((NULL!=Menu[thisMenu].Handler)&&(menu_st!=out_func)){
				menu_st=function;

			}
			else if (menu_st!=out_func){
				menu_st=print;

				//number_of_menu_titles =	sizeof(Menu)/sizeof(Menu[0]);	//вычисление кол-ва страниц м - перенесено
				int8_t n=0;
				for (int i=0; i<number_of_menu_titles; i++)	//до 15
				{
					if (Menu[i].Parent == menu_view)//поиск наследников
					{
					array[menu_view][n]=Menu[i].Key;//запись наследников
					n++;
					}
				}
				if (n>0){
					Menu [menu_view].prevCursorPosition=subMenuNumbArray;
					menu_view=array[menu_view][subMenuNumbArray];


					if (NULL!=Menu[menu_view].Handler){//если в наследнике есть функция
									menu_st=function;
								}
					else {subMenuNumbArray=0;}//позиция курсора в подменю
				}
			}
				//////////////
			//Menu [menu_view].checkHandler=0;!!!мешает блокировке адреса

			break;

/////////////////////////////////////////////////////////////////////////////////////////////////////

		case scrol_down:
			menu_st=wait;

			switch (thisMenu){

			case blockAddressesLINE1:
				numbLine++;
			case blockAddressesLINE2:
				numbLine++;
			case blockAddressesLINE3:
				numbLine++;
			case blockAddressesLINE4:
				numbLine++;

				numbLine=(4-numbLine);

			if (viewSensNumbLine[numbLine]>1)
			{viewSensNumbLine[numbLine]--;}
			//printBlockingAddress (&line[numbLine].addressStructSensor[viewSensNumbLine[numbLine]],unlock);
			printAddress (&line[numbLine].addressStructSensor[viewSensNumbLine[numbLine]]);

			break;
			case sensPolLINE1:
			case sensPolLINE2:
			case sensPolLINE3:
			case sensPolLINE4:
				if (viewEvent.viewValueAddress>1){
					viewEvent.viewValueAddress--;
				}
			menu_st=function;
			break;
			case viewing_events:
				if (viewEvent.numberEvent<viewEvent.maxEvent){
					viewEvent.numberEvent++;
					viewEvent.lastViewAddress = checkAddrViewEvent (viewEvent.lastViewAddress,PREVIOUS);
				}
			menu_st=function;
				break;


			case setHours:
			viewTimeUpOrDown (&sTime.Hours, down,0);
			break;
			case setMinuts:
			viewTimeUpOrDown (&sTime.Minutes, down,0);
			break;
			case setDay:
			viewTimeUpOrDown (&sDate.Date, down,0);
			break;
			case setMonth:
			viewTimeUpOrDown (&sDate.Month, down,checkCorrectDate (setMonth,down,&sDate));
			break;
			case setYear:
			viewTimeUpOrDown (&sDate.Year, down,checkCorrectDate (setYear,down,&sDate));
			break;
			case typeLine1:
			case typeLine2:
			case typeLine3:
			case typeLine4:
			buttom_[buttomFORWARD].state=disable;
			if (4 > viewInMenu.coordinateCoursor){viewInMenu.coordinateCoursor++;}
			cursor (viewInMenu.coordinateCoursor);

			break;
			default:
				menu_st=wait;
				int8_t allSubmenuInThisMenu=0;

					for (int i=0; i<number_of_menu_titles; i++)	//
						{
						if (Menu[i].Parent == Menu[thisMenu].Key)//поиск наследников
							{
							array[menu_view][allSubmenuInThisMenu]=Menu[i].Key;//запись наследников
							allSubmenuInThisMenu++;
							}
						}

						if (subMenuNumbArray<(allSubmenuInThisMenu-1)){subMenuNumbArray++;}
						if (Y==(subMenuNumbArray - ((subMenuNumbArray-1)/Y)*Y)){//переход на страницу выше
							LCD_Clear(&lcd);
							menu_st=print;
									}
						if (start_scr!=thisMenu){cursor(subMenuNumbArray+1);}
				break;
			}

			//

			break;

/////////////////////////////////////////////////////////////////////////////////////////////////////

		case scrol_up:
			menu_st=wait;
						switch (thisMenu){
						case blockAddressesLINE1:
							numbLine++;
						case blockAddressesLINE2:
							numbLine++;
						case blockAddressesLINE3:
							numbLine++;
						case blockAddressesLINE4:
							numbLine++;

		numbLine=(4-numbLine);
		if (viewSensNumbLine[numbLine]<(QUANTITY_ADDRESS-1))
		{viewSensNumbLine[numbLine]++;}
		//printBlockingAddress (&line[numbLine].addressStructSensor[viewSensNumbLine[numbLine]],unlock);
		printAddress (&line[numbLine].addressStructSensor[viewSensNumbLine[numbLine]]);
				break;
						case sensPolLINE1:
						case sensPolLINE2:
						case sensPolLINE3:
						case sensPolLINE4:
							if (viewEvent.viewValueAddress <
									stateBlockingAddr.end_address.addr8
									[viewEvent.viewValueLine-1]){
								viewEvent.viewValueAddress++;
							}
						menu_st=function;
						break;
				case viewing_events:
					if (viewEvent.numberEvent>1){
						viewEvent.numberEvent--;
						viewEvent.lastViewAddress = checkAddrViewEvent (viewEvent.lastViewAddress,NEXT);
					}
					menu_st=function;
				break;


				case setHours:
				viewTimeUpOrDown (&sTime.Hours, up, 24);
				break;
				case setMinuts:
				viewTimeUpOrDown (&sTime.Minutes, up, 60);
				break;

				//в каждой из последующих функций должна быть корректировка календарной даты
				case setDay:
				viewTimeUpOrDown (&sDate.Date, up, checkCorrectDate (setDay,up,&sDate));
				break;
				case setMonth:
				viewTimeUpOrDown (&sDate.Month, up,	checkCorrectDate (setMonth,up,&sDate));//возвращаемое значение - 12
				// и коррекция числа
				break;
				case setYear:
				viewTimeUpOrDown (&sDate.Year, up, checkCorrectDate (setYear,up,&sDate));
				break;

				case typeLine1:
				case typeLine2:
				case typeLine3:
				case typeLine4:
					buttom_[buttomBACK].state=disable;
					if (3 < viewInMenu.coordinateCoursor){viewInMenu.coordinateCoursor--;}
					cursor (viewInMenu.coordinateCoursor);
					break;
		default:
		menu_st=wait;
		int8_t allSubmenuInThisMenu=0;

		for (int i=0; i<number_of_menu_titles; i++)	//до 15
		{
			if (Menu[i].Parent == Menu[thisMenu].Key)//поиск наследников
			{
			array[menu_view][allSubmenuInThisMenu]=Menu[i].Key;//запись наследников
			allSubmenuInThisMenu++;
			}
		}
		if (subMenuNumbArray<1){subMenuNumbArray=1;}
		subMenuNumbArray--;
		if ((Y-1)==(subMenuNumbArray - ((subMenuNumbArray-1)/Y)*Y)){//переход на страницу ниже
			//if (subMenuNumbArray==(Y-1)){//переход на страницу ниже
				LCD_Clear(&lcd);

				menu_st=print;
			}
			cursor(subMenuNumbArray+1);
							break;
			}
			break;

		case out_func:
			LCD_Clear(&lcd);
			Menu [menu_view].checkHandler=0;
			for(int i=0; i<number_of_menu_titles; i++)
			{
				if (Menu[i].Key	== thisMenu)
					{menu_view=Menu[i].Parent;}
			}
			switch (thisMenu){
			case blockAddressesLINE1:
			case blockAddressesLINE2:
			case blockAddressesLINE3:
			case blockAddressesLINE4:
			case setEndAddrLINE1:
			case setEndAddrLINE2:
			case setEndAddrLINE3:
			case setEndAddrLINE4:
			case typeLine1:
			case typeLine2:
			case typeLine3:
			case typeLine4:

				//проверка изменений для записи событий в архив событий
			for (int numbline=0;numbline<4;numbline++){	//если параметр изменен - запись в архив событий
				if (stateBlockingAddr.end_address_save.addr8 [numbline]
										!=
						stateBlockingAddr.end_address.addr8 [numbline]) {
									stateBlockingAddr.end_address.addr8 [numbline]=stateBlockingAddr.end_address_save.addr8 [numbline];

									uint8_t numbName;

									switch (numbline){
									case 0:	numbName=endAddrEventLine1;	break;
									case 1:	numbName=endAddrEventLine2;	break;
									case 2:	numbName=endAddrEventLine3;	break;
									case 3:	numbName=endAddrEventLine4;	break;
									}


									freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)numbName)&0xFF, 0);
						}

				///изм-е типа линии: цифра/аналог
													if (line [numbline].typeLineSave !=line [numbline].typeLine ){
														line [numbline].typeLine = line [numbline].typeLineSave;

														uint8_t numbName;
														switch (line [numbline].typeLine){
														case analog:

															switch (numbline){
															case 0:	numbName=line1Analog;	break;
															case 1:	numbName=line2Analog;	break;
															case 2:	numbName=line3Analog;	break;
															case 3:	numbName=line4Analog;	break;
															}

															break;
														case digital:
															switch (numbline){
															case 0:	numbName=line1Digital;	break;
															case 1:	numbName=line2Digital;	break;
															case 2:	numbName=line3Digital;	break;
															case 3:	numbName=line4Digital;	break;
															}
															break;
														}
														freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)numbName)&0xFF, 0);
													}

			}

			//stateBlockingAddr.blockingAddress.Addrbool
			uint16_t name [4] = {blockAddrLINE1,blockAddrLINE2,blockAddrLINE3,blockAddrLINE4};
			for (int line=0;line<4;line++){
				for (int address=1;address<64;address++){
					if (stateBlockingAddr.blockingAddress.Addrbool[line][address]
											 !=
                        stateBlockingAddr.blockingAddressSave.Addrbool[line][address])
					{
						stateBlockingAddr.blockingAddress.Addrbool[line][address]=stateBlockingAddr.blockingAddressSave.Addrbool[line][address];
						freeAddressNextEvent=writeflesh(freeAddressNextEvent,(uint32_t)(name[line] |
								(address<<8)|
								(stateBlockingAddr.blockingAddress.Addrbool[line][address] << 16)) & 0xFFFFFF, 0);
					}
				}
			}
			/*конец проверки изменений для записи событий*/
			//запись данных в память
			//запись структуры крайних адресов во флеш одним 32х разрядным числом
			//+ заблокированные адреса 4х линий
				HAL_FLASH_Unlock(); //
				uint32_t dataNewAddress = searshNewDataAddress (START_ADDR_BLOCK,((sizeof (stateBlockingAddr.blockingAddress) + sizeof (stateBlockingAddr.end_address))+16));
				for (int i=0;i<4;i++){
					HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE,(dataNewAddress+i),0x00);
					}//признак начала пакета 0x00000000 (32бита)
				for (int i=0;i<4;i++){
					HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE,(dataNewAddress+4+i),(stateBlockingAddr.end_address.addr8[i] | ((line [i].typeLine) << 7)));
					}//конечные адреса линий

					for (uint8_t numbLine=0;numbLine<4;numbLine++){
						for (uint8_t numbSens=0;numbSens<64;numbSens++){
							HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE,((dataNewAddress + 4 + 4)+ (64*numbLine) + numbSens),stateBlockingAddr.blockingAddress.Addrbool[numbLine][numbSens]);
						}
					}//заблокированные извещатели по 63 адреса в 4х линиях

					for (uint8_t numb=0;numb<4;numb++){
						HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE,((dataNewAddress + 4 + 4)+ (64*4) + numb),0x00);
						}//признак конца пакета 0x00000000 (32бита)
					HAL_FLASH_Lock(); //

			//КОНЕЦ ЗАПИСИ заблокированных и конечных адресов в линии
					break;
			}
			menu_st=print;
			break;
		case function:

			for (int i=0; i<number_of_menu_titles; i++)
			{
				if (Menu[i].Key	== thisMenu){
					Menu[i].Handler();
					break;
				}
			}
			//menu_st=print;

			break;
		case print:
			int n=0;
			int YcoordCursor=1;

			int8_t allSubmenuInThisMenu=0;

				for (int i=0; i<number_of_menu_titles; i++)	//до 15
					{
					if (Menu[i].Parent == Menu[thisMenu].Key)//поиск наследников
						{
						array[menu_view][allSubmenuInThisMenu]=Menu[i].Key;//запись наследников
						allSubmenuInThisMenu++;
						}
					}

				for (int i=0;i<Y;i++){
					sprintf(message,Menu[array[menu_view][((subMenuNumbArray)/Y)*Y+i]].Caption);
											LCD_SetCursor(&lcd, 1, (YcoordCursor-1));
											LCD_SendString(&lcd, message);
											YcoordCursor++;
											//subMenuNumbArray++;
											last_heading_number_on_screen=subMenuNumbArray+i;
				}

		if (start_scr!=menu_view){cursor(subMenuNumbArray+1);}
		menu_st=wait;
			break;

		case back_menu:
		case back_menuPushUpDown:
			LCD_Clear(&lcd);

			switch (thisMenu){
			case blocking_addresses:

			case blockAddressesLINE1:

			case blockAddressesLINE2:

			case blockAddressesLINE3:

			case blockAddressesLINE4:

			case setEndAddrLINE1:
			case setEndAddrLINE2:
			case setEndAddrLINE3:
			case setEndAddrLINE4:
			case viewing_events:

				Menu [thisMenu].checkHandler=0;
				break;
			}

			for(int i=0; i<number_of_menu_titles; i++)
			{
				if (Menu[i].Key	== thisMenu)
				{
					for(int j=0; j<number_of_menu_titles; j++)
					{
						if (Menu[j].Key	== Menu[i].Parent){

							menu_view=Menu[j].Key;
							//нашли родителя, но нужно на ступень наверх,если выход при нажатии на соответствующее меню
							//так как при нажатии на выход, входим в меню глубже
							if (back_menu==menu_st){menu_view=Menu[menu_view].Parent;}

						subMenuNumbArray=Menu [menu_view].prevCursorPosition;}
					}
				}
			}
			menu_st=print;

			break;

		case exit_start_scr:
//			if (priority!= no_event)
//				menu_view = N;

//			else
			menu_view = start_scr;
			menu_st = wait;
			LCD_Clear(&lcd);
			break;

	}
}

void cleareMenuCheckHundler (void){
	for(int i=0; i<(sizeof(Menu)/sizeof(Menu[0]));i++)
			{
				Menu [i].checkHandler=0;
			}
}

void settingInFuncMenu (){
	number_of_menu_titles =	sizeof(Menu)/sizeof(Menu[0]);	//вычисление кол-ва страниц меню
}
