/*Замечания к алгоритму:
 * 1. Запись неисправностей адресных устройств при наличии ПОЖАР должна быть организована по-другому
 *
 *
 *
 *
 *
 *
 *
 * */



#include "myfunc.h"
#include "stm32f4xx_hal_uart.h"
#include "stm32f4xx_hal_def.h"

//#include "stm32f4xx_hal_uart.h"
//#include "STM32F4xx_HAL_RTC.h"
struct StatePower statePower;
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim6;
extern TIM_HandleTypeDef htim7;
extern TIM_HandleTypeDef htim8;

extern TIM_HandleTypeDef htim10;
extern TIM_HandleTypeDef htim11;
extern TIM_HandleTypeDef htim12;

extern TIM_HandleTypeDef htim14;
extern ADC_HandleTypeDef hadc1;
extern ADC_HandleTypeDef hadc2;
extern I2C_HandleTypeDef hi2c2;
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart6;
extern UART_HandleTypeDef huart3;

extern uint8_t subMenuNumbArray; // номер подменю в массиве array
extern char room_name [QUANTITY_ADDRESS][20];
extern char event_name[QUANTITY_EVENTS][40];
struct Line line [4];
const char viewTypeEvents [3][32]={//переделать!!!! address->type = строка, на
								"ДЫМОВОЙ     ",
								"ТЕМПЕРАТУРН.",
								"РУЧНОЙ      ",
								"НЕ ЗАДАН !!!"
						};
uint16_t count2Min;

extern uint8_t  stateCycle;		//синхронизация линий в 6.5 мс

extern struct StatePriority statePriority;
extern char message[32]; 		// сообщение на экран
LCD_I2C_t lcd;

extern MenuState menu_st;
extern MenuKey menu_view;
extern ViewInMenu viewInMenu;

extern RTC_HandleTypeDef hrtc;
extern sMenuItem Menu[];

RTC_TimeTypeDef sTime;
RTC_DateTypeDef sDate;

float adc_power_voltage;		// напряжение питания
float adc_battery_voltage;	// напряжение батареи
_Bool checkRTCevent;

uint8_t viewSensNumbLine [4]={1,1,1,1};

struct StateBlockingAddr stateBlockingAddr;
struct ViewEvent viewEvent;

uint32_t selectFlashEvent [2]={0x080A0000,0x080C0000};
struct BuzzEvent buzzEvent = {0};

uint8_t eventData[BUFF_SIZE];

myBuf_t rdata[BUFF_SIZE] = {0xFFFF,};
myBuf_t rdata0[BUFF_SIZE] = {0};
myBuf_t rdatam[BUFF_SIZE] = {0};
myBuf_t wdata2[BUFF_SIZE]= {0};
myBuf_t wdata[BUFF_SIZE]= {0};
myBuf_t wdata3[64]= {0};
uint16_t page_namber=0; // номер страницы для записи
uint32_t res_addr22; // свободный адрес для записи во FLASH
uint8_t bit_of_code=0;	// номер бита кода посылки


uint32_t freeAddressNextEvent=0x080A0000;
uint32_t lastViewAddressEvent=0x080A0000;


uint8_t address_number;	// номер адреса датчика
uint8_t addressAttempt=0;


STpos sss=scrol;
STpos ssd=scrol;

StateDev dev_state=close;
//event_priority priority=no_event;
StateBuz buzz=stop;
StateBuz deff=reboot;
StateBuz firee=reboot;

int8_t hours,minutes,seconds;
int8_t day, month, year;

int flag1=1;
int check=0;
uint8_t flag_fire_delay=0; // флаг задержки в 2 минуты при пожаре

struct Buttom buttom_ [4];

_Bool lineStabilization=0;

void Set_Time(uint8_t hours, uint8_t minutes, uint8_t seconds);
void Set_Date(uint8_t day, uint8_t month, uint8_t year);
void Tet_Date(int8_t *day, int8_t *month, int8_t *year);
void Tet_Time(int8_t *hours, int8_t *minutes, int8_t *seconds);
void View_Date(void);
void View_Time(void);

void checkPushButton (int);

void HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc){
	//HAL_GPIO_TogglePin (KVIT_FAULT_GPIO_Port,KVIT_FAULT_Pin);//для отладки
	checkRTCevent=1;

}
void HAL_RTCEx_WakeUpTimerEventCallback (RTC_HandleTypeDef *hrtc){


}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *htim){

	if (htim->Instance == USART1){//line1

		state_comparator (line1_,inputLine);
	}
	if (htim->Instance == UART4){//line2

			state_comparator (line2_,inputLine);
		}
	if (htim->Instance == USART6){//line3

			state_comparator (line3_,inputLine);
		}
	if (htim->Instance == USART3){//line4

			state_comparator (line4_,inputLine);
		}
}

void saveAnswer (uint8_t numbLine){
	uint16_t answer;

	switch (numbLine){
	case line1_:
			if ((TIM1->CCR4)>(TIM1->CCR3)){answer=(TIM1->CCR4)-(TIM1->CCR3);}	//14.05.24
	//		else {answer=(TIM1->CCR4 + 65535)-(TIM1->CCR3);}					//14.05.24
		break;
	case line2_:
			if ((TIM5->CCR1)>(TIM5->CCR2)){answer=(TIM5->CCR1)-(TIM5->CCR2);}
			break;
	case line3_:
			if ((TIM8->CCR1)>(TIM8->CCR2)){answer=(TIM8->CCR1)-(TIM8->CCR2);}
			break;
	case line4_:
			if ((TIM3->CCR2)>(TIM3->CCR1)){answer=(TIM3->CCR2)-(TIM3->CCR1);}
			break;
	}
///////////////////ОБЩЕЕ///////////////////////////////////////

	if ((answer < 10) || (answer > 399)) {//если ответ не попадает в пределы
		line [numbLine].addressStructSensor[line [numbLine].address].checkLineAnswer=0;		//ответ не устраивает
	}
	else {
		line [numbLine].addressStructSensor[line [numbLine].address].checkLineAnswer=1;		//ответ получен!
		line [numbLine].addressStructSensor[line [numbLine].address].defect_cnt=0;			//сброс счетчика неисправности
		if (answer < 15){answer = 15;}																	//от 16.06.22
		if ((answer >100) && (answer < 400)) {answer = 100;}		//от 12.04.22
		line [numbLine].addressStructSensor[line [numbLine].address].answer_ms = answer-15;
		if (line [numbLine].addressStructSensor[line [numbLine].address].answer_ms
							>
			line [numbLine].addressStructSensor[line [numbLine].address].fireTreshold){
				line [numbLine].addressStructSensor[line [numbLine].address].fire_cnt++;
						if (line [numbLine].addressStructSensor[line [numbLine].address].fire_cnt > line [numbLine].addressStructSensor[line [numbLine].address].fireCntTreshold){
							line [numbLine].addressStructSensor[line [numbLine].address].fire_cnt = 0;
							//ПОЖАР по накоплению
							if (noMake == line [numbLine].addressStructSensor[line [numbLine].address].fire){
								line [numbLine].addressStructSensor[line [numbLine].address].fire=makeWrite;
								statePriority.high=on;							//необработанное событие
							}
						}
					}
					else {line [numbLine].addressStructSensor[line [numbLine].address].fire_cnt=0;}
					//сохранение значения
	}
}

void HAL_TIM_IC_CaptureCallback (TIM_HandleTypeDef *htim){
if (htim->Instance == TIM1){
	saveAnswer (line1_);
		}
if (htim->Instance == TIM5){
	saveAnswer (line2_);
		}
if (htim->Instance == TIM8){
	saveAnswer (line3_);
		}
if (htim->Instance == TIM3){
	saveAnswer (line4_);
		}
}

void HAL_TIM_PWM_PulseFinishedCallback (TIM_HandleTypeDef *htim){
	if (htim->Instance == TIM10){


	}
}

void lineAnalysis (uint8_t numbLine){	//прерывание таймера ожидания ответа линии

//////////общая часть////////////////////////
state_comparator (numbLine,outputLine);
if (lineStabilization){
		if ((!line [numbLine].addressStructSensor[line [numbLine].address].checkLineAnswer)&&(unlock==line [numbLine].addressStructSensor[line [numbLine].address].block)){	//если ответ не получен или не устроил
				line [numbLine].addressStructSensor[line [numbLine].address].defect_cnt++;
					if (line [numbLine].addressStructSensor[line [numbLine].address].defect_cnt > line [numbLine].addressStructSensor[line [numbLine].address].defectCntTreshold){
							line [numbLine].addressStructSensor[line [numbLine].address].defect_cnt = 0;
							//НЕИСПРАВНОСТЬ по накоплению
								if (noMake == line [numbLine].addressStructSensor[line [numbLine].address].defect){
										line [numbLine].addressStructSensor[line [numbLine].address].defect = makeWrite;//чтобы не повторялась
										statePriority.medium=on;//необработанное событие
										}
									//должно быть записано в архив не только после сброса ПОЖАР!!!!!
									}
					}
}
}

void HAL_TIM_PeriodElapsedCallback (TIM_HandleTypeDef *htim)
{
	static uint8_t flag_clear=0;
///////////////////////////////////////////////////////////////////////////////////
	if(htim->Instance == TIM6)         //синхронизация сдвига линий 1-2-3-4 в 8 мс
					{
				startCycle (&stateCycle);
					}
////////////////////////////////////////////////
////////время ожидания линий///////////////////

	////////////////////////////////////////////////
	////////время ожидания линий///////////////////

		if (htim->Instance == TIM1){
			lineAnalysis (line1_);
		}
		if (htim->Instance == TIM5){
				lineAnalysis (line2_);
			}
		if (htim->Instance == TIM8){
				lineAnalysis (line3_);
			}
		if (htim->Instance == TIM3){
				lineAnalysis (line4_);
			}

	/////////////////////////////////////////////////////////////////////

///////конец времени ожидания линий/////////////
////////////////////////////////////////////////


///////////////////////////////////////////////
////////ПОЖАР задержанный -> 100 срабатываний по 1.2 с = 2 минуты
	if(htim->Instance == TIM12){
		count2Min+=1;

		if (100==count2Min){
			relayOnOff (relayAlarm,on);
			count2Min=0;
			HAL_TIM_Base_Stop_IT(&htim12);
		}

	}
/////////////////////////////////////////////////////////////////
	if(htim->Instance == TIM7)         ///////////// выход из меню через 20с бездействия
		{
			if ((1!=statePriority.high)&&(1!=statePriority.low)&&(1!=statePriority.medium)){
				menu_st=exit_start_scr;
			}

		}
/////////////////////////////////////////////////////////////////////////////////////////////////////////
	if(htim->Instance == TIM11)         ///////////// устранение дребезга
			{
		TIM7->CNT=1;//ПЕРЕзапуск таймера выхода из меню = 20 с

			if (!(BUTTON_CR_GPIO_Port->IDR & BUTTON_CR_Pin)){//если кнопка нажата
				checkPushButton (buttomCR);
						}
			///////////////////////////////////////////////////////////////////
			else if (!(BUTTON_FORWARD_GPIO_Port->IDR & BUTTON_FORWARD_Pin)){
				checkPushButton (buttomFORWARD);
									}
			///////////////////////////////////////////////////////////////////
			else if (!(BUTTON_BACK_GPIO_Port->IDR & BUTTON_BACK_Pin)){
				checkPushButton (buttomBACK);
												}
			///////////////////////////////////////////////////////////////////
			else {TIM11->CR1&=~(TIM_CR1_CEN);}
	if ((!(BUTTON_FORWARD_GPIO_Port->IDR & BUTTON_FORWARD_Pin))&&(!(BUTTON_BACK_GPIO_Port->IDR & BUTTON_BACK_Pin)))
//переход к меню выше
	{
		switch (menu_view){//для того, чтобы не тратить время на обновление страницы полностью
						case start_scr:
						break;

						case blockAddressesLINE1:
						case blockAddressesLINE2:
						case blockAddressesLINE3:
						case blockAddressesLINE4:
						case setEndAddrLINE1:
						case setEndAddrLINE2:
						case setEndAddrLINE3:
						case setEndAddrLINE4:
						menu_st=out_func;
						break;
						default:
						Menu [menu_view].checkHandler=0;
						menu_st=back_menuPushUpDown;
						break;
		}
	}

	}
}

