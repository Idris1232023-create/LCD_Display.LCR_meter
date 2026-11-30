#include "main.h"
#include <stdio.h>
#include <stdint.h>

/* Function declarations */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

static void LCD_Init(void);
static void LCD_Enable(void);
static void LCD_SendNibble(uint8_t data);
static void LCD_SendCommand(uint8_t command);
static void LCD_SendData(uint8_t data);
static void LCD_Print(const char *text);
static void LCD_DisplayMeasurement(uint8_t mode, uint32_t reading);
static uint32_t Random_Next(void);


/*  LCD FUNCTIONS  */

/* Send a signal to the LCD to accept data */
static void LCD_Enable(void)
{
    HAL_GPIO_WritePin(LCD_EN_GPIO_Port, LCD_EN_Pin, GPIO_PIN_SET);
    HAL_Delay(1);

    HAL_GPIO_WritePin(LCD_EN_GPIO_Port, LCD_EN_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);
}


/* Send 4 bits to the LCD */
static void LCD_SendNibble(uint8_t data)
{
    HAL_GPIO_WritePin(LCD_D4_GPIO_Port, LCD_D4_Pin,
        (data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    HAL_GPIO_WritePin(LCD_D5_GPIO_Port, LCD_D5_Pin,
        (data & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    HAL_GPIO_WritePin(LCD_D6_GPIO_Port, LCD_D6_Pin,
        (data & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    HAL_GPIO_WritePin(LCD_D7_GPIO_Port, LCD_D7_Pin,
        (data & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    LCD_Enable();
}


/* Send a command to the LCD */
static void LCD_SendCommand(uint8_t command)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);

    LCD_SendNibble(command >> 4);
    LCD_SendNibble(command & 0x0F);

    HAL_Delay(2);
}


/* Send one character to the LCD */
static void LCD_SendData(uint8_t data)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);

    LCD_SendNibble(data >> 4);
    LCD_SendNibble(data & 0x0F);
}


/* Start the LCD */
static void LCD_Init(void)
{
    HAL_Delay(50);

    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_EN_GPIO_Port, LCD_EN_Pin, GPIO_PIN_RESET);

    LCD_SendNibble(0x03);
    HAL_Delay(5);

    LCD_SendNibble(0x03);
    HAL_Delay(5);

    LCD_SendNibble(0x03);
    HAL_Delay(1);

    LCD_SendNibble(0x02);
    HAL_Delay(1);

    LCD_SendCommand(0x28);  // 4-bit mode, 2 rows
    LCD_SendCommand(0x0C);  // Display ON
    LCD_SendCommand(0x06);  // Move cursor right
    LCD_SendCommand(0x01);  // Clear display

    HAL_Delay(5);
}


/* Display text on the LCD */
static void LCD_Print(const char *text)
{
    while (*text != '\0')
    {
        LCD_SendData((uint8_t)*text);
        text++;
    }
}


/*  DISPLAY MEASUREMENTS  */

/*
 * mode 0 = Resistance
 * mode 1 = Capacitance
 *
 * We use only 8 characters on each LCD row.
 */
static void LCD_DisplayMeasurement(uint8_t mode, uint32_t reading)
{
    char line[9] = "        ";

    /* First row */
    LCD_SendCommand(0x80);

    if (mode == 0)
    {
        LCD_Print("RESIST  ");

        /* Example: R: 1500R */
        snprintf(line, sizeof(line), "R:%5luR",
                 (unsigned long)reading);
    }
    else
    {
        LCD_Print("CAPACIT ");

        /* Example: C: 220nF */
        snprintf(line, sizeof(line), "C:%4lunF",
                 (unsigned long)reading);
    }

    /* Second row */
    LCD_SendCommand(0xC0);
    LCD_Print(line);
}


/* Generate simulated readings for testing */
static uint32_t Random_Next(void)
{
    static uint32_t state = 0xA341316C;

    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;

    return state;
}


/*  MAIN PROGRAM */

int main(void)
{
    HAL_Init();

    SystemClock_Config();
    MX_GPIO_Init();

    LCD_Init();

    /* 0 = Resistance, 1 = Capacitance */
    uint8_t currentMode = 0;

    /* Starting simulated readings */
    uint32_t resistanceOhms = 100;
    uint32_t capacitanceNF = 10;

    /* Read the push button */
    GPIO_PinState lastButtonReading =
        HAL_GPIO_ReadPin(BUTTON_GPIO_Port, BUTTON_Pin);

    GPIO_PinState stableButtonState = lastButtonReading;

    uint32_t lastDebounceTime = HAL_GetTick();
    uint32_t lastUpdateTime = HAL_GetTick();

    /* Show resistance when the program starts */
    LCD_DisplayMeasurement(currentMode, resistanceOhms);


    while (1)
    {
        uint32_t currentTime = HAL_GetTick();

        /* Read button state */
        GPIO_PinState buttonReading =
            HAL_GPIO_ReadPin(BUTTON_GPIO_Port, BUTTON_Pin);


        /* Check if the button state has changed */
        if (buttonReading != lastButtonReading)
        {
            lastDebounceTime = currentTime;
            lastButtonReading = buttonReading;
        }


        /* Wait 30 ms to avoid unwanted button presses */
        if ((currentTime - lastDebounceTime) >= 30)
        {
            if (buttonReading != stableButtonState)
            {
                stableButtonState = buttonReading;

                /* Button pressed */
                if (stableButtonState == GPIO_PIN_RESET)
                {
                    currentMode = currentMode ^ 1;

                    if (currentMode == 0)
                    {
                        LCD_DisplayMeasurement(
                            currentMode, resistanceOhms);
                    }
                    else
                    {
                        LCD_DisplayMeasurement(
                            currentMode, capacitanceNF);
                    }
                }
            }
        }


        /* Update readings every second */
        if ((currentTime - lastUpdateTime) >= 1000)
        {
            lastUpdateTime = currentTime;

            resistanceOhms = 100 + (Random_Next() % 9900);
            capacitanceNF = 10 + (Random_Next() % 990);

            /* Update the selected screen */
            if (currentMode == 0)
            {
                LCD_DisplayMeasurement(
                    currentMode, resistanceOhms);
            }
            else
            {
                LCD_DisplayMeasurement(
                    currentMode, capacitanceNF);
            }
        }
    }
}


/*  CLOCK CONFIGURATION */

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    HAL_PWREx_ControlVoltageScaling(
        PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType =
        RCC_OSCILLATORTYPE_HSI;

    RCC_OscInitStruct.HSIState = RCC_HSI_ON;

    RCC_OscInitStruct.HSICalibrationValue =
        RCC_HSICALIBRATION_DEFAULT;

    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK |
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_PCLK1 |
        RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource =
        RCC_SYSCLKSOURCE_HSI;

    RCC_ClkInitStruct.AHBCLKDivider =
        RCC_SYSCLK_DIV1;

    RCC_ClkInitStruct.APB1CLKDivider =
        RCC_HCLK_DIV1;

    RCC_ClkInitStruct.APB2CLKDivider =
        RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(
        &RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}


/*  GPIO CONFIGURATION */

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIOA and GPIOB */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();


    /* Set LCD pins LOW */
    HAL_GPIO_WritePin(GPIOA,
        LCD_RS_Pin | LCD_D4_Pin | LCD_D7_Pin,
        GPIO_PIN_RESET);

    HAL_GPIO_WritePin(GPIOB,
        LCD_D5_Pin | LCD_EN_Pin | LCD_D6_Pin,
        GPIO_PIN_RESET);


    /* Configure LCD pins on GPIOA */
    GPIO_InitStruct.Pin =
        LCD_RS_Pin | LCD_D4_Pin | LCD_D7_Pin;

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);


    /* Configure LCD pins on GPIOB */
    GPIO_InitStruct.Pin =
        LCD_D5_Pin | LCD_EN_Pin | LCD_D6_Pin;

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);


    /* Configure external push button on PB5 */
    GPIO_InitStruct.Pin = BUTTON_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;

    HAL_GPIO_Init(BUTTON_GPIO_Port, &GPIO_InitStruct);
}


/*  ERROR HANDLER  */

void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {
    }
}


#ifdef USE_FULL_ASSERT

void assert_failed(uint8_t *file, uint32_t line)
{
    (void)file;
    (void)line;
}

#endif
