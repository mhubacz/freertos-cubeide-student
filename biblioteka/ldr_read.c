/* Funkcja LDR_Read – jasność z fotorezystora nakładki w % (instrukcja 3/3, zadanie 5).
 * Fotorezystor: PA1 = ADC1, kanał IN2 (skonfigurowany w pliku KA_Multisensor_G491.ioc,
 * rozdzielczość 12 bitów – odczyt 0–4095). Więcej światła = niższe napięcie, dlatego skala
 * jest odwrócona: odczyt 0 → 100 %, odczyt 4095 → 0 %.
 */

/* ---- main.c, sekcja USER CODE BEGIN 0 ---- */
uint8_t LDR_Read(void)
{
  static uint8_t kalibracja = 0;
  if (!kalibracja)                                /* kalibracja raz, przy wyłączonym ADC */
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
  uint32_t odczyt = HAL_ADC_GetValue(&hadc1);     /* 0–4095 */
  HAL_ADC_Stop(&hadc1);
  return (uint8_t)(100U - (odczyt * 100U) / 4095U);
}

/* ---- main.h, sekcja USER CODE BEGIN EFP ---- */
uint8_t LDR_Read(void);