void checkPushButton (int i){
//stateClamped становится 1 после фиксации нажатия. Далее снова обрабатывается событие нажатия
	if (!buttom_[i].stateClamped){
		buttom_[i].count++;
							if (buttom_[i].count>buttom_[i].setCount){
								buttom_[i].stateClamped=1;
								buttom_[i].state=enable;//кнопка таки нажата
								statePriority.low=enable;
								//TIM11->CR1&=~(TIM_CR1_CEN);
								//HAL_TIM_Base_Stop_IT(&htim12);//сброс таймера пожар задержанный
							}
	}

	else {
						buttom_[i].countClamped++;

						if (buttom_[i].countClamped > buttom_[i].setCountClamped){
							statePriority.low=enable;
							buttom_[i].countClamped=0;
							buttom_[i].state=enable;//кнопка таки нажата
						}
					}
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin==BUTTON_CR_Pin)
	{
		buttom_[buttomCR].count=0;
		buttom_[buttomCR].state=0;

		TIM11->CR1|=(TIM_CR1_CEN);		//TIM ON
	}

	if(GPIO_Pin==BUTTON_BACK_Pin)
	{
		buttom_[buttomBACK].count=0;
		buttom_[buttomBACK].countClamped=0;
		buttom_[buttomBACK].state=0;
		buttom_[buttomBACK].stateClamped=0;

		TIM11->CR1|=(TIM_CR1_CEN);		//TIM ON
	}

	if(GPIO_Pin==BUTTON_FORWARD_Pin)
	{
		buttom_[buttomFORWARD].count=0;
		buttom_[buttomFORWARD].countClamped=0;
		buttom_[buttomFORWARD].state=0;
		buttom_[buttomFORWARD].stateClamped=0;

		TIM11->CR1|=(TIM_CR1_CEN);		//TIM ON
	}

	if ((KZ1_Pin==GPIO_Pin)||(KZ2_Pin==GPIO_Pin)||(KZ3_Pin==GPIO_Pin)||(KZ4_Pin==GPIO_Pin)){
		{
			uint8_t numbLine;
			switch (GPIO_Pin){
			case KZ1_Pin:numbLine=0;break;
			case KZ2_Pin:numbLine=1;break;
			case KZ3_Pin:numbLine=2;break;
			case KZ4_Pin:numbLine=3;break;
			}
			line [numbLine].countKZline++;
			if ((noMake == line [numbLine].KZline)&&(10 < line [numbLine].countKZline)){
				line [numbLine].countKZline=0;line [numbLine].KZline = makeWrite;}

		statePriority.medium=on;							//необработанное событие
		}
	}
	else {for (int i=0;i<4;i++){line [i].KZline=0;}	}
}

void Start_fun()
{
	Menu [blockAddressesLINE1].checkHandler=0;
	Menu [blockAddressesLINE2].checkHandler=0;
	Menu [blockAddressesLINE3].checkHandler=0;
	Menu [blockAddressesLINE4].checkHandler=0;

	for (int j=1;j<5;j++){
			for (int i=0;i<64;i++){

				line[j-1].addressStructSensor[i].Line=j;
				line[j-1].addressStructSensor[i].number=i;
				line[j-1].addressStructSensor[i].block=lock;
				line[j-1].addressStructSensor[i].checkLineAnswer=1;
			}
			line [j-1].address=1;//!!!!!
	}

	buttom_[buttomFORWARD].count=0;				//счетчик нажатия
	buttom_[buttomFORWARD].countClamped=0;		//счетчик удержания
	buttom_[buttomFORWARD].setCount=2;			//установка
	buttom_[buttomFORWARD].setCountClamped=10;
	buttom_[buttomFORWARD].state=0;				//состояние. после обработки сбрасывается
	buttom_[buttomFORWARD].stateClamped=0;		//состояние. после обработки сбрасывается

	buttom_[buttomBACK].count=0;				//счетчик нажатия
	buttom_[buttomBACK].countClamped=0;			//счетчик удержания
	buttom_[buttomBACK].setCount=2;				//установка
	buttom_[buttomBACK].setCountClamped=10;		//установка
	buttom_[buttomBACK].state=0;				//состояние. после обработки сбрасывается
	buttom_[buttomBACK].stateClamped=0;			//состояние. после обработки сбрасывается

	buttom_[buttomCR].count=0;					//счетчик нажатия
	buttom_[buttomCR].countClamped=0;			//счетчик удержания
	buttom_[buttomCR].setCount=2;				//установка
	buttom_[buttomCR].setCountClamped=10;		//установка
	buttom_[buttomCR].state=0;					//состояние. после обработки сбрасывается
	buttom_[buttomCR].stateClamped=0;			//состояние. после обработки сбрасывается

	settingInFuncMenu ();



	 /*set ADC and TIM2 20ms*/
	LCD_Init(&lcd, &hi2c2, 0x27, 16, 4);
	LCD_Backlight(&lcd, 1);
	LCD_Clear(&lcd);
	LCD_Blink(&lcd, 0);

	ADC1->CR1 = ADC_CR1_EOCIE;
	ADC2->CR1 = ADC_CR1_EOCIE;
	ADC1->CR2 &= ~ADC_CR2_EXTSEL;
	ADC1->CR2 = (ADC_CR2_EXTSEL_2 | ADC_CR2_EXTSEL_1 | ADC_CR2_ADON | ADC_CR2_EXTEN_0) ;
	ADC2->CR2 &= ~ADC_CR2_EXTSEL;
	ADC2->CR2 = (ADC_CR2_EXTSEL_2 | ADC_CR2_EXTSEL_1 | ADC_CR2_ADON | ADC_CR2_EXTEN_0) ;
	TIM2->CR2 &=~ TIM_CR2_MMS;
	TIM2->CR2 |= TIM_CR2_MMS_1;
	HAL_TIM_Base_Start(&htim2);//для АЦП 1раз / 20 мс

	HAL_GPIO_WritePin(LedPowerGreen_GPIO_Port, LedPowerGreen_Pin, 0);		//выкл индикации основного питания
	HAL_GPIO_WritePin(LedBatteryGreen_GPIO_Port, LedBatteryGreen_Pin, 0);	//выкл индикации резервного питания

	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4,0);								//аварийный светодиод основного питания
	HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_4);

	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2,0);								//аварийный светодиод резервного питания
	HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_2);

	HAL_GPIO_WritePin(BATTERY_ON_OFF_GPIO_Port, BATTERY_ON_OFF_Pin, 0);			//включение аварийного питания

	Rus_Menu();
	menu (menu_view);

	HAL_TIM_Base_Start_IT(&htim7);//бездействие 20 секунд

	readBlockingAddress ();

	//настройка канала ЗАХВАТА линии 1
	TIM1->CCER|=TIM_CCER_CC3E;
	TIM1->CCER|=TIM_CCER_CC4E;
	TIM1->DIER|=TIM_DIER_CC4IE;		//CC4 interrupt enabled
	TIM1->DIER|=TIM_DIER_UIE;

	//настройка канала ЗАХВАТА линии 2
	TIM5->CCER|=TIM_CCER_CC1E;
	TIM5->CCER|=TIM_CCER_CC2E;
	TIM5->DIER|=TIM_DIER_CC1IE;		//CC1 interrupt enabled
	TIM5->DIER|=TIM_DIER_UIE;
	//настройка канала ЗАХВАТА линии 3
	TIM8->CCER|=TIM_CCER_CC1E;
	TIM8->CCER|=TIM_CCER_CC2E;
	TIM8->DIER|=TIM_DIER_CC1IE;		//CC1 interrupt enabled
	TIM8->DIER|=TIM_DIER_UIE;
	//настройка канала ЗАХВАТА линии 4
	TIM3->CCER|=TIM_CCER_CC1E;
	TIM3->CCER|=TIM_CCER_CC2E;
	TIM3->DIER|=TIM_DIER_CC2IE;		//CC2 interrupt enabled
	TIM3->DIER|=TIM_DIER_UIE;


	TIM11->DIER|=TIM_DIER_UIE;	//дребезг кнопок 32 мс на одно прерывание
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	if(hadc->Instance == ADC2){//основное питание
		adc_power_voltage=((float)HAL_ADC_GetValue(&hadc2))/143.87;
		//X(В)= (((ADC * 3.3)/4095) * 24 В) / 8.625
		//8.625 - это коэффициент = 24 В питания / 2.7826 В на АЦП.
		if (adc_power_voltage>PowerVoltageNorm)								//основное напряжение в норме
		{
			HAL_GPIO_WritePin(LedPowerGreen_GPIO_Port, LedPowerGreen_Pin, 1);
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4,0);						//скважность 0 - шим выключен - подсветка
			HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_4);
			HAL_GPIO_WritePin(BATTERY_ON_OFF_GPIO_Port, BATTERY_ON_OFF_Pin, 1);	//выключение резервного питания
			if (on == statePower.switchToReservePower){
				statePower.switchToReservePower=off;
				freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)reservePowerOff)&0xFF, 0);
			}
		}

		if (adc_power_voltage<PowerVoltageLow)
			{
			HAL_GPIO_WritePin(BATTERY_ON_OFF_GPIO_Port, BATTERY_ON_OFF_Pin, 0);//включение резервного питания
			HAL_GPIO_WritePin(LedPowerGreen_GPIO_Port, LedPowerGreen_Pin, 0);
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4,2000);					//включение красной подсветки
			HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_4);
			if (off == statePower.switchToReservePower){
				statePower.switchToReservePower=on;
							freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)mainPowerOff)&0xFF, 0);
						}
			}
	}

	if(hadc->Instance == ADC1){//резервное питание
		adc_battery_voltage=((float)HAL_ADC_GetValue(&hadc1))/143.87;
		//X(В)= (((ADC * 3.3)/4095) * 24 В) / 8.625
		//8.625 - это коэффициент = 24 В питания / 2.7826 В на АЦП.
		//////////////////////////////////////////////////////////////////////////
		//РЕЗЕРВНОЕ ПИТАНИЕ//

		if (adc_battery_voltage>PowerBatteryNorm)
		{
			HAL_GPIO_WritePin(LedBatteryGreen_GPIO_Port, LedBatteryGreen_Pin, 1);
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2,0);						//скважность красной подсветки 0
			HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_2);
		}

		if (adc_battery_voltage<PowerBatteryLow)
			{
				HAL_GPIO_WritePin(LedBatteryGreen_GPIO_Port, LedBatteryGreen_Pin, 0);
				__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2,2000);
				HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_2);
			}
	}
    // Считывание и обновление результата АЦП
   // AD_RES = HAL_ADC_GetValue(&hadc1);
}

