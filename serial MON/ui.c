/*
 * ui.c
 *
 *  Created on: Jul 15, 2026
 *      Author: PCB 18
 */
#include<ui.h>
void UI_INIT(){


}
void UI_UPDATE(){


}
void UI_DRAW(){

	OLED_Bufferclear();
	OLED_DrawString(0,0, "SERIAL MONITOR");
	OLED_DrawHLine(0,127,9,1);
	OLED_DrawString(0,56, "V");



}
