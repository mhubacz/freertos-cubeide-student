/* Zadanie displayTask – wyświetlanie liczby na wyświetlaczu nakładki (instrukcja 3/3, zadanie 5).
 *
 * Multipleksowanie: w każdym kroku świeci jedna pozycja i najwyżej 3 segmenty jej cyfry
 * (pin COM bez tranzystora nie może przewodzić prądu więcej niż trzech segmentów).
 * Cyfra = 3 kroki (grupy A–C, D–F, G i DP), cały wyświetlacz = 12 kroków po 1 ms (ok. 83 Hz).
 *
 * Co wyświetlić, ustawiają inne zadania przez zmienne dispValue i dispDot, np.:
 *   temperatura 23,5 °C (TEMP_Read daje 235): dispValue = 235;  dispDot = 2;   →  " 23.5"
 *   ciśnienie 1013 hPa:                       dispValue = 1013; dispDot = -1;  →  "1013"
 *   jasność 57 %:                             dispValue = 57;   dispDot = -1;  →  "  57"
 * Zapis 16-bitowej zmiennej jest niepodzielny, więc do samego wyświetlania mutex nie jest potrzebny.
 *
 * STM32CubeMX: FREERTOS → Tasks and Queues → Add: Task Name displayTask, Priority osPriorityAboveNormal,
 * Entry Function StartDisplayTask, Stack Size 128. TICK_RATE_HZ = 1000 (osDelay(1) = 1 ms).
 */

/* ---- app_freertos.c, sekcja USER CODE BEGIN Includes ---- */
#include "multisensor.h"

/* ---- app_freertos.c, sekcja USER CODE BEGIN Variables ---- */
volatile uint16_t dispValue = 0;   /* liczba 0–9999 */
volatile int8_t   dispDot   = -1;  /* kropka po cyfrze na pozycji 0 (COM1) … 3 (COM4); -1 – bez kropki */

/* ---- app_freertos.c, treść funkcji zadania (między USER CODE BEGIN/END StartDisplayTask) ---- */
void StartDisplayTask(void *argument)
{
  static const enum dispPos pozycja[4] = { DISP_POS_1, DISP_POS_2, DISP_POS_3, DISP_POS_4 };
  static const uint8_t grupa[3] = { DISP_GROUP_1, DISP_GROUP_2, DISP_GROUP_3 };

  for (;;)
  {
    const uint16_t v = dispValue;
    const int8_t dot = dispDot;
    const uint8_t cyfra[4] = { (uint8_t)(v / 1000U % 10U), (uint8_t)(v / 100U % 10U),
                               (uint8_t)(v / 10U % 10U),   (uint8_t)(v % 10U) };

    /* pierwsza wyświetlana pozycja – zera na początku są wygaszone, ale nie przed kropką */
    int8_t pierwsza = (v >= 1000U) ? 0 : (v >= 100U) ? 1 : (v >= 10U) ? 2 : 3;
    if (dot >= 0 && dot < pierwsza)
    {
      pierwsza = dot;
    }

    for (int8_t p = 0; p < 4; p++)
    {
      uint8_t seg = (p < pierwsza) ? 0U : (uint8_t)DISP_DigitSegments(cyfra[p]);
      if (p == dot)
      {
        seg |= DISP_SEG_DP;
      }
      for (uint8_t g = 0; g < 3U; g++)
      {
        DISP_SetSegments(DISP_SEG_NONE);          /* najpierw gaszenie – cyfra nie „przenika” */
        DISP_SetPositions(pozycja[p]);
        DISP_SetSegments((enum dispSeg)(seg & grupa[g]));
        osDelay(1);
      }
    }
  }
}