void Blocking_Addresses()
{
	switch (menu_view){

	case blockAddressesLINE1:
		blockAddressesLINE (1);
		break;
	case blockAddressesLINE2:
		blockAddressesLINE (2);
			break;
	case blockAddressesLINE3:
		blockAddressesLINE (3);
			break;
	case blockAddressesLINE4:
		blockAddressesLINE (4);
			break;
	}

		menu_st=wait;
}

void Setting_The_End_Address()
{
	switch (menu_view){

		case setEndAddrLINE1:
			setEndAddrLINE (1);
			break;
		case setEndAddrLINE2:
			setEndAddrLINE (2);
				break;
		case setEndAddrLINE3:
			setEndAddrLINE (3);
				break;
		case setEndAddrLINE4:
			setEndAddrLINE (4);
				break;
		}
}
	void setEndAddrLINE (uint8_t line) {
	char mesSetEndAddrLINE [32]	={0,};

				if(! Menu [menu_view].checkHandler){ //первое вхождение в функцию
				viewInMenu.numbInFuncSetAddr[line-1]=stateBlockingAddr.end_address.addr8 [line-1];
				stateBlockingAddr.end_address_save.addr8 [line-1]=stateBlockingAddr.end_address.addr8 [line-1];
				LCD_Clear(&lcd);

				sprintf(mesSetEndAddrLINE," Конечный адрес");
				Rus_Word(mesSetEndAddrLINE);
				LCD_SetCursor(&lcd, 0, 1);
				LCD_SendString(&lcd, mesSetEndAddrLINE);

				Menu [menu_view].checkHandler=1;

				sprintf(mesSetEndAddrLINE," линии %01d = %02d",line,viewInMenu.numbInFuncSetAddr[line-1]);
				Rus_Word(mesSetEndAddrLINE);
				LCD_SetCursor(&lcd, 0, 2);
				LCD_SendString(&lcd, mesSetEndAddrLINE);
				}

				else {
					sprintf(mesSetEndAddrLINE," линии %01d = %02d",line,viewInMenu.numbInFuncSetAddr[line-1]);
						Rus_Word(mesSetEndAddrLINE);
						LCD_SetCursor(&lcd, 0, 2);
						LCD_SendString(&lcd, mesSetEndAddrLINE);

						//////////////////////////////////



						if (buttom_[buttomFORWARD].state==enable && buttom_[buttomBACK].state==disable)
						{
							buttom_[buttomFORWARD].state=disable;
							viewInMenu.numbInFuncSetAddr[line-1]++;

							if (viewInMenu.numbInFuncSetAddr[line-1]>QUANTITY_ADDRESS-1)
								viewInMenu.numbInFuncSetAddr[line-1]=(QUANTITY_ADDRESS-1);
						}

						if (buttom_[buttomFORWARD].state==disable && buttom_[buttomBACK].state==enable)
						{
							buttom_[buttomBACK].state=disable;

							if (viewInMenu.numbInFuncSetAddr[line-1]<1)
										{viewInMenu.numbInFuncSetAddr[line-1]=1;}
							viewInMenu.numbInFuncSetAddr[line-1]--;
						}

						if (buttom_[buttomCR].state==enable)
						{
							buttom_[buttomCR].state=disable;

							stateBlockingAddr.end_address_save.addr8 [line-1]=viewInMenu.numbInFuncSetAddr[line-1];
							//в out_func сравниваются старые значения с новыми для записи события
							menu_st=out_func;
						}
				}


}
void Sensor_Polling()
{

	switch (menu_view){
			case sensPolLINE1:
				viewValueAddress (1);
				break;
			case sensPolLINE2:
				viewValueAddress (2);
					break;
			case sensPolLINE3:
				viewValueAddress (3);
					break;
			case sensPolLINE4:
				viewValueAddress (4);
					break;
			}
}
void viewValueAddress (uint8_t numbLine){
	char messSensorPolling [4][32]	={0,};

				if(! Menu [menu_view].checkHandler){ //первое вхождение в функцию
					viewEvent.viewValueLine=numbLine;
					viewEvent.viewValueAddress=1;
					LCD_Clear(&lcd);
				Menu [menu_view].checkHandler=1;

				sprintf(messSensorPolling[0],"КОНТР. ТЕКУЩЕГО ");
				sprintf(messSensorPolling[1],"ПАРАМЕТРА АДРЕСА");
					for (uint8_t i=0;i<2;i++){
					Rus_Word(messSensorPolling[i]);
					LCD_SetCursor(&lcd, 0, i);
					LCD_SendString(&lcd, messSensorPolling[i]);
						}
				}

	sprintf(messSensorPolling[2],"АДРЕС:%02d%02d",
			viewEvent.viewValueLine,viewEvent.viewValueAddress);

	if (0 == stateBlockingAddr.end_address.addr8 [numbLine-1]){
			sprintf(messSensorPolling[3],"ЛИНИЯ ЗАБЛОКИРОВ");
		}
	/*
	union BlockingAddress{
			_Bool Addrbool	[4][64];
			uint32_t Addr32 [64];
		}blockingAddress;			// 256 байт на bool
	*/
	//line[i-1].addressStructSensor[viewSensNumbLine[i-1]].block
	else if (lock == line[viewEvent.viewValueLine - 1].addressStructSensor[viewEvent.viewValueAddress].block){
		sprintf(messSensorPolling[3],"ЗАБЛОКИРОВАН    ");
	}
	else {sprintf(messSensorPolling[3],"                ");


	//если ответа от адреса не было
	if (noMake!=line[viewEvent.viewValueLine - 1].addressStructSensor[viewEvent.viewValueAddress].defect){
		sprintf(messSensorPolling[3],"НЕТ ОТВЕТА      ");
	}
	else {
		sprintf(messSensorPolling[3],"%02d",
		line[viewEvent.viewValueLine - 1].addressStructSensor[viewEvent.viewValueAddress].answer_ms);}//перевести в проценты, температуру
	}


	for (uint8_t i=2;i<4;i++){
						Rus_Word(messSensorPolling[i]);
						LCD_SetCursor(&lcd, 0, i);
						LCD_SendString(&lcd, messSensorPolling[i]);
					}
}
void Viewing_Events()//
{
	char messageViewing_Events[4] [32] = {0,};
	menu_st=wait;
	uint8_t timedata [6];
	//вход в функцию - копирование адреса, следующего за последним записанным событием
	if (0x00 == Menu [menu_view].checkHandler){
		Menu [menu_view].checkHandler=1;//вход в функцию выполнен

		viewEvent.lastViewAddress=freeAddressNextEvent-1;//голова функции просмотра
		viewEvent.numberEvent=1;
		//поиск всех событий в обоих банках (9 и 10)
		viewEvent.maxEvent= searshAllEvent (viewEvent.lastViewAddress);
	}
					//НАЧАЛО ЧТЕНИЯ ИЗ ПАМЯТИ
					//на каждое событие по 19 байт
	//name_event - 4 байта
	//blockAddrLINE1...4: 0x00 + блок/разблок + адрес + номер луча
					//name_event,var,sTime.Hours,sTime.Minutes,sTime.Seconds,sDate.Date,sDate.Month,sDate.Year
					//данные выделены 0x00000000 с двух сторон
					//_Bool readFlashEvent;
					uint32_t eventReadAddress = searshPreviousDataAddress (viewEvent.lastViewAddress,(sizeof (eventData)) , NOAllEvent);//8 - 4 стартовых и 4 финишных нулей
					//event.lastViewAddress=eventReadAddress-1;//

					for (uint8_t i=4;i<15;i++){
						uint8_t data=*(__IO uint8_t*)(eventReadAddress+i);
						switch (i){
						case 7:			//event_name_ST
							sprintf(messageViewing_Events [1],"                ");
							sprintf(messageViewing_Events [2],"                ");
							uint8_t addr= (*(__IO uint8_t*)(eventReadAddress+i-1)) ;//исп-я в трёх последующих событиях
							uint8_t l= (*(__IO uint8_t*)(eventReadAddress+i-2))  ;

								switch ((uint8_t)data){
								case fire_event:
								sprintf(messageViewing_Events [1],"ПОЖАР АДРЕС:%02d%02d",*(__IO uint8_t*)(eventReadAddress+i-2),*(__IO uint8_t*)(eventReadAddress+i-1));
								sprintf(messageViewing_Events [2],"ТИП:%s",
								viewTypeEvents[line[l-1].addressStructSensor[addr].type]);
									break;
								case alarm_event:
								sprintf(messageViewing_Events [1],"ТРЕВОГА         ");
								sprintf(messageViewing_Events [2],"ПОЖАР Задержан-й");
									break;
								case firePushReset:
								sprintf(messageViewing_Events [1],"НАЖАТА КНОПКА   ");
								sprintf(messageViewing_Events [2],"СБРОСА сигнПОЖАР");
									break;
								case fault_event:
								sprintf(messageViewing_Events [1],"НЕИСПР АДР:%02d%02d ",*(__IO uint8_t*)(eventReadAddress+i-2),*(__IO uint8_t*)(eventReadAddress+i-1));
								sprintf(messageViewing_Events [2],"ТИП:%s",
								viewTypeEvents[line[l-1].addressStructSensor[addr].type]);
									break;
								case faultPushReset:
								sprintf(messageViewing_Events [1],"НАЖАТА КНОПКА   ");
								sprintf(messageViewing_Events [2],"СБРОСА сигНЕИСПР");
									break;
								case resetEvent:
								sprintf(messageViewing_Events [1],"ВЫПОЛНЕН СБРОС  ");
								sprintf(messageViewing_Events [2],"ТЕКУЩИХ СОБЫТИЙ ");
								break;
								case defect_event:

								break;
								case protection_event:

												break;
								case battary_event:

												break;
								case end_adress_event:

												break;
								case block_event:

												break;
								case mainPowerOff:
									sprintf(messageViewing_Events [1],"ПЕРЕХОД НА      ");
									sprintf(messageViewing_Events [2],"АВАРИЙНОЕ ПИТ-Е ");

												break;
								case reservePowerOff:
									sprintf(messageViewing_Events [1],"ПЕРЕХОД НА      ");
									sprintf(messageViewing_Events [2],"ОСНОВНОЕ ПИТАНИЕ");

												break;
								case deviceON:
									sprintf(messageViewing_Events [1],"                ");
									sprintf(messageViewing_Events [2],"ПРИБОР ВКЛЮЧЕН  ");

												break;
								case cleareArchive:
									sprintf(messageViewing_Events [1],"                ");
									sprintf(messageViewing_Events [2],"  АРХИВ ОЧИЩЕН  ");

									break;
								case endAddrEventLine1:
																	sprintf(messageViewing_Events [1],"КОНЕЧНЫЙ АДРЕС  ");
																	sprintf(messageViewing_Events [2],"ЛИНИИ 1 = %02d  ",stateBlockingAddr.end_address.addr8 [0]);

																	break;
								case endAddrEventLine2:
																	sprintf(messageViewing_Events [1],"КОНЕЧНЫЙ АДРЕС  ");
																	sprintf(messageViewing_Events [2],"ЛИНИИ 2 = %02d  ",stateBlockingAddr.end_address.addr8 [1]);

																	break;
								case endAddrEventLine3:
																	sprintf(messageViewing_Events [1],"КОНЕЧНЫЙ АДРЕС  ");
																	sprintf(messageViewing_Events [2],"ЛИНИИ 3 = %02d  ",stateBlockingAddr.end_address.addr8 [2]);

																	break;
								case endAddrEventLine4:
																	sprintf(messageViewing_Events [1],"КОНЕЧНЫЙ АДРЕС  ");
																	sprintf(messageViewing_Events [2],"ЛИНИИ 4 = %02d  ",stateBlockingAddr.end_address.addr8 [3]);

																	break;
								case blockAddrLINE1://4,5,6,7 байты
									data=*(__IO uint8_t*)(eventReadAddress+i-1);
									sprintf(messageViewing_Events [1],"  АДРЕС 01%02d    ", data);
									data=*(__IO uint8_t*)(eventReadAddress+i-2);
									checkDataLockUnlock (data,messageViewing_Events [2]);
																	break;
								case blockAddrLINE2://4,5,6,7 байты
									data=*(__IO uint8_t*)(eventReadAddress+i-1);
									sprintf(messageViewing_Events [1],"  АДРЕС 02%02d    ", data);
									data=*(__IO uint8_t*)(eventReadAddress+i-2);
									checkDataLockUnlock (data,messageViewing_Events [2]);
																	break;
								case blockAddrLINE3://4,5,6,7 байты
									data=*(__IO uint8_t*)(eventReadAddress+i-1);
									sprintf(messageViewing_Events [1],"  АДРЕС 03%02d    ", data);
									data=*(__IO uint8_t*)(eventReadAddress+i-2);
									checkDataLockUnlock (data,messageViewing_Events [2]);
																	break;
								case blockAddrLINE4://4,5,6,7 байты
									data=*(__IO uint8_t*)(eventReadAddress+i-1);
									sprintf(messageViewing_Events [1],"  АДРЕС 04%02d    ", data);
									data=*(__IO uint8_t*)(eventReadAddress+i-2);
									checkDataLockUnlock (data,messageViewing_Events [2]);
																	break;
								case line1Analog:
									sprintf(messageViewing_Events [1],"ТИП ЛИНИИ 1 ИЗМ ");
									sprintf(messageViewing_Events [2],"НА АНАЛОГОВЫЙ   ");break;
								case line2Analog:
									sprintf(messageViewing_Events [1],"ТИП ЛИНИИ 2 ИЗМ ");
									sprintf(messageViewing_Events [2],"НА АНАЛОГОВЫЙ   ");break;
								case line3Analog:
									sprintf(messageViewing_Events [1],"ТИП ЛИНИИ 3 ИЗМ ");
									sprintf(messageViewing_Events [2],"НА АНАЛОГОВЫЙ   ");break;
								case line4Analog:
									sprintf(messageViewing_Events [1],"ТИП ЛИНИИ 4 ИЗМ ");
									sprintf(messageViewing_Events [2],"НА АНАЛОГОВЫЙ   ");break;

								case line1Digital:
									sprintf(messageViewing_Events [1],"ТИП ЛИНИИ 1 ИЗМ ");
									sprintf(messageViewing_Events [2],"НА ЦИФРОВОЙ     ");break;
								case line2Digital:
									sprintf(messageViewing_Events [1],"ТИП ЛИНИИ 2 ИЗМ ");
									sprintf(messageViewing_Events [2],"НА ЦИФРОВОЙ     ");break;
								case line3Digital:
									sprintf(messageViewing_Events [1],"ТИП ЛИНИИ 3 ИЗМ ");
									sprintf(messageViewing_Events [2],"НА ЦИФРОВОЙ     ");break;
								case line4Digital:
									sprintf(messageViewing_Events [1],"ТИП ЛИНИИ 4 ИЗМ ");
									sprintf(messageViewing_Events [2],"НА ЦИФРОВОЙ     ");break;
								case KZline1:
									sprintf(messageViewing_Events [1],"КОРОТКОЕ ЗАМЫК-Е");
									sprintf(messageViewing_Events [2],"ЛИНИИ 1         ");break;
								case KZline2:
									sprintf(messageViewing_Events [1],"КОРОТКОЕ ЗАМЫК-Е");
									sprintf(messageViewing_Events [2],"ЛИНИИ 2         ");break;
								case KZline3:
									sprintf(messageViewing_Events [1],"КОРОТКОЕ ЗАМЫК-Е");
									sprintf(messageViewing_Events [2],"ЛИНИИ 3         ");break;
								case KZline4:
									sprintf(messageViewing_Events [1],"КОРОТКОЕ ЗАМЫК-Е");
									sprintf(messageViewing_Events [2],"ЛИНИИ 4         ");break;
								}

										if (viewEvent.maxEvent<100){
											sprintf(messageViewing_Events [0],"СОБЫТИЕ:%02d из %02d",viewEvent.numberEvent,viewEvent.maxEvent);
										}
										else {
											sprintf(messageViewing_Events [0],"СОБЫТИЕ:%02d из%02d",viewEvent.numberEvent,viewEvent.maxEvent);
										}

								for (uint8_t i=0;i<3;i++){
									Rus_Word(messageViewing_Events [i]);
									LCD_SetCursor(&lcd, 0, i);
									LCD_SendString(&lcd,messageViewing_Events [i]);
								}
							break;

						case 8:			//var
							break;
						case 9:
						case 10:
						case 11:

						case 12:
						case 13:
						case 14:
							timedata [i-9]=data;
							break;
						}
					}
					sprintf(messageViewing_Events [3],"%02d:%02d:%02d %02d%02d%02d",
							timedata [0],timedata [1],timedata [2],timedata [3],timedata [4],timedata [5]);
							Rus_Word(messageViewing_Events [3]);
							LCD_SetCursor(&lcd, 0, 3);
							LCD_SendString(&lcd,messageViewing_Events [3]);
}

