# DHT22 library for STM32

# Usage

## 1. STM32 setup

> Note: The example project was build with *STM32F303VCT6 Discovery edition* but the setup is pretty the same for other *STM32*

- Setup pin thatyou will use as a bus for the DHT22 as PGIO_Output
![GPIO setup](Images/gpio.png)

- Setup internal timer
    - HSE
    ![hse](Images/HSE.png)
    - timer settings
    ![tim1](Images/timer.png)
- Setup Clock config
![clock](Images/scheme.png)

## 2. Code

- Copy `DHT22.h` to the `Core/Inc` and `DHT22.c` to the `Core/Src`
- Change main file:

    >    **main.c**
    ```C
    ...

    /* USER CODE BEGIN Includes */
    #include "DHT22.h"
    /* USER CODE END Includes */

    ...

    int main(void)
    {
        ...

        /* USER CODE BEGIN 2 */
        HAL_TIM_Base_Start_IT(&htim1);
        /* USER CODE END 2 */

        ...
    }
    ...
    ```

## 3. Reading data

- `int read_data(GPIO_TypeDef* dht_pin_Port, uint16_t dht_Pin, TIM_HandleTypeDef timer, int data[5])` \
returns status \
Arguments:
    - __GPIO_TypeDef* dht_pin_Port__ - GPIO pin port of DHT22 pin
    - __uint16_t dht_Pin__ - GPIO pin number of DHT22 pin
    - __TIM_HandleTypeDef timer__ - Internal timer
    - __int data[5]__ - array for the read data

- `float GetTemperature(int data[5])` \
returns float value of measured temperature in °C \
Argument: __int data[5]__ - array for the read data

- `float GetHumidity(int data[5])` \
returns float value of measured humidity in % \
Argument: __int data[5]__ - array for the read data

# Example Usage

```C
    #include "DHT22.h"
    ...

    TIM_HandleTypeDef htim1;
    ...

    int main(void)
    {
        ...

        /* USER CODE BEGIN 2 */
        HAL_TIM_Base_Start_IT(&htim1);
        /* USER CODE END 2 */
        ...
        while (1) {
            int status = read_data(GPIOC, GPIO_PIN_1, htim1, data);
            float t = GetTemperature(data);
            float h = GetHumidity(data);

            if (t < 17.f) // blick led idk
        }
        ...
    }
    ...

```