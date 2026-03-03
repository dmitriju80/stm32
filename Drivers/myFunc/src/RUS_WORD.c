


#include "RUS_WORD.h"
#include "stm32f4xx_hal.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include "math.h"

char message_rus_pro[40]="";

		char x=0;
		int mm=0;
		int removed=0;
		int t=0;
		char z1=0xD0;
		char z2=0xD1;
		int v=32;



	

void Rus_Word(char *message_rus )
	{
		

				

	
		
		for( int i=0; i<v;i++)
	
	{ 
		x=message_rus[i];
		
		if (x!=z1 && x!=z2)
			message_rus_pro[i]=x;
	
	}

	
for (int i=0;i<v;i++)
	{	
		if (message_rus_pro[i]!=0)
	
		{	
		t++;
		
		}		
		
	}
	
	
	
	

for (int i=0;i<v;i++)
{
   if (message_rus_pro[i]==0)
      removed++;
   else
      message_rus_pro[i-removed] = message_rus_pro[i]; 
}







//for (int i=0;i<20;i++)
//	{	
//		if (message_rus_pro[i]==0)
//	
//			t++;
//		
//	}

	for (int i=0;i<v;i++)
	{	
		if (i>t-1)
	
			message_rus_pro[i]=0;
		
	}
	
	
	
	
	
for( int i=0; i<strlen(message_rus_pro);i++)
	
	{ 
		mm=message_rus_pro[i];
		
		switch (mm)
		{
			case bukva_A:
				message_rus_pro[i]=0x41;
		break;
			case bukva_B:
				message_rus_pro[i]=0xA0;
		break;
				case bukva_V:
				message_rus_pro[i]=0x42;
		break;
			case bukva_G:
				message_rus_pro[i]=0xA1;
		break;
				case bukva_D:
				message_rus_pro[i]=0xE0;
		break;
			case bukva_E:
				message_rus_pro[i]=0x45;
		break;
//			case bukva_EJ:
//				message_rus_pro[i]=0xA2;
		break;
			case bukva_ZH:
				message_rus_pro[i]=0xA3;
		break;
			case bukva_Z:
				message_rus_pro[i]=0xA4;
		break;
			case bukva_I:
				message_rus_pro[i]=0xA5;
		break;
				case bukva_IJ:
				message_rus_pro[i]=0xA6;
		break;
			case bukva_K:
				message_rus_pro[i]=0x4B;
		break;
			case bukva_L:
				message_rus_pro[i]=0xA7;
		break;
			case bukva_M:
				message_rus_pro[i]=0x4D;
		break;
				case bukva_H:
				message_rus_pro[i]=0x48;
		break;
			case bukva_O:
				message_rus_pro[i]=0x4F;
		break;
				case bukva_P:
				message_rus_pro[i]=0xA8;
		break;
			case bukva_R:
				message_rus_pro[i]=0x50;
		break;
				case bukva_C:
				message_rus_pro[i]=0x43;
		break;
			case bukva_T:
				message_rus_pro[i]=0x54;
		break;
			case bukva_Y:
				message_rus_pro[i]=0xA9;
		break;
			case bukva_F:
				message_rus_pro[i]=0xAA;
		break;
				case bukva_X:
				message_rus_pro[i]=0x58;
		break;
			case bukva_4e:
				message_rus_pro[i]=0xAB;
		break;
			case bukva_CE:
				message_rus_pro[i]=0xE1;
		break;
			case bukva_III:
				message_rus_pro[i]=0xAC;
		break;
			case bukva_IIIa:
				message_rus_pro[i]=0xE2;
		break;
				case bukva_Io:
				message_rus_pro[i]=0xAD;
		break;
			case bukva_IoI:
				message_rus_pro[i]=0xAE;
		break;
//				case bukva_lo:
//				message_rus_pro[i]=0x41;
//		break;
			case bukva_EE:
				message_rus_pro[i]=0xAF;
		break;
				case bukva_IO:
				message_rus_pro[i]=0xB0;
		break;
			case bukva_JA:
				message_rus_pro[i]=0xB1;
		break;
			
			
			case bukvam_A:
				message_rus_pro[i]=0x61;
		break;
			case bukvam_B:
				message_rus_pro[i]=0xB2;
		break;
				case bukvam_V:
				message_rus_pro[i]=0xB3;
		break;
			case bukvam_G:
				message_rus_pro[i]=0xB4;
		break;
				case bukvam_D:
				message_rus_pro[i]=0xE3;
		break;
			case bukvam_E:
				message_rus_pro[i]=0x65;
		break;
//			case bukvam_EJ:
//				message_rus_pro[i]=0xA2;
		break;
			case bukvam_ZH:
				message_rus_pro[i]=0xB6;
		break;
			case bukvam_Z:
				message_rus_pro[i]=0xB7;
		break;
			case bukvam_I:
				message_rus_pro[i]=0xB8;
		break;
				case bukvam_IJ:
			message_rus_pro[i]=0xB9;
		break;
			case bukvam_K:
				message_rus_pro[i]=0xBA;
		break;
			case bukvam_L:
				message_rus_pro[i]=0xBB;
		break;
			case bukvam_M:
				message_rus_pro[i]=0xBC;
		break;
				case bukvam_H:
				message_rus_pro[i]=0xBD;
		break;
			case bukvam_O:
				message_rus_pro[i]=0x6F;
		break;
				case bukvam_P:
				message_rus_pro[i]=0xBE;
		break;
			case bukvam_R:
				message_rus_pro[i]=0x70;
		break;
				case bukvam_C:
				message_rus_pro[i]=0x63;
		break;
			case bukvam_T:
				message_rus_pro[i]=0xBF;
		break;
			case bukvam_Y:
				message_rus_pro[i]=0x79;
		break;
			case bukvam_F:
				message_rus_pro[i]=0xE4;
		break;
			case bukvam_X:
				message_rus_pro[i]=0x78;
		break;
			case bukvam_CE:
				message_rus_pro[i]=0xE5;
		break;
			case bukvam_4e:
				message_rus_pro[i]=0xC0;
		break;
			case bukvam_III:
				message_rus_pro[i]=0xC1;
		break;
			case bukvam_IIIa:
				message_rus_pro[i]=0xE6;
		break;
				case bukvam_Io:
				message_rus_pro[i]=0xC2;
		break;
			case bukvam_IoI:
				message_rus_pro[i]=0xC3;
		break;
				case bukvam_lo:
				message_rus_pro[i]=0xC4;
		break;
			case bukvam_EE:
				message_rus_pro[i]=0xC5;
		break;
				case bukvam_IO:
				message_rus_pro[i]=0xC6;
		break;
			case bukvam_JA:
				message_rus_pro[i]=0xC7;
		break;
			
			
			
			 default:
				message_rus_pro[i]=mm;
    break;

		
		}			
		
	
	}
	
	
	for (int i=0; i <v; i++)
	{
	
		message_rus[i]=0;
		message_rus[i]=message_rus_pro[i];
		message_rus_pro[i]=0;
		t=0;
		removed=0;
		mm=0;
	
	}
	
}