void back1()
{
	menu_st = back_menu;
}




void viewTypeLine (uint8_t numbline){
	char mesViewTypeLine [4] [32]	={0,};

				if(! Menu [menu_view].checkHandler){ //первое вхождение в функцию
					Menu [menu_view].checkHandler=1;
					LCD_Clear(&lcd);

				sprintf(mesViewTypeLine [0],"ТЕКУЩ.ТИП ЛИНИИ");
							switch (line [numbline].typeLineSave){
							case analog:
								sprintf(mesViewTypeLine [1],"...АНАЛОГОВЫЙ..");
								sprintf(mesViewTypeLine [2],"ИЗМ.НА ЦИФРОВОЙ");
								break;
							case digital:
								sprintf(mesViewTypeLine [1],"...ЦИФРОВОЙ....");
								sprintf(mesViewTypeLine [2],"ИЗМ.НА АНАЛОГОВ");
								break;
							}

				sprintf(mesViewTypeLine [3],"НАЗАД          ");

				for (uint8_t i=0;i<4;i++){
					Rus_Word(mesViewTypeLine [i]);
					LCD_SetCursor(&lcd, 1, i);
					LCD_SendString(&lcd, mesViewTypeLine [i]);
				}
				viewInMenu.coordinateCoursor=3;
				cursor (viewInMenu.coordinateCoursor);
				}
}

void viewTypeLineS (){
	switch (menu_view){
	case typeLine1:
		viewTypeLine (line1_);
		break;
	case typeLine2:
		viewTypeLine (line2_);
			break;
	case typeLine3:
		viewTypeLine (line3_);
			break;
	case typeLine4:
		viewTypeLine (line4_);
			break;
	}
}
void CopyArchive (){
		char mesCopyArchive [32]	= {0,};
		uint8_t numbSector [2] = {9,10};

		LCD_Clear(&lcd);
		sprintf(mesCopyArchive,"ФУНКЦИЯ");
		Rus_Word(mesCopyArchive);
		LCD_SetCursor(&lcd, 0, 0);
		LCD_SendString(&lcd, mesCopyArchive);
		sprintf(mesCopyArchive,"НЕ РЕАЛИЗОВАНА  ");
		Rus_Word(mesCopyArchive);
		LCD_SetCursor(&lcd, 0, 1);
		LCD_SendString(&lcd, mesCopyArchive);

		HAL_Delay(1000);//1 с
	menu_st=out_func;
}
void CleareArchive ()
{
	char mesCleareArchive [32]	= {0,};
	uint8_t numbSector [2] = {9,10};

	LCD_Clear(&lcd);
	sprintf(mesCleareArchive,"ПРОЦЕСС ОЧИСТКИ");
	Rus_Word(mesCleareArchive);
	LCD_SetCursor(&lcd, 0, 0);
	LCD_SendString(&lcd, mesCleareArchive);
	sprintf(mesCleareArchive,"АРХИВА ЗАПУЩЕН");
	Rus_Word(mesCleareArchive);
	LCD_SetCursor(&lcd, 0, 1);
	LCD_SendString(&lcd, mesCleareArchive);
	sprintf(mesCleareArchive,"ОЖИДАЙТЕ 3 сек");
	Rus_Word(mesCleareArchive);
	LCD_SetCursor(&lcd, 0, 3);
	LCD_SendString(&lcd, mesCleareArchive);

	HAL_FLASH_Unlock();
	FLASH_Erase_Sector (numbSector [0], FLASH_VOLTAGE_RANGE_1);
	HAL_FLASH_Lock();

	HAL_Delay(1000);//1 с

	HAL_FLASH_Unlock();
	FLASH_Erase_Sector (numbSector [1], FLASH_VOLTAGE_RANGE_1);
	HAL_FLASH_Lock();

	//NVIC_SystemReset();//перезапуск микроконтроллера!

	freeAddressNextEvent=0x080A0000;
	lastViewAddressEvent=0x080A0000;

	HAL_RTC_GetTime(&hrtc,&sTime,RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc,&sDate,RTC_FORMAT_BIN);

    //запись в архив "АРХИВ ОЧИЩЕН"
	freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)cleareArchive)&0xFF, 0);
	menu_st=out_func;

}

void exit1()
{
	menu_st=exit_start_scr;
}

