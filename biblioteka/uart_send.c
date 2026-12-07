/* Funkcja UART_Send – wysyłanie tekstu na terminal (instrukcja 1/3, zadanie 10).
 * Wykorzystywana w instrukcjach 2/3 i 3/3. Fragmenty wpisz w podane sekcje USER CODE.
 *
 * Port: projekt z instrukcji 1/3 (sama płytka Nucleo)  – LPUART1, uchwyt hlpuart1
 *       projekt z pliku KA_Multisensor_G491.ioc       – USART2,  uchwyt huart2
 * Oba porty: PA2/PA3, wirtualny port COM programatora ST-LINK, 115200 bit/s, 8N1.
 */

/* ---- main.c, sekcja USER CODE BEGIN Includes ---- */
#include <stdio.h>    /* snprintf */
#include <string.h>   /* strlen   */

/* ---- main.c, sekcja USER CODE BEGIN 0 ---- */
void UART_Send(const char *text)
{
  /* Wysyła strlen(text) bajtów; czeka najwyżej 100 ms na koniec transmisji. */
  HAL_UART_Transmit(&hlpuart1, (const uint8_t *)text, (uint16_t)strlen(text), 100);
  /* w projekcie z nakładką: HAL_UART_Transmit(&huart2, …) */
}

/* ---- main.h, sekcja USER CODE BEGIN EFP ----
 * deklaracja – potrzebna, gdy funkcję wywołują zadania w app_freertos.c */
void UART_Send(const char *text);

/* ---- przykład użycia (pętla główna albo zadanie FreeRTOS) ---- */
char buf[48];
snprintf(buf, sizeof buf, "Temperatura MCU: %d C\r\n", tempMCU);
UART_Send(buf);
