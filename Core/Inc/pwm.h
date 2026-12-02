/*
 * pwm.h
 *
 *  Created on: Nov 23, 2026
 *      Author: javier
 *
 *  Descripción:
 *  Declaración de la función encargada de actualizar los cuatro
 *  canales PWM del temporizador TIM3.
 */

#ifndef INC_PWM_H_
#define INC_PWM_H_

#include <stdint.h>

/**
 * @brief Actualiza independientemente el duty cycle de los cuatro canales PWM.
 */

void Actualizar (uint8_t pwm_ch1, uint8_t pwm_ch2, uint8_t pwm_ch3, uint8_t pwm_ch4);

#endif /* INC_PWM_H_ */