void Alarm_Check()
{
	char messageViewing_Events[4] [32] = {0,};
	HAL_GPIO_WritePin (Relay_FAULT_GPIO_Port,Relay_FAULT_Pin,1);
	HAL_GPIO_WritePin(KVIT_FAULT_GPIO_Port, KVIT_FAULT_Pin, 1);		//вкл индикации неиспр
	HAL_GPIO_WritePin (Relay_FIRE_GPIO_Port,Relay_FIRE_Pin,1);
	HAL_GPIO_WritePin(KVIT_FIRE_GPIO_Port, KVIT_FIRE_Pin, 1);		//вкл индикации ПОЖАР

	ringerSet (ringFire,on);

	sprintf(messageViewing_Events [0],"   СИРЕНА-МС    ");
	sprintf(messageViewing_Events [1],"  ПРОВЕРКА ЦПК  ");
	sprintf(messageViewing_Events [2],"ВЫДАЧА СИГНАЛ-ИИ");
	for (uint8_t i=0;i<3;i++){
		Rus_Word(messageViewing_Events [i]);
		LCD_SetCursor(&lcd, 0, i);
		LCD_SendString(&lcd,messageViewing_Events [i]);
									}
	for (uint16_t i =0; i<16;i++){
					sprintf(messageViewing_Events [3],"                ");
					LCD_SetCursor(&lcd, 0, 3);
					LCD_SendString(&lcd,messageViewing_Events [3]);
		for (uint8_t j=0;j<17;j++){


			sprintf(messageViewing_Events [3],"*");
			LCD_SetCursor(&lcd, j, 3);
			LCD_SendString(&lcd,messageViewing_Events [3]);
			HAL_Delay(10);//10 мс
		}
	}

	ringerSet (ringFire,off);
	HAL_GPIO_WritePin (Relay_FAULT_GPIO_Port,Relay_FAULT_Pin,0);
	HAL_GPIO_WritePin(KVIT_FAULT_GPIO_Port, KVIT_FAULT_Pin, 0);		//вЫкл индикации неиспр
	HAL_GPIO_WritePin (Relay_FIRE_GPIO_Port,Relay_FIRE_Pin,0);
	HAL_GPIO_WritePin(KVIT_FIRE_GPIO_Port, KVIT_FIRE_Pin, 0);		//вЫкл индикации ПОЖАР
	exit1 ();
}

uint32_t writeflesh(uint32_t nextAddress,uint32_t name_event, uint8_t var)
{

	uint8_t wdata2[BUFF_SIZE] = {0x00,0x00,0x00,0x00,
			(uint8_t)((name_event >> 24)&0xFF), (uint8_t)((name_event >> 16)&0xFF),
			(uint8_t)((name_event >> 8)&0xFF),(uint8_t)name_event,
			var,sTime.Hours,sTime.Minutes,sTime.Seconds,sDate.Date,sDate.Month,sDate.Year,
			0x00,0x00,0x00,0x00,0x00}; // массив из восьми полезных значений и ключей (0x00 00 00 00) до и (0x00 00 00 00 00)после значений - изменить на меньшее

	HAL_FLASH_Unlock();

	for (uint8_t i=0;i<BUFF_SIZE;i++){
			HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE,(nextAddress+i),wdata2[i]);
			}
	//запись завершена. Далее поиск следующего свободного адреса

	HAL_FLASH_Lock();

return searshNextEventAddress ((nextAddress+sizeof (eventData )),sizeof (eventData ),SAVE);


};



void vvod_func_time(uint8_t *button_f,uint8_t *button_b, int8_t *var,uint8_t max_var)
{
	if ( *button_f == 1 )
	{
		*button_f=0;
		*var=*var+1;

		if(*var>max_var)
			*var=0;

		Set_Time(hours,minutes,seconds);
	}

	if ( *button_b == 1 )
	{
		*button_b=0;
		*var=*var-1;

		if (*var<0)
			*var=max_var;

		Set_Time(hours,minutes,seconds);
	}
}

void vvod_func_date(uint8_t *button_f,uint8_t *button_b, int8_t *var,uint8_t max_var)
{
	if ( *button_f == 1 )
	{
		*button_f=0;
		*var=*var+1;

		if(*var>max_var)
			*var=0;

		Set_Date(day, month, year);
	}

	if ( *button_b == 1 )
	{
		*button_b=0;
		*var=*var-1;

		if (*var<0)
			*var=max_var;

		Set_Date(day, month, year);
	}
}

void SetTimeInMenu (){
	char message [32]={0,};
	switch (menu_view){
			case setHours:
			LCD_SetCursor(&lcd, 0, 0);
			break;
			case setMinuts:
			LCD_SetCursor(&lcd, 0, 1);
			break;

			}
		LCD_SendString(&lcd, "*");

		sprintf(message,"Часы     %02d", sTime.Hours);
		Rus_Word(message);
		LCD_SetCursor(&lcd, 1, 0);
		LCD_SendString(&lcd, message);

		sprintf(message,"Минуты   %02d", sTime.Minutes);
		Rus_Word(message);
		LCD_SetCursor(&lcd, 1, 1);
		LCD_SendString(&lcd, message);

		sprintf(message,"Назад");
		Rus_Word(message);
		LCD_SetCursor(&lcd, 1, 2);
		LCD_SendString(&lcd, message);


}

void SetDateInMenu () {
	char message [32]={0,};
		switch (menu_view){
				case setDay:
				LCD_SetCursor(&lcd, 0, 0);
				break;
				case setMonth:
				LCD_SetCursor(&lcd, 0, 1);
				break;
				case setYear:
				LCD_SetCursor(&lcd, 0, 2);
				break;
				}
			LCD_SendString(&lcd, "*");

			sprintf(message,"Число    %02d", sDate.Date);
			Rus_Word(message);
			LCD_SetCursor(&lcd, 1, 0);
			LCD_SendString(&lcd, message);

			sprintf(message,"Месяц    %02d", sDate.Month);
			Rus_Word(message);
			LCD_SetCursor(&lcd, 1, 1);
			LCD_SendString(&lcd, message);

			sprintf(message,"Год      %02d", sDate.Year);
			Rus_Word(message);
			LCD_SetCursor(&lcd, 1, 2);
			LCD_SendString(&lcd, message);

			sprintf(message,"Назад");
			Rus_Word(message);
			LCD_SetCursor(&lcd, 1, 3);
			LCD_SendString(&lcd, message);
}
void viewTime (uint8_t* data,uint8_t yCoordinate){
	char messageMenu [32] = {0,};

	HAL_RTC_GetTime(&hrtc,&sTime,RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc,&sDate,RTC_FORMAT_BIN);


	sprintf(messageMenu,"%02d", data);
	Rus_Word(messageMenu);
	LCD_SetCursor(&lcd, 10, yCoordinate);
	LCD_SendString(&lcd, messageMenu);
}
viewTimeUpOrDown (uint8_t * data, uint8_t upOrDown, uint8_t limit){
	HAL_RTC_GetTime(&hrtc,&sTime,RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc,&sDate,RTC_FORMAT_BIN);

	switch (upOrDown){
	case down:
		if (*data<2){*data=2;
		}
		(*data)--;
		break;
	case up:
		if (*data>(limit-1)){*data=(limit-1);
				}
				(*data)++;
			break;
	}

	HAL_RTC_SetTime(&hrtc,&sTime,RTC_FORMAT_BIN);
	HAL_RTC_SetDate(&hrtc,&sDate,RTC_FORMAT_BIN);


}


void Set_Time(uint8_t hours, uint8_t minutes, uint8_t seconds)
{
	sTime.Hours=hours;
  sTime.Minutes=minutes;
  sTime.Seconds=seconds;
	//HAL_RTC_SetTime(&hrtc,&sTime,RTC_FORMAT_BIN);

}

		void Tet_Time(int8_t *hours, int8_t *minutes, int8_t *seconds)
{
	*hours=sTime.Hours;
  *minutes=sTime.Minutes;
  *seconds=sTime.Seconds;
	//HAL_RTC_SetTime(&hrtc,&sTime,RTC_FORMAT_BIN);

}

		void Tet_Date(int8_t *day, int8_t *month, int8_t *year)
{
	*day=sDate.Date;
  *month=sDate.Month;
  *year=sDate.Year;


}



		void Set_Date(uint8_t day, uint8_t month, uint8_t year)
{
	sDate.Date=day;
  sDate.Month=month;
  sDate.Year=year;
	//HAL_RTC_SetDate(&hrtc,&sDate,RTC_FORMAT_BIN);

}
		void View_Date(void){
		sprintf(message,"%02d.%02d.%02d",sDate.Date,sDate.Month,sDate.Year);
		LCD_SetCursor(&lcd, 4, 2);
		LCD_SendString(&lcd, message);
}
		void View_Time(void){
		sprintf(message,"%02d:%02d:%02d", sTime.Hours, sTime.Minutes,sTime.Seconds);
		LCD_SetCursor(&lcd, 4, 3);
		LCD_SendString(&lcd, message);
}




		void checkBlockAddress (struct Sensor *address){
			char messageStr[32]={0,};

			switch (address->block){
						case unlock:
							sprintf(messageStr,"РАЗБЛОКИРОВАН");
							break;

						case lock:
							sprintf(messageStr," ЗАБЛОКИРОВАН");
										break;
						}
			Rus_Word(messageStr);
			LCD_SetCursor(&lcd, 1, 3);
			LCD_SendString(&lcd, messageStr);
		}
		void printAddress (struct Sensor *address){
			char messageStr2[32]={0,};
			sprintf(messageStr2,"адрес %02d%02d", address->Line, address->number);
			Rus_Word(messageStr2);
			LCD_Home (&lcd);
			LCD_SetCursor(&lcd, 0, 2);
			LCD_SendString(&lcd, messageStr2);

			checkBlockAddress (address);
		}

		void runFireAddress (struct Sensor *address){
			char messageViewing_Events[4] [32] = {0,};

			relayOnOff (relayFire,on); 			//туда же вкл индикации ПОЖАР и вкл звуковой сигн-ии
			address->kvit=1;
			HAL_TIM_Base_Start_IT(&htim12);		//"ПОЖАР ЗАД"
			//запись в архив
			freeAddressNextEvent=writeflesh (freeAddressNextEvent,(uint32_t)(
					fire_event |
					(  (uint32_t)address->number << 8 )   |
					(  (uint32_t)address->Line   << 16)
					) , 0);

			Menu [viewing_events].checkHandler=0;//если мы внутри функции, то нужно сбросить этот бит
			Viewing_Events ();
		}

		void runFaultAddress (struct Sensor *address,_Bool archivOnly){
					char messageViewing_Events[4] [32] = {0,};

					//запись в архив
					freeAddressNextEvent=writeflesh (freeAddressNextEvent,(uint32_t)(
							fault_event |
							(  (uint32_t)address->number << 8 )   |
							(  (uint32_t)address->Line   << 16)
							) , 0);

					if (!archivOnly){
						relayOnOff (relayFault,on); 			//туда же вкл индикации НЕИСПР и вкл звуковой сигн-ии
						Menu [viewing_events].checkHandler=0;	//если мы внутри функции, то нужно сбросить этот бит
						Viewing_Events ();
					}
		}

		void printBlockingAddress (struct Sensor *address,_Bool lockUnlock){
			char messageStr [32]={0,};
			char messageStr2[32]={0,};
			if(Menu [menu_view].checkHandler){
				address->block=lockUnlock;//общая структура каждого адреса

				//stateBlockingAddr.blockingAddress.Addrbool [(address->Line)-1][address->number]=lockUnlock;
				stateBlockingAddr.blockingAddressSave.Addrbool [(address->Line)-1][address->number]=lockUnlock;
				menu_st=out_func;
			}
			else {		//static view!
				//вход в функцию


						LCD_Clear(&lcd);

						sprintf(messageStr,"Блокировка");
						Rus_Word(messageStr);
						LCD_SetCursor(&lcd, 0, 0);
						LCD_SendString(&lcd, messageStr);
						sprintf(messageStr,"адреса ЛИНИИ %01d",address->Line);
						Rus_Word(messageStr);
						LCD_SetCursor(&lcd, 0, 1);
						LCD_SendString(&lcd, messageStr);

						printAddress (address);
			}
			Menu [menu_view].checkHandler=1;

			checkBlockAddress (address);

		}
		void blockAddressesLINE (uint8_t i){
			//прийдется ввести задержку из за слишком быстрого изменения параметра
			HAL_Delay(300);//0.3 с

			if (line[i-1].addressStructSensor[viewSensNumbLine[i-1]].block==unlock)
				{
				printBlockingAddress (&line[i-1].addressStructSensor[viewSensNumbLine[i-1]],lock);
				}
			else
				{
				printBlockingAddress (&line[i-1].addressStructSensor[viewSensNumbLine[i-1]],unlock);
				}

		}

