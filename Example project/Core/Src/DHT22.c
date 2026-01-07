#include "DHT22.h"

void delay_us (TIM_HandleTypeDef tim, uint16_t us)
{
	__HAL_TIM_SET_COUNTER(&tim,0);  // set the counter value a 0
	while (__HAL_TIM_GET_COUNTER(&tim) < us);  // wait for the counter to reach the us input in the parameter
}

uint32_t expect_pulse(GPIO_TypeDef* dht_Pin_Port, uint16_t dht_Pin, uint32_t level) {
	uint32_t ctr = 0;
	while(HAL_GPIO_ReadPin(dht_Pin_Port, dht_Pin) == level) {
		if (ctr++ == MAX_CTR)
			return TIMEOUT;
	}
	return ctr;
}

int read_data(GPIO_TypeDef* dht_Pin_Port, uint16_t dht_Pin, TIM_HandleTypeDef timer, int data[5]) {
	uint32_t cycles[80];
	data[0] = data[1] = data[2] = data[3] = data[4] = 0;

	HAL_GPIO_WritePin(dht_Pin_Port, dht_Pin, GPIO_PIN_RESET);

	delay_us(timer, 1100);

	HAL_GPIO_WritePin(dht_Pin_Port, dht_Pin, GPIO_PIN_SET);

	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = dht_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(dht_Pin_Port, &GPIO_InitStruct);
	delay_us(timer, 40);

	__disable_irq();

	if (expect_pulse(dht_Pin_Port, dht_Pin, 0) == TIMEOUT) return ERR_STEP_1;
	if (expect_pulse(dht_Pin_Port, dht_Pin, 1) == TIMEOUT) return ERR_STEP_2;

	for (int i = 0; i < 80; i += 2) {
		cycles[i] = expect_pulse(dht_Pin_Port, dht_Pin, 0);
		cycles[i + 1] = expect_pulse(dht_Pin_Port, dht_Pin, 1);
	}

	GPIO_InitStruct.Pin = dht_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(dht_Pin_Port, &GPIO_InitStruct);
	HAL_GPIO_WritePin(dht_Pin_Port, dht_Pin, GPIO_PIN_SET);

	__enable_irq();
	for (int i = 0; i < 40; ++i) {
		uint32_t lowCycles = cycles[2 * i];
		uint32_t highCycles = cycles[2 * i + 1];

		if ((lowCycles == TIMEOUT) || (highCycles == TIMEOUT)) return ERR_STEP_3;

		data[i / 8] <<= 1;
		if (highCycles > lowCycles) data[i / 8] |= 1;
	}
	return 0;
}

float GetTemperature(int data[5]) {
	float temperature = ((uint16_t)(data[2] & 0x7F)) << 8 | data[3];
	temperature *= 0.1;
	if (data[2] & 0x80) temperature *= -1;
	return temperature;
}

float GetHumidity(int data[5]) {
	float humidity = ((uint16_t)data[0]) << 8 | data[1];
	humidity *= 0.1;
	return humidity;
}
