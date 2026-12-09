## <b>DMA2D_MemoryToMemory Example Description</b>

This example describes how to configure the DMA2D peripheral in Memory-to-Memory transfer
mode. The example is based on the STM32U3xx DMA2D LL API. Peripheral initialization is done
using LL unitary services functions for optimization purpose (performance and size).

At the beginning of the main program, the SystemClock_Config() function configures the system
clock (SYSCLK) to run at 96 MHz.

The example achieves a DMA2D transfer of an internal SRAM static texture array aBufferInput[]
of size 16x32 and format ARGB4444 (16 bpp) to a destination buffer in internal SRAM in
array aBufferResult[].
The number of bytes transferred is then 16x32x2=1024 bytes.

After DMA2D configuration, the data transfer is performed in polling mode and then the transferred
data are checked by comparing the source and destination buffers aBufferInput[] and aBufferResult[].

NUCLEO-U3A6ZH-Q board LED1 can be used to monitor the transfer status:

- LED1 is ON in case of successful transfer.
- LED1 is blinking in case of transfer error.

### <b>Keywords</b>

Display, Graphics, DMA2D, SRAM, ARGB4444, Memory to Memory

### <b>Directory contents</b>

  - DMA2D/DMA2D_MemoryToMemory/Inc/stm32u3xx_it.h          Interrupt handlers header file
  - DMA2D/DMA2D_MemoryToMemory/Inc/main.h                  Header for main.c module
  - DMA2D/DMA2D_MemoryToMemory/Inc/stm32_assert.h          Template file to include assert_failed function
  - DMA2D/DMA2D_MemoryToMemory/Src/stm32u3xx_it.c          Interrupt handlers
  - DMA2D/DMA2D_MemoryToMemory/Src/main.c                  Main program
  - DMA2D/DMA2D_MemoryToMemory/Src/system_stm32u3xx.c      STM32U3xx system source file

### <b>Hardware and Software environment</b>

  - This example runs on STM32U3A6xx devices.

  - This example has been tested with NUCLEO-U3A6ZH-Q board and can be
    easily tailored to any other supported device and development board.

### <b>How to use it ?</b>

In order to make the program work, you must do the following:

 - Open your preferred toolchain
 - Rebuild all files and load your image into target memory
 - Run the example