uint8_t checkCorrectDate (uint8_t menu, uint8_t upOrDown, RTC_DateTypeDef *dataDate){

			uint8_t maxValue=0;
			uint8_t daysInMonth [13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
//год считается високосным, если номер этого года делится нацело на 4,
//за исключением тех, которые делятся нацело на 100 и не делятся на 400.
  if((dataDate->Year %4==0)&&(!((dataDate->Year%100==0) && (dataDate->Year%400!=0))))
				{daysInMonth [2]=29;}//високосный год

switch (menu){
case setDay:
	maxValue=daysInMonth [dataDate->Month];
	if ((dataDate->Date) > maxValue){(dataDate->Date) = maxValue;}

break;
case setMonth:
	//если текущее число больше, чем в следующем месяце - изменение текущего числа
	uint8_t nextMonth;
	uint8_t nextMaxMonth;

		if (up==upOrDown){nextMonth= (dataDate->Month) + 1;}//следующий месяц
		else if ((dataDate->Month) > 1){nextMonth= ((dataDate->Month) - 1);}
		else {nextMonth=1;}

	if (nextMonth>12){nextMonth=12;}
	nextMaxMonth = daysInMonth [nextMonth];//максимальное кол-во дней следующего месяца
	if ((dataDate->Date) > nextMaxMonth){dataDate->Date = nextMaxMonth;}

	HAL_RTC_SetTime(&hrtc,&sTime,RTC_FORMAT_BIN);
	HAL_RTC_SetDate(&hrtc,&sDate,RTC_FORMAT_BIN);
	maxValue=12;
break;
case setYear://независимо от прибавления или вычитания
	//если текущий год високосный и сейчас 29 февраля - исправить на 28е
	if ((29==daysInMonth [2])&&(29==dataDate->Date )){
		dataDate->Date = 28;
	}
	HAL_RTC_SetTime(&hrtc,&sTime,RTC_FORMAT_BIN);
	HAL_RTC_SetDate(&hrtc,&sDate,RTC_FORMAT_BIN);
	maxValue=99;
break;
}
			return maxValue;
		}

uint32_t searshNextEventAddress(uint32_t startAddrSector,	uint16_t sizeByteData, _Bool readAndSave){
	_Bool sectorFlash=0;
	uint32_t Addr [2] = {0x080A0000,0x080C0000};
		if ((0x080A0000<=startAddrSector)&&(0x080BFFFF>=startAddrSector)){sectorFlash=0;}
		else if ((0x080C0000<=startAddrSector)&&(0x080DFFFF>=startAddrSector)){sectorFlash=1;}
		else if (startAddrSector>0x080DFFFF){startAddrSector=0x080DFFFF;}
		else {return startAddrSector;}//типа защиты

	uint32_t returnAddr = searshNewDataAddress(startAddrSector,	sizeByteData);

		if (0x00==returnAddr){//если место не найдено в первом банке, найдется во-втором
			switch (readAndSave){
			case READ:
				returnAddr = searshNewDataAddress (Addr[(sectorFlash^=1)],sizeof (eventData ));
			  			if (0x00==returnAddr){
			  				//ПАМЯТЬ НЕСПРАВНА! - требуется замена микроконтроллера
			  			while (1){
			  				viewErrorMK (flash);
			  					}
			  			}
				break;
			case SAVE:
				eraseBank(&sectorFlash);

				returnAddr=Addr [sectorFlash];
				break;
			}

		  	}

	return returnAddr;
}

void eraseBank (_Bool * sectorFlash){
	uint8_t sector;
	uint8_t numbSector [2] = {9,10};
	HAL_FLASH_Unlock();
	FLASH_Erase_Sector (numbSector [(*sectorFlash^=1)], FLASH_VOLTAGE_RANGE_1);
	HAL_FLASH_Lock();
}

uint32_t searshNewDataAddress(uint32_t startAddrSector,	uint16_t sizeByteData){
	uint16_t count_byte = sizeByteData;
	uint32_t returnAddr = startAddrSector;
	uint8_t sectorFlash;
	uint32_t addrFlash [2]={0x080A0000,0x080C0000};
	_Bool sector;

	if ((0x080A0000<=startAddrSector)&&(0x080BFFFF>=startAddrSector)){sectorFlash=9;sector=0;}
	else if ((0x080C0000<=startAddrSector)&&(0x080DFFFF>=startAddrSector)){sectorFlash=10;sector=1;}
	else if ((0x080E0000<=startAddrSector)&&(0x080FFFFF>=startAddrSector)){sectorFlash=11;}
	else {return startAddrSector;}//типа защиты

	while(count_byte)
	{
		if(0xFF == *(uint8_t*)returnAddr ++) {count_byte--;}
		else {count_byte = sizeByteData;}


		//if(returnAddr > (startAddrSector + 50)) // для проверки - работает//
		if(returnAddr > (addrFlash [sector] + 127*1024)) // если достигнут конец флеша (128кБайт)
		{
			switch (sectorFlash){
			case 9:
			case 10:
			return 0;
			break;
			case 11:	//для заблокированных адресов
			FLASH_Erase_Sector (sectorFlash, FLASH_PSIZE_WORD);
			return startAddrSector;     // устанавливаем адрес для записи с самого начала сектора 11
			break;
			}
		}
	}
	return returnAddr -= sizeByteData;
}

uint32_t searshPreviousDataAddress (uint32_t startReadSector,	uint16_t sizeByteData, _Bool All){

	uint32_t finishAddress;
	if (!All){
	//если последняя запись была выполнена в конце другого сектора
	if ((startReadSector+1-16) < 0x080A0000){	//последняя запись была сделана в секторе 10
		startReadSector=0x080DFFFF;			//последний адрес сектора 10
		finishAddress=0x080C0000;
	}
	else if (((startReadSector+1-16) < 0x080C0000)&&((startReadSector+1)>=0x080C0000)){//последняя запись была сделана в секторе 9
			startReadSector=0x080BFFFF;//последний адрес сектора 9
			finishAddress=0x080A0000;
		}

	//если последняя запись была выполнена в данном секторе
		else if ((0x080A0000<=startReadSector)&&(0x080BFFFF>=startReadSector)){finishAddress=0x080A0000;}
		else if ((0x080C0000<=startReadSector)&&(0x080DFFFF>=startReadSector)){finishAddress=0x080C0000;}
		else if ((0x080E0000<=startReadSector)&&(0x080FFFFF>=startReadSector)){finishAddress=0x080E0000;}
	}
	else {
		if ((0x080A0000<=startReadSector)&&(0x080BFFFF>=startReadSector)){finishAddress=0x080A0000;}
		else if ((0x080C0000<=startReadSector)&&(0x080DFFFF>=startReadSector)){finishAddress=0x080C0000;}
		else if ((0x080E0000<=startReadSector)&&(0x080FFFFF>=startReadSector)){finishAddress=0x080E0000;}
	}

	uint8_t cntZeroAfter=4;
	uint8_t cntZeroprev=4;
	uint16_t count_byte=(sizeByteData-8);
	uint8_t state=0;
	// поиск начинается с конца страницы
	for (uint32_t addr = startReadSector; addr>=finishAddress; addr--){
		switch (state){
		case 0:
			if (0x00 == *(__uint8_t*)addr){
				cntZeroAfter--;
				if (0==cntZeroAfter){
					state=1;
				}
			}
			else {cntZeroAfter=4;}
		break;
		case 1:
			count_byte--;
			if (0==count_byte){
				state=2;
			}
			break;
		case 2:
			if (0x00 == *(__uint8_t*)addr){
				cntZeroprev--;
				if (0==cntZeroprev){
					return addr;
				}
			}
			else {cntZeroAfter=4;
			cntZeroprev=4;
			state=0;
			}
			break;
		}
	}

	//ежели записей не обнаружено
	if (0x080E0000 == finishAddress){
			return finishAddress;}
	else {return 0;}
}

void viewErrorMK (uint8_t codeError){
	char messStr [4] [32]={0,};

	switch (codeError){
	case flash:
		sprintf(messStr [0],"МИКРОКОНТРОЛЛЕР ");
		Rus_Word(messStr [0]);
		sprintf(messStr [1],"  НЕИСПРАВЕН !  ");
		Rus_Word(messStr [1]);
		sprintf(messStr [3]," КОД: ФЛЭШ      ");
		Rus_Word(messStr [3]);
break;
	}
	for (uint8_t i=0;i<4;i++){
		LCD_SetCursor(&lcd, 0, i);
		LCD_SendString(&lcd, messStr [i]);
	}

}
void readBlockingAddress (){//отдельная функция только для чтения заблокированных и конечных адресов,
	//типа линий (цифра/аналог) - старший разряд в 4х байтах последних адресов
	//НАЧАЛО ЧТЕНИЯ ИЗ ПАМЯТИ
	//чтение последних адресов (4 байта)+ заблокированные адреса 256 (байт)
	//данные выделены 0x00000000 с двух сторон
	//если память переполняется с адреса 0x080E0000 на (1024*127), память этого сектора стирается
	//и запись начинается снова с адреса 0x080E0000
	uint32_t startReadAddress = searshPreviousDataAddress ((START_ADDR_BLOCK+(1024*127)),(sizeof (stateBlockingAddr.blockingAddress) + sizeof (stateBlockingAddr.end_address)) + 8, NOAllEvent);

	if (0==startReadAddress){//ошибка чтения памяти, ибо заполнение памяти анализируется при записи данных
		while (1){
		viewErrorMK (flash);
		}
		/*
		HAL_FLASH_Unlock();
		FLASH_Erase_Sector (sector11, FLASH_PSIZE_WORD);
		HAL_FLASH_Lock();
		startReadAddress=START_ADDR_BLOCK;
		*/
	}

	else {startReadAddress+=4;}//отсекание 4х байт нулей

	stateBlockingAddr.end_address.addr32 = (*(__IO uint32_t*)startReadAddress) & 0x7F7F7F7F ;	//извлечение конечных адресов линий

	for (int i=0;i<4;i++){//если записей конечных адресов изначально в памяти не было			!!!
		if (63 < stateBlockingAddr.end_address.addr8[i]){stateBlockingAddr.end_address.addr8[i]=0;}
	}

	stateBlockingAddr.end_address_save.addr32=stateBlockingAddr.end_address.addr32;				//!!!

	for (uint8_t i=0;i<4;i++){
		line [i].typeLine= (*(__IO uint32_t*)startReadAddress)&(0x80 << (8*i)) ? 1 : 0;
		line [i].typeLineSave=line [i].typeLine;												//!!!!
	}


	for (int i=0;i<4;i++){
		if (stateBlockingAddr.end_address.addr8[i]>63){stateBlockingAddr.end_address.addr8[i]=63;}
		}

	for (uint8_t numbLine=0;numbLine<4;numbLine++){
		for (uint8_t numbSens=0;numbSens<64;numbSens++){
			stateBlockingAddr.blockingAddress.Addrbool[numbLine][numbSens]=*(__IO uint8_t*)((startReadAddress + 4)+64*numbLine+numbSens);
			stateBlockingAddr.blockingAddressSave.Addrbool[numbLine][numbSens]=stateBlockingAddr.blockingAddress.Addrbool[numbLine][numbSens];//!!!
		}
	}
	//КОНЕЦ ЧТЕНИЯ ИЗ ПАМЯТИ
	//копирование блокировки адресов из структуры stateBlockingAddr в структуры адресов sensor
for (uint8_t numbLine = 0;numbLine<4;numbLine++){
	for (uint8_t addr=1;addr<64;addr++){
		line [numbLine].addressStructSensor[addr].block=stateBlockingAddr.blockingAddress.Addrbool [numbLine][addr];
		stateBlockingAddr.blockingAddressSave.Addrbool [numbLine][addr]=stateBlockingAddr.blockingAddress.Addrbool [numbLine][addr];//
		//для выхода из ф-ии блокировки адреса при отсутствии изменения параметра - по аналогии с конечным адресом
	}
}
	//КОНЕЦ копирования блокировки
}
//////////////////////////////////////////////////////////////////////////////////////

uint32_t searshAllEvent (uint32_t addr){
	uint32_t count=0;
	uint32_t countAddr=addr+1;
	uint32_t addrFlash [2]={0x080A0000,0x080C0000};
	_Bool sector;

	if ((0x080A0000<=addr)&&(0x080BFFFF>=addr)){sector=0;}
	else if ((0x080C0000<=addr)&&(0x080DFFFF>=addr)){sector=1;}

	while ((countAddr>(addrFlash[sector]+1))&&(countAddr=searshPreviousDataAddress ((countAddr-1),sizeof (eventData),AllEvent))){
		count++;
	}

	addr=(addrFlash[(sector^=1)]+1023*127);//
	countAddr=addr+1;
	while ((countAddr>(addrFlash[sector]+1))&&(countAddr=searshPreviousDataAddress ((countAddr-1),sizeof (eventData),AllEvent))){
			count++;
		}

	return count;
}
uint32_t checkAddrViewEvent (uint32_t addr,_Bool prevAndNext){
	switch (prevAndNext){
	case PREVIOUS:
		if ((addr-sizeof (eventData)) < 0x080A0000){
			addr=searshPreviousDataAddress ((0x80E0000 + 1023*127),(sizeof (eventData)) , NOAllEvent);
		}
		else {addr-=sizeof (eventData);}
		break;
	case NEXT:
		if ((addr+sizeof (eventData)) > (0x80E0000 + 1023*127)){
			addr=(0x80A0000 + sizeof (eventData)-1);
		}
		else {addr+=sizeof (eventData);}
			break;
	}

	return addr;
}
void checkDataLockUnlock (uint8_t data, char *str){

switch (data){
	case unlock:
		sprintf(str," РАЗБЛОКИРОВАН  ");
	break;
	case lock:
		sprintf(str," ЗАБЛОКИРОВАН   ");
	break;
	}
}

void startCycle (uint8_t *state){

	exit_line (*state);

	(*state)++;
	if ((*state)>3){(*state)=0;}
}
void exit_line (uint8_t numbline){
	uint16_t kvit;
	if (0==stateBlockingAddr.end_address.addr8[numbline]){return;} //ежели конечный адрес линии = 0
/////////////////////////////
	//поиск следующего адреса
	do {line[numbline].address++;}//следующий адрес

		while ((lock == stateBlockingAddr.blockingAddress.Addrbool[numbline][line[numbline].address])
								&&
			((line[numbline].address <= stateBlockingAddr.end_address.addr8[numbline])
			|| (line[numbline].address <= 63)));
/////////////////////////////


	if ((line[numbline].address > 63)||(line[numbline].address > stateBlockingAddr.end_address.addr8[numbline])){
			line[numbline].address=1;
			if (lock == stateBlockingAddr.blockingAddress.Addrbool[numbline][line[numbline].address])
			{
				return;
					}
	}

	kvit = (line [numbline].addressStructSensor[line[numbline].address].kvit) ? 0x40 : 0x00;

	switch (numbline){
case line1_:
	//while ((USART1->SR&USART_SR_TXE)==0){}//ожидание готовности передатчика
	USART1->DR=(line[numbline].address | kvit);
	USART1->CR1|=(USART_CR1_TCIE);//Transmission Complete Interrupt Enable

	break;
case line2_:
	//while ((UART4->SR&USART_SR_TXE)==0){}//ожидание готовности передатчика
	UART4->DR=(line[numbline].address | kvit);
	UART4->CR1|=(USART_CR1_TCIE);//Transmission Complete Interrupt Enable
	break;
case line3_:
	//while ((USART6->SR&USART_SR_TXE)==0){}//ожидание готовности передатчика
	USART6->DR=(line[numbline].address | kvit);
	USART6->CR1|=(USART_CR1_TCIE);//Transmission Complete Interrupt Enable
	break;
case line4_:
	//while ((USART3->SR&USART_SR_TXE)==0){}//ожидание готовности передатчика
	USART3->DR=(line[numbline].address | kvit);
	USART3->CR1|=(USART_CR1_TCIE);//Transmission Complete Interrupt Enable
	break;
default:
	break;
}


}
void state_comparator (uint8_t numbline,uint8_t direct){
switch (numbline){
case line1_:
		switch (direct){
		case inputLine:
			HAL_GPIO_WritePin (Upr1_1_GPIO_Port,Upr1_1_Pin,1);
			HAL_GPIO_WritePin (Upr1_2_GPIO_Port,Upr1_2_Pin,0);
			line [0].addressStructSensor[line [0].address].checkLineAnswer=0;		//сброс бита принятого ответа
			TIM1->CR1|=(TIM_CR1_CEN);		//TIM ON
			break;

		case outputLine:
			HAL_GPIO_WritePin (Upr1_1_GPIO_Port,Upr1_1_Pin,0);
			HAL_GPIO_WritePin (Upr1_2_GPIO_Port,Upr1_2_Pin,1);
			break;
		}
break;

case line2_:
	switch (direct){
		case inputLine:
			HAL_GPIO_WritePin (Upr2_1_GPIO_Port,Upr2_1_Pin,1);
			HAL_GPIO_WritePin (Upr2_2_GPIO_Port,Upr2_2_Pin,0);
			line [1].addressStructSensor[line [1].address].checkLineAnswer=0;		//сброс бита принятого ответа
			TIM5->CR1|=(TIM_CR1_CEN);		//TIM ON
			break;
		case outputLine:
			HAL_GPIO_WritePin (Upr2_1_GPIO_Port,Upr2_1_Pin,0);
			HAL_GPIO_WritePin (Upr2_2_GPIO_Port,Upr2_2_Pin,1);
			break;
			}
break;

case line3_:
	switch (direct){
		case inputLine:
			HAL_GPIO_WritePin (Upr3_1_GPIO_Port,Upr3_1_Pin,1);
			HAL_GPIO_WritePin (Upr3_2_GPIO_Port,Upr3_2_Pin,0);
			line [2].addressStructSensor[line [2].address].checkLineAnswer=0;		//сброс бита принятого ответа
			TIM8->CR1|=(TIM_CR1_CEN);		//TIM ON
			break;
		case outputLine:
			HAL_GPIO_WritePin (Upr3_1_GPIO_Port,Upr3_1_Pin,0);
			HAL_GPIO_WritePin (Upr3_2_GPIO_Port,Upr3_2_Pin,1);
			break;
			}
break;

case line4_:
	switch (direct){
		case inputLine:
			HAL_GPIO_WritePin (Upr4_1_GPIO_Port,Upr4_1_Pin,1);
			HAL_GPIO_WritePin (Upr4_2_GPIO_Port,Upr4_2_Pin,0);
			line [3].addressStructSensor[line [3].address].checkLineAnswer=0;		//сброс бита принятого ответа
			TIM3->CR1|=(TIM_CR1_CEN);		//TIM ON
			break;
		case outputLine:
			HAL_GPIO_WritePin (Upr4_1_GPIO_Port,Upr4_1_Pin,0);
			HAL_GPIO_WritePin (Upr4_2_GPIO_Port,Upr4_2_Pin,1);
			break;
			}
break;

	}
}



void copyParamAddressUSB (void){

	for (uint8_t thisLine=0;thisLine<4;thisLine++){
		for (uint8_t thisAddress=1;	thisAddress <= 63; thisAddress++){
			line [thisLine].addressStructSensor [thisAddress].fire_cnt=0;
			line [thisLine].addressStructSensor [thisAddress].fireCntTreshold=3;

			line [thisLine].addressStructSensor [thisAddress].fireTreshold=65;
			line [thisLine].addressStructSensor [thisAddress].fire=noMake;

			line [thisLine].addressStructSensor [thisAddress].defect_cnt=0;
			line [thisLine].addressStructSensor [thisAddress].defectCntTreshold=5;

			line [thisLine].addressStructSensor [thisAddress].defect=noMake;

			line [thisLine].addressStructSensor [thisAddress].type=noSet;
			line [thisLine].addressStructSensor [thisAddress].answer_ms=0;
			line [thisLine].addressStructSensor [thisAddress].kvit=0;

		}
	}



	//подмена данных с флеш USB!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	line [line1_].addressStructSensor [1].type=smoke;
	line [line1_].addressStructSensor [2].type=smoke;
	line [line1_].addressStructSensor [3].type=temperature;

	line [line2_].addressStructSensor [1].type=smoke;
	line [line2_].addressStructSensor [2].type=smoke;
	line [line2_].addressStructSensor [3].type=temperature;

	line [line3_].addressStructSensor [1].type=smoke;
	line [line3_].addressStructSensor [2].type=smoke;
	line [line3_].addressStructSensor [3].type=temperature;

	line [line4_].addressStructSensor [1].type=smoke;
	line [line4_].addressStructSensor [2].type=smoke;
	line [line4_].addressStructSensor [3].type=temperature;
		    //sensor [line1_].
		    //конец подмены данных с флеш USB

}




void funcHigh (void){		//выдача пожара
	//поиск необработанного события ПОЖАР
for (uint8_t thisLine=0;thisLine < 4; thisLine++){
	for (uint8_t thisAddress=1;	thisAddress <= stateBlockingAddr.end_address.addr8 [thisLine]; thisAddress++){
		if ((lock != stateBlockingAddr.blockingAddress.Addrbool[thisLine][thisAddress])&&	//если адрес не заблокирован
				(makeWrite == line [thisLine].addressStructSensor[thisAddress].fire)){		//и требуется запись события

					line [thisLine].addressStructSensor [thisAddress].fire=waitingForReset;

					switch (thisLine){

					case line1_:
						runFireAddress (&line[0].addressStructSensor [thisAddress]);
						break;
					case line2_:
						runFireAddress (&line[1].addressStructSensor [thisAddress]);
						break;
					case line3_:
						runFireAddress (&line[2].addressStructSensor [thisAddress]);
						break;
					case line4_:
						runFireAddress (&line[3].addressStructSensor [thisAddress]);
						break;
					}

		}
	}
}

if (enable==buttom_[buttomCR].state){	//если нажата кнопка подтверждения события
	buttom_[buttomCR].state=disable;
	//если нажата кнопка:
	/*сброс высокого приоритета и отключение выдачи сигнализации
	 *новое срабатывание данного адеса может быть только после сброса в меню
	  */
	for (uint8_t thisLine = 0;thisLine < 4; thisLine++){
					for (uint8_t thisAddr = 1;thisAddr<=63; thisAddr++){

						if (waitingForReset == line [thisLine].addressStructSensor[thisAddr].fire){
							line [thisLine].addressStructSensor[thisAddr].fire = addrBlockState;
						}
					}
			}

	//relayOnOff (relayFire,off); 		//туда же вЫкл индикации ПОЖАР и вЫкл звуковой сигн-ии
	ringerSet (ringFire,off);			//вЫключение звуковой сигнализации
	HAL_TIM_Base_Stop_IT(&htim12);		//остановка таймера "ПОЖАР ЗАД"

	freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)firePushReset)&0xFF, 0);

	statePriority.high=0;
	menu_st=exit_start_scr;
}

}
void funcMedium (_Bool archivOnly){		//выдача неисправности
	//если archivOnly == 1 => только запись событий в архив! Без выдачи сигнализации

	//поиск необработанного события НЕИСПРАВНОСТЬ адреса
	for (uint8_t thisLine=0;thisLine<4;thisLine++){
		//////////////////////////////////////////
		/////КОРОТКОЕ ЗАМЫКАНИЕ ЛИНИИ/////////////
		//////////////////////////////////////////
		if (makeWrite == line [thisLine].KZline){//запись в архив и включение звуковой сигнализации, ежели нет пожара
			line [thisLine].KZline = waitingForReset;
			switch (thisLine){
			case 0: freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)KZline1)&0xFF, 0);break;
			case 1: freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)KZline2)&0xFF, 0);break;
			case 2: freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)KZline3)&0xFF, 0);break;
			case 3: freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)KZline4)&0xFF, 0);break;
			}

			if (!archivOnly){
								relayOnOff (relayFault,on); //туда же вкл индикации НЕИСПР и вкл звуковой сигн-ии
								Viewing_Events ();
							}
		}

		//////////////////////////////////////////
		/////НЕИСПРАВНОСТЬ АДРЕСНЫХ УСТРОЙСТВ/////
		//////////////////////////////////////////
		for (uint8_t thisAddress=1;	thisAddress <= stateBlockingAddr.end_address.addr8 [thisLine]; thisAddress++){
			if ((lock != stateBlockingAddr.blockingAddress.Addrbool[thisLine][thisAddress])&&
					(makeWrite==line [thisLine].addressStructSensor [thisAddress].defect)){

						line [thisLine].addressStructSensor [thisAddress].defect=waitingForReset;


						switch (thisLine){
						case line1_:
							runFaultAddress (&line[0].addressStructSensor [thisAddress],archivOnly);
							break;
						case line2_:
							runFaultAddress (&line[1].addressStructSensor [thisAddress],archivOnly);
							break;
						case line3_:
							runFaultAddress (&line[2].addressStructSensor [thisAddress],archivOnly);
							break;
						case line4_:
							runFaultAddress (&line[3].addressStructSensor [thisAddress],archivOnly);
							break;
						}
			}
		}
	}

	if ((enable==buttom_[buttomCR].state)&&(!archivOnly)){
		buttom_[buttomCR].state=disable;

		for (uint8_t thisLine = 0;thisLine < 4; thisLine++){

			if (waitingForReset == line [thisLine].KZline){line [thisLine].KZline = addrBlockState;}//вставка с КЗ линии

							for (uint8_t thisAddr = 1;thisAddr<=63; thisAddr++){
								if (waitingForReset == line [thisLine].addressStructSensor[thisAddr].defect){
									line [thisLine].addressStructSensor[thisAddr].defect = addrBlockState;
								}
							}
		}

		//relayOnOff (relayFault,off); //туда же вЫкл индикации НЕИСПР и вЫкл звуковой сигн-ии
		ringerSet (ringFault,off);			//вЫключение звуковой сигнализации

		freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)faultPushReset)&0xFF, 0);

		statePriority.medium=0;
		menu_st=exit_start_scr;
	}
}
void funcLow (void){		//работа с меню (кнопки)
		 if (enable==buttom_[buttomCR].state){
			 buttom_[buttomCR].state=disable;
			 menu_st=push;
		 }

		 else if ((enable==buttom_[buttomFORWARD].state)&&(start_scr!=menu_view)){
			 buttom_[buttomFORWARD].state=disable;
			 menu_st=scrol_up;
		 		 }

		 else if ((enable==buttom_[buttomBACK].state)&&(start_scr!=menu_view)){
			 buttom_[buttomBACK].state=disable;
			 menu_st=scrol_down;
		 		 }

//		 else {	priority=no_event;
//		 	 for (int i=0;i<3;i++){buttom_[i].count=0;
//		 	 }
//		 }

		 statePriority.low=disable;
		 menu (menu_view);
}
void funcNoEvent (void){
	 switch (menu_view){
		  case start_scr:
			  if ((menu_st!=function)&&(push!=menu_st)){
				  subMenuNumbArray=0;
				  sprintf(message,"СИРЕНА-МС");
				  Rus_Word(message);
				  LCD_SetCursor(&lcd, 3, 0);
				  LCD_SendString(&lcd, message);

				  if (checkRTCevent){
					  checkRTCevent=0;

					  HAL_RTC_GetTime(&hrtc,&sTime,RTC_FORMAT_BIN);
					  HAL_RTC_GetDate(&hrtc,&sDate,RTC_FORMAT_BIN);

				 		  View_Time();
				 		  View_Date();
				  }
			  }
			  else {
				  menu (menu_view);
			  }
			  break;
		  default:
			  menu (menu_view);
			  break;
		  }
}

