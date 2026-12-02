/*
 * joystick.h
 *
 *  Created on: Nov 30, 2026
 *      Author: javier
 *
 *  Descripción:
 *  Declaraciones de las estructuras y funciones encargadas de
 *  gestionar la adquisición de datos del joystick.
 */

#ifndef INC_JOYSTICK_H_
#define INC_JOYSTICK_H_

#include "main.h"

// Estructura que almacena las lecturas ADC de los ejes X e Y.
typedef struct Axis{
	uint16_t X;
	uint16_t Y;
}JoystickData;

/**
 * @brief Lee el estado del pulsador integrado en el joystick.
 */

GPIO_PinState GetButtonState (void);

/**
 * @brief Obtiene los valores analógicos de los ejes X e Y mediante el ADC.
 */


JoystickData GetJoystickData (void);

#endif /* INC_JOYSTICK_H_ */
