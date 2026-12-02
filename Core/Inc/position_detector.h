/*
 * position_detector.h
 *
 *  Created on: Nov 30, 2026
 *      Author: javier
 *
 *  Descripción:
 *  Declaraciones de las estructuras y funciones encargadas de
 *  procesar las lecturas del joystick y calcular los valores PWM.
 */

#ifndef INC_POSITION_DETECTOR_H_
#define INC_POSITION_DETECTOR_H_

#include "main.h"

// Estructura que almacena los valores PWM de los cuatro canales.
typedef struct PWMValues{
	uint8_t Up;
	uint8_t Down;
	uint8_t Left;
	uint8_t Right;
}PWMControl;

/**
 * @brief Calcula los valores PWM correspondientes al movimiento del joystick.
 */

PWMControl CalculatePWM(uint16_t ADCX, uint16_t ADCY);

#endif /* INC_POSITION_DETECTOR_H_ */