void relayOnOff (uint8_t relay,_Bool onOff){ //переделать красиво!
	switch (relay){
	case relayFault:
		switch (onOff){
			case off:
				HAL_GPIO_WritePin (Relay_FAULT_GPIO_Port,Relay_FAULT_Pin,0);
				HAL_GPIO_WritePin(KVIT_FAULT_GPIO_Port, KVIT_FAULT_Pin, 0);		//вЫкл индикации НЕИСПР
				ringerSet (ringFault,off);
				break;
			case on:
				Menu [start_scr].checkHandler=0;								//от 22.01.26 - без этого не отображается новое событие пожара!!!
				HAL_GPIO_WritePin (Relay_FAULT_GPIO_Port,Relay_FAULT_Pin,1);
				HAL_GPIO_WritePin(KVIT_FAULT_GPIO_Port, KVIT_FAULT_Pin, 1);		//вкл индикации НЕИСПР
				ringerSet (ringFault,on);
				break;
					}
		break;
	case relayFire:
		switch (onOff){
			case off:
				HAL_GPIO_WritePin (Relay_FIRE_GPIO_Port,Relay_FIRE_Pin,0);
				HAL_GPIO_WritePin(KVIT_FIRE_GPIO_Port, KVIT_FIRE_Pin, 0);		//вЫкл индикации ПОЖАР

				ringerSet (ringFire,off);										//вЫключение звуковой сигнализации
				break;
			case on:
				Menu [start_scr].checkHandler=0;								//от 22.01.26 - без этого не отображается новое событие пожара!!!
				HAL_GPIO_WritePin (Relay_FIRE_GPIO_Port,Relay_FIRE_Pin,1);
				HAL_GPIO_WritePin(KVIT_FIRE_GPIO_Port, KVIT_FIRE_Pin, 1);		//вкл индикации ПОЖАР

				ringerSet (ringFire,on);

				break;
			}
		break;
	case relayAlarm:
			switch (onOff){
				case off:
					HAL_GPIO_WritePin (Relay_ALARM_GPIO_Port,Relay_ALARM_Pin,0);
					break;
				case on:
					HAL_GPIO_WritePin (Relay_ALARM_GPIO_Port,Relay_ALARM_Pin,1);

				//+запись в архив
		    freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)alarm_event)&0xFF, 0);
						break;
				}
		break;
	}
}

