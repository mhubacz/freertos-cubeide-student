/* Funkcja MCU_Temp – temperatura mikrokontrolera (instrukcja 1/3, zadanie 8).
 * Wykorzystywana w instrukcji 3/3 (zadanie 5). Fragmenty wpisz w podane sekcje USER CODE.
 *
 * Konfiguracja STM32CubeMX: ADC1 – Temperature Sensor Channel,
 * Parameter Settings → Rank 1 → Sampling Time: 640.5 Cycles (czujnik wymaga co najmniej 5 µs),
 * rozdzielczość 12 bitów (domyślna).
 */

/* ---- main.c, sekcja USER CODE BEGIN 0 ---- */
int16_t MCU_Temp(void)
{
  static uint8_t kalibracja = 0;
  if (!kalibracja)                                   /* kalibracja raz, przy wyłączonym ADC */
  {
    HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
    kalibracja = 1;
  }
  HAL_ADC_Start(&hadc1);
  if (HAL_ADC_PollForConversion(&hadc1, 10) != HAL_OK)
  {
    HAL_ADC_Stop(&hadc1);
    return 0;
  }
  uint32_t odczyt = HAL_ADC_GetValue(&hadc1);        /* 0–4095 */
  HAL_ADC_Stop(&hadc1);
  /* 3300 – napięcie odniesienia płytki w mV; makro korzysta z danych kalibracyjnych
   * zapisanych w mikrokontrolerze */
  return (int16_t)__HAL_ADC_CALC_TEMPERATURE(3300, odczyt, ADC_RESOLUTION_12B);
}

/* ---- main.h, sekcja USER CODE BEGIN EFP ----
 * deklaracja – potrzebna, gdy funkcję wywołują zadania w app_freertos.c */
int16_t MCU_Temp(void);
