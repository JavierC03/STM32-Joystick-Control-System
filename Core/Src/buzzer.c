/*
 * buzzer.c
 *
 *  Created on: Nov 23, 2026
 *      Author: javier
 *
 *  Descripción:
 *  Implementación de las funciones de control del buzzer activo.
 *  El buzzer está conectado al pin PC1 de la placa STM32.
 */

#include "buzzer.h"
#include "main.h"

/**
 * @brief Activa el buzzer.
 *
 * Establece el pin PC1 a nivel lógico alto (GPIO_PIN_SET),
 * activando el buzzer.
 */

void Encender_buzzer (void){
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET);
}

/**
 * @brief Desactiva el buzzer.
 *
 * Establece el pin PC1 a nivel lógico bajo (GPIO_PIN_RESET),
 * desactivando el buzzer.
 */

void Apagar_buzzer (void){
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET);
}
