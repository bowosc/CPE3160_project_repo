#include "main.h"
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>


//uint16_t default_lowest = 9999999;// i hope we never see 9999.999 volts
//uint16_t default_highest = 0;
//
//
//volatile uint8_t flag = 0;
//volatile uint16_t curr = 0;
//
//
//volatile int inflected = 0;
//volatile uint16_t prev = 0;


#define ENTRIES_IN_AVG_TABLE 10 //10
#define SAMPLE_RATE_HZ 20000
#define MIN_DIFFERENCE 32 //8 // raw ADC counts. minimum difference in reading (in mV) to confirm a crest/dip

static volatile uint32_t sample_index;
static volatile uint32_t period_samples;

//volatile uint32_t time_of_highest = 0;
//volatile uint32_t time_of_lowest = 0;
volatile int prev_period_vals_counter = 0;



volatile uint16_t prev_period_vals[ENTRIES_IN_AVG_TABLE];


volatile int counter = 0;



void SystemClock_Config(void);

void UART_init(void)
{
    // set up GPIOA and USART2 clocks
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;
    RCC->CCIPR &= ~RCC_CCIPR_USART2SEL; // USART2 clock == PCLK1 == 4 MHz

    // set tx and rx pins to alt function mode 10 to connect them
    GPIOA->MODER &= ~((3 << 4) | (3 << 6)); // PA2 == TX, PA3 == RX
    GPIOA->MODER |= ((2 << 4) | (2 << 6));

    // set to alt function mode 7
    GPIOA->AFR[0] &= ~((15 << 8) | (15 << 12)); // clear
    GPIOA->AFR[0] |= ((7 << 8) | (7 << 12));
    GPIOA->OTYPER &= ~((1 << 2) | (1 << 3)); // set push/pull
    GPIOA->PUPDR &= ~((3 << 4) | (3 << 6)); // no pull resistors

    // set up USART2 while disabled
    USART2->CR1 = 0; // default is 8 data bits, no parity bits, 16x oversampling
    USART2->CR2 = 0; // default is 1 stop bit
    USART2->CR3 = 0; // default is no flow control
    USART2->BRR = 694; // 80,000,000 / 115200 is about 694


    // set up transmitter, receiver, USART
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE;
    USART2->CR1 |= USART_CR1_UE;
    while (!(USART2->ISR & USART_ISR_TEACK)) {} // wait until ISR_TEACK is ready
}

void UART_print(const char *text)
{
    while (*text != '\0') // stop at the terminating character
    {
        while (!(USART2->ISR & USART_ISR_TXE)) {} // wait for space in the signal
        USART2->TDR = (unsigned char)(*text); // format char nicely, send char
        text++; // tick up
    }
}

void UART_print_mV(uint16_t mv)
{
  char output[] = "0.00";
  uint16_t value = (mv + 5) / 10; // push

  output[0] = '0' + value / 100;
  output[2] = '0' + (value / 10) % 10;
  output[3] = '0' + value % 10;

  UART_print(output);
}

void USART_ESC_Code(const char *code)
{
    while (!(USART2->ISR & USART_ISR_TXE)) {} // wait for space in the signal
    USART2->TDR = 0x1B; // send ESC char
    UART_print(code);  // send the rest of the ESC code
}


// straight from the slides
void ADC_init(void)
{
    HAL_Init();

    // Turn on clock for ADC
    RCC->AHB2ENR |= RCC_AHB2ENR_ADCEN;

    // ADC clock = HCLK / 1
    ADC123_COMMON->CCR = (ADC123_COMMON->CCR & ~ADC_CCR_CKMODE) | ADC_CCR_CKMODE_0;

    // Power up ADC and voltage regulator
    ADC1->CR &= ~ADC_CR_DEEPPWD;
    ADC1->CR |= ADC_CR_ADVREGEN;

    // Wait for ADC voltage regulator to power up
    for (volatile uint16_t i = 0; i < 1000; i++)
        for (volatile uint16_t j = 0; j < 100; j++);

    // Calibrate ADC in single-ended mode
    ADC1->CR &= ~(ADC_CR_ADEN | ADC_CR_ADCALDIF);
    ADC1->CR |= ADC_CR_ADCAL;          // start calibration
    while (ADC1->CR & ADC_CR_ADCAL);   // wait for calibration

    // PA0 is ADC1_IN5, single-ended mode
    ADC1->DIFSEL &= ~ADC_DIFSEL_DIFSEL_5;

    // Enable ADC
    ADC1->ISR = ADC_ISR_ADRDY;         // clear ADC Ready flag
    ADC1->CR |= ADC_CR_ADEN;
    while (!(ADC1->ISR & ADC_ISR_ADRDY));
    ADC1->ISR = ADC_ISR_ADRDY;         // clear ADC Ready flag

    // not from slides
  // ADC1->SMPR1 = (ADC1->SMPR1 & ~(7 << 15)) | (0 << 15); // 2.5 clock cycles
  // ADC1->SMPR1 = (ADC1->SMPR1 & ~(7 << 15)) | (4 << 15); // 47.5 clock cyles
     ADC1->SMPR1 = (ADC1->SMPR1 & ~(7 << 15)) | (7 << 15); // 640.5 clock cycles

    // One conversion on channel 5
    ADC1->SQR1 = ADC_SQR1_SQ1_2 | ADC_SQR1_SQ1_0;


    // Enable ADC end-of-conversion interrupt
    ADC1->IER |= ADC_IER_EOCIE;
    ADC1->ISR = ADC_ISR_EOC;           // clear EOC by writing 1

    NVIC->ISER[0] = (1 << (ADC1_2_IRQn & 0x1F));
    __enable_irq();

    // Configure PA0 as analog input
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    GPIOA->AFR[0] = GPIOA->AFR[0] & ~0xF;
    GPIOA->MODER |= (0x3 << 0);
    GPIOA->ASCR |= GPIO_ASCR_ASC0;

}


