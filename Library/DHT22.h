/*
 * DHT22.h
 *
 *  Created on: Jan 8, 2026
 *      Author: marker_
 */

#ifndef INC_DHT22_H_
#define INC_DHT22_H_

#include "main.h"

#define MAX_CTR 1100
#define TIMEOUT UINT32_MAX

#define ERR_STEP_1 1
#define ERR_STEP_2 2
#define ERR_STEP_3 3

int read_data(GPIO_TypeDef* dht_pin_Port, uint16_t dht_Pin, TIM_HandleTypeDef timer, int data[5]);
float GetTemperature(int data[5]);
float GetHumidity(int data[5]);

#endif /* INC_DHT22_H_ */
