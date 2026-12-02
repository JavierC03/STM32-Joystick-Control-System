/*
 * pwm.c
 *
 *  Created on: Nov 23, 2026
 *      Author: javier
 *
 *  Descripción:
 *  Implementación de la función encargada de actualizar los registros
 *  de comparación del temporizador TIM3 para controlar los cuatro LEDs.
 */

#include "pwm.h"
#include "main.h"

/**
 * @brief Actualiza los valores de comparación de los cuatro canales TIM3.
 *
 * Establece el duty cycle de cada canal PWM mediante los registros
 * CCR correspondientes, permitiendo controlar independientemente
 * la intensidad luminosa de cada LED.
 */

void Actualizar (uint8_t pwm_ch1, uint8_t pwm_ch2, uint8_t pwm_ch3, uint8_t pwm_ch4){
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,pwm_ch1);
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,pwm_ch2);
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,pwm_ch3);
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,pwm_ch4);
}
