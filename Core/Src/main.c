// Includes //
#include "main.h"
#include "LiquidCrystal.h"

// Private includes //
// USER CODE BEGIN Includes //
// USER CODE END Includes //

// Private typedef //
// USER CODE BEGIN PTD //
// USER CODE END PTD //

// Private define -/
// USER CODE BEGIN PD */

#define BTN_OK_PORT   GPIOB
#define BTN_OK_PIN    GPIO_PIN_0

// USER CODE END PD //

// Private macro //
// USER CODE BEGIN PM //
// USER CODE END PM //

// Private variables //
// USER CODE BEGIN PV //
// USER CODE END PV //

// Private function prototypes //
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

// USER CODE BEGIN PFP //

uint8_t ButtonPressed(void)
{
    // Active LOW button (pressed = 0)
    if (HAL_GPIO_ReadPin(BTN_OK_PORT, BTN_OK_PIN) == GPIO_PIN_RESET)
    {
        HAL_Delay(20);   // debounce
        if (HAL_GPIO_ReadPin(BTN_OK_PORT, BTN_OK_PIN) == GPIO_PIN_RESET)
            return 1;
    }
    return 0;
}

// USER CODE END PFP //

// Private user code //
// USER CODE BEGIN 0 //
// USER CODE END 0 //


// MAIN //

int main(void)
{
  // Reset, init HAL, SysTick //
  HAL_Init();

  // Configure system clock //
  SystemClock_Config();

  // Init all GPIO //
  MX_GPIO_Init();

  //LCD INITIALISATION //
  LiquidCrystal(GPIOA,
                RS_Pin,     // PA0
                255,        // RW not used
                EN_Pin,     // PA1
                D4_Pin,     // PA4
                D5_Pin,     // PA5
                D6_Pin,     // PA6
                D7_Pin);    // PA7

  begin(16, 2);

  // BOOT UP SCREEN //
  clear();
  setCursor(0,0);
  print(" Component");
  setCursor(0,1);
  print("   Tester");

  HAL_Delay(2000); // show boot screen for 2 seconds

  // READY SCREEN //
  clear();
  setCursor(0,0);
  print("Ready to Test");
  setCursor(0,1);
  print("Press OK...");

  // MAIN LOOP //
  while (1)
  {
      if (ButtonPressed())
      {
          clear();
          setCursor(0,0);
          print("Starting Test...");
          HAL_Delay(500);



          clear();
          setCursor(0,0);
          print("Test Complete");
          HAL_Delay(1500);

          // Return to Ready screen:
          clear();
          setCursor(0,0);
          print("Ready to Test");
          setCursor(0,1);
          print("Press OK...");
      }

      HAL_Delay(10); // tiny idle delay
  }
}

//Clock config

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  HAL_RCC_OscConfig(&RCC_OscInitStruct);

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}


static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  // GPIO Ports Clock Enable //
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();   // <-- needed for OK button

  // LCD PINS //
  HAL_GPIO_WritePin(GPIOA, RS_Pin|EN_Pin|D4_Pin|D5_Pin
                          |D6_Pin|D7_Pin, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = RS_Pin|EN_Pin|D4_Pin|D5_Pin
                       |D6_Pin|D7_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  // OK BUTTON //
  GPIO_InitStruct.Pin = BTN_OK_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;      // button pulls to GND when pressed
  HAL_GPIO_Init(BTN_OK_PORT, &GPIO_InitStruct);
}

void Error_Handler(void)
{
  __disable_irq();
  while (1) {}
}

