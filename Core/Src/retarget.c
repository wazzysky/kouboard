/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    retarget.c
  * @brief   Minimal stdio retarget for boards without UART.
  ******************************************************************************
  */
/* USER CODE END Header */

#include <stdio.h>

#if defined(__CC_ARM)
#pragma import(__use_no_semihosting)

struct __FILE
{
  int handle;
};

FILE __stdout;
FILE __stdin;

int fputc(int ch, FILE *f)
{
  (void)f;
  return ch;
}

int fgetc(FILE *f)
{
  (void)f;
  return 0;
}

int ferror(FILE *f)
{
  (void)f;
  return 0;
}

void _ttywrch(int ch)
{
  (void)ch;
}

void _sys_exit(int return_code)
{
  (void)return_code;
  while (1)
  {
  }
}

#elif defined(__GNUC__)

int _write(int file, char *ptr, int len)
{
  (void)file;
  (void)ptr;
  return len;
}

#endif