void ringerSet (uint8_t typeAlarm,_Bool state){
	switch (typeAlarm){
	case ringFire:
		TIM10->ARR=1500;
		TIM10->CCR1=1000;//в STM32 скважность не в процентах, а в кол-ве тактов!!!
		break;
	case ringFault:
		TIM10->ARR=1500;
		TIM10->CCR1=100;//в STM32 скважность не в процентах, а в кол-ве тактов!!!
			break;
	}

	switch (state){
	case off:
		HAL_TIM_PWM_Stop_IT(&htim10, TIM_CHANNEL_1);					//вЫключение звуковой сигнализации
		break;
	case on:
		HAL_TIM_PWM_Start_IT(&htim10, TIM_CHANNEL_1);					//включение звуковой сигнализации
		break;
	}
}
void resetState (void){
//также, должны быть: отключение реле, звука, таймера пожара задержанного
		for (uint8_t lines = 0;lines<4; lines++){
				for (uint8_t addr = 1;addr<64; addr++){

					line [lines].addressStructSensor[addr].fire=noMake;
					line [lines].addressStructSensor[addr].defect=noMake;
					line [lines].addressStructSensor[addr].kvit=0;
				}
		}
		relayOnOff (relayFault,off);
		relayOnOff (relayFire,off);
		relayOnOff (relayAlarm,off);

		statePriority.high=0;
		statePriority.medium=0;
		statePriority.low=0;
		menu_st=exit_start_scr;

		//запись в архив: произведен сброс событий
freeAddressNextEvent=writeflesh(freeAddressNextEvent,((uint32_t)resetEvent)&0xFF, 0);
}

void setTypeLine (struct Line* thisLine,_Bool type){


	menu_st=out_func;
}

