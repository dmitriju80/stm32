	#ifndef pushButtom_H
	#define pushButtom_H
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

struct Buttom{
	_Bool state;
	unsigned char count;
	unsigned char setCount;
	unsigned char countClamped;
	unsigned char setCountClamped;
	_Bool stateClamped;
};

typedef enum
	 {
	disable,
	enable
	 }StateButtom;

typedef enum
	 {
	buttomFORWARD,
	buttomBACK,
	buttomCR
	 }NameButtom;


#endif
