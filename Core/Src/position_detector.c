/*
 * position_detector.c
 *
 *  Created on: Nov 30, 2026
 *      Author: javier
 *
 *  Descripción:
 *  Implementación de la función encargada de procesar los valores
 *  ADC del joystick y calcular los duty cycles de los cuatro canales PWM.
 */

#include "position_detector.h"
#include <stdlib.h>

/**
 * @brief Calcula los valores PWM en función de la posición del joystick.
 *
 * Compara las lecturas ADC de ambos ejes con sus respectivos umbrales
 * para determinar la dirección del movimiento.
 * La magnitud del desplazamiento determina el duty cycle de cada canal,
 * generando valores entre 0 y 255.
 */

PWMControl CalculatePWM(uint16_t ADCX, uint16_t ADCY){
	PWMControl Valores;
	if (ADCX < 2000){
		Valores.Up = 0;
		Valores.Down = (uint8_t)((abs(ADCX-2000)/2000.0)*255);
	}else if(ADCX > 2100){
		Valores.Down = 0;
		Valores.Up = (uint8_t)((abs(ADCX-2100)/1995.0)*255);
	}else{
		Valores.Up = 0;
		Valores.Down = 0;
	}
	if (ADCY < 2000){
			Valores.Right = 0;
			Valores.Left = (uint8_t)((abs(ADCY-2000)/2000.0)*255);
		}else if(ADCY > 2100){
			Valores.Left = 0;
			Valores.Right = (uint8_t)((abs(ADCY-2100)/1995.0)*255);
		}else{
			Valores.Left = 0;
			Valores.Right = 0;
		}
	return Valores;
}
