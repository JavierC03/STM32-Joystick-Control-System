/*
 * buzzer.h
 *
 *  Created on: Nov 23, 2026
 *      Author: javier
 *
 *  Descripción:
 *  Declaraciones de las funciones encargadas de controlar
 *  el buzzer activo mediante GPIO.
 */

#ifndef INC_BUZZER_H_
#define INC_BUZZER_H_

/**
 * @brief Activa el buzzer estableciendo su salida GPIO a nivel alto.
 */

void Encender_buzzer (void);

/**
 * @brief Desactiva el buzzer estableciendo su salida GPIO a nivel bajo.
 */

void Apagar_buzzer (void);

#endif /* INC_BUZZER_H_ */
