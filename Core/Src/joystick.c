/*
 * joystick.c
 *
 *  Created on: Nov 30, 2026
 *      Author: javier
 *
 *  Descripción:
 *  Implementación de las funciones encargadas de adquirir los datos
 *  del joystick mediante GPIO y ADC.
 */

#include "joystick.h"

/**
 * @brief Lee el estado del pulsador del joystick.
 *
 * Lee el estado lógico del pin PA4 mediante GPIO.
 * El pulsador utiliza lógica activa en LOW.
 */

GPIO_PinState GetButtonState (void){
	return(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4));
}

/**
 * @brief Obtiene las lecturas analógicas de los ejes X e Y.
 *
 * Configura el ADC1 para realizar una conversión individual
 * en cada canal y almacena los resultados en una estructura
 * JoystickData.
 */

JoystickData GetJoystickData (void){
	JoystickData datos = {0};

	// Lectura eje X
	ADC_ChannelConfTypeDef sConfig = {0};
	sConfig.Channel = ADC_CHANNEL_0;
	sConfig.Rank = 1;
	sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
	HAL_ADC_ConfigChannel(&hadc1, &sConfig);

	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1, 100);
	datos.X = HAL_ADC_GetValue(&hadc1);
	HAL_ADC_Stop(&hadc1);

	// Lectura eje Y
	sConfig.Channel = ADC_CHANNEL_1;
	HAL_ADC_ConfigChannel(&hadc1, &sConfig);

	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1, 100);
	datos.Y = HAL_ADC_GetValue(&hadc1);
	HAL_ADC_Stop(&hadc1);
	return datos;
}