// not from slides
uint16_t ADC_to_mV(uint16_t value)

{
  int32_t mv = (int32_t)value * 3300; // 3300 is max v (in mv)

  mv = mv / 4095; //(4095 is high adc)
  //  mv = mv - 3; // manual calibration

  if (mv < 0)
    mv = 0;

  return (uint16_t)mv;
}


void TIM2_IRQHandler(void)
{
    if (TIM2->SR & TIM_SR_UIF) {

        TIM2->SR = ~TIM_SR_UIF; // clear flag

        ++sample_index; // tick up timer counter

        ADC1->CR |= ADC_CR_ADSTART; // value
    }
}

void ADC1_2_IRQHandler(void)
{
    static int rising;
    static int have_crest; // do we have crest
    static int dip = 4095; // dip = opposite of crest // maximum possible (information-wise) 12-bit ADC reading
    static int peak;
    static uint32_t peak_sample;
    static uint32_t last_crest;

    if (!(ADC1->ISR & ADC_ISR_EOC)) {
        return;
    }

    int value = (int)ADC1->DR;
    uint32_t now = sample_index;

    // going up?
    if (rising) {

        if (value >= peak) {

        	// still going up
            peak = value;
            peak_sample = now;

        // not early in the cycle AND we're def going down now. therefore we must have just gone over a crest
        } else if (peak - value >= MIN_DIFFERENCE) {

            // The drop confirms the crest. Use the timestamp of the peak.
            if (have_crest) {

            	// period_samples is zero until we see two crests
                period_samples = peak_sample - last_crest;


                if (prev_period_vals_counter >= ENTRIES_IN_AVG_TABLE) prev_period_vals_counter = 0; // reset if needed
                prev_period_vals[prev_period_vals_counter] = period_samples; // add to list
                prev_period_vals_counter++; // tick up
            }

            last_crest = peak_sample;
            have_crest = 1;
            rising = 0;
            dip = value;

        }

    // going down
    } else {

        if (value < dip) {

        	// keep going down
            dip = value;

        // not early in the cycle AND we're def going up now. therefore we prob just went through a dip
        } else if (value - dip >= MIN_DIFFERENCE) {

            rising = 1;
            peak = value;
            peak_sample = now;

        }
    }
}



int main(void)
{

	// we find the lowest point on the wave and the highest point on the wave
	// then find the difference in time between them (period)
	// then 1 / period should be our frequency?
	// prob avg a lot of those


	// Input signal frequency will vary from 1 Hz to 1 kHz


	//  uint16_t inputs[20];
	//  uint32_t min, max, sum, avg;


	HAL_Init();
	SystemClock_Config();


	__HAL_RCC_GPIOA_CLK_ENABLE();
	UART_init();

	ADC_init();
	__enable_irq();


	// set up timer
	RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN;
	TIM2->PSC = 0; // no prescaler
	TIM2->ARR = 3999; // no longer 4079 lol
	TIM2->CNT = 0;

	TIM2->EGR = TIM_EGR_UG;  // load timer settings
	TIM2->SR = 0; // clear pending flags
	TIM2->DIER = TIM_DIER_UIE;

	NVIC_EnableIRQ(TIM2_IRQn);
	TIM2->CR1 |= TIM_CR1_CEN;


	while(1) {

		// every little bit, sum up the values in past_values and print the average.
		// so it looks smooth


		uint32_t total_samples = 0;
		uint32_t periods = 0;

		for (uint32_t i = 0; i < ENTRIES_IN_AVG_TABLE; ++i) {

		    uint32_t sample = prev_period_vals[i];

		    total_samples += sample;
		    ++periods;
		}

		if (periods != 0) {


//			uint32_t denom = total_samples / periods;
//			uint32_t frequency_hz = 1/denom * ((SAMPLE_RATE_HZ * periods) + (total_samples / 2));


		    uint32_t frequency_hz = (SAMPLE_RATE_HZ * periods) / total_samples; // kinda gross but just f = 1/T
		    //  + total_samples / 2

		    char line[32];


		    // always 1Hz above for some reason
		    // frequency_hz--;

//		    if (frequency_hz == 2) frequency_hz = 1;

		    snprintf(line, sizeof(line), "Frequency: %" PRIu32 " Hz\r\n", frequency_hz);
		    UART_print(line);

		} else {
		    UART_print("Measuring...\r\n");
		}

		HAL_Delay(500);

	}
}







































/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}




/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

