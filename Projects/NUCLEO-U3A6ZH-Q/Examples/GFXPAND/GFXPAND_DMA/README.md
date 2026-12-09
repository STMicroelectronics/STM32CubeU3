## <b>GFXPAND_DMA Example Description</b>

This example provides a description of how to use the GFXPAND peripheral in DMA mode to decode a 128x128 image
encoded in QOI format into an ARGB8888 output buffer on STM32U3A6ZH devices.

The compressed input stream is transferred to the GFXPAND input FIFO through GPDMA, while the decoded output pixels
are transferred from the GFXPAND output FIFO to memory through GPDMA.

At the end of the process, the generated output buffer is compared with a reference buffer stored in memory. If the
comparison is successful, the LED_GREEN is turned on and the application remains in the success state. If an error
occurs, or if the generated buffer do not match, LED_GREEN is turned off

#### <b>Notes</b>

 1.  Care must be taken when using HAL_Delay(), this function provides accurate delay (in milliseconds)
     based on variable incremented in SysTick ISR. This implies that if HAL_Delay() is called from
     a peripheral ISR process, then the SysTick interrupt must have higher priority (numerically lower)
     than the peripheral interrupt. Otherwise the caller ISR process will be blocked.
     To change the SysTick interrupt priority you have to use HAL_NVIC_SetPriority() function.

 2.  The example needs to ensure that the SysTick time base is always set to 1 millisecond
     to have correct HAL operation.


### <b>Keywords</b>

GFXPAND, Chrom-Xpander, DMA, GPDMA, QOI, ARGB8888, Image decoding, STM32U3, HAL

### <b>Directory contents</b>

        - GFXPAND/GFXPAND_DMA/Inc/main.h                          Header for main.c module
        - GFXPAND/GFXPAND_DMA/Inc/stm32u3xx_hal_conf.h            HAL configuration file
        - GFXPAND/GFXPAND_DMA/Inc/stm32u3xx_it.h                  Interrupt handlers header file
        - GFXPAND/GFXPAND_DMA/Inc/stm32u3xx_nucleo_conf.h         BSP configuration file
        - GFXPAND/GFXPAND_DMA/Inc/gfxpand_qoi_argb8888_128x128_input.h   Input reference buffer
        - GFXPAND/GFXPAND_DMA/Inc/gfxpand_qoi_argb8888_128x128_output.h  Output reference buffer
        - GFXPAND/GFXPAND_DMA/Src/main.c                          Main program
        - GFXPAND/GFXPAND_DMA/Src/stm32u3xx_hal_msp.c             HAL MSP file
        - GFXPAND/GFXPAND_DMA/Src/stm32u3xx_it.c                  Interrupt handlers
        - GFXPAND/GFXPAND_DMA/Src/system_stm32u3xx.c              STM32U3xx system source file

### <b>Hardware and software environment</b>

  - This example runs on STM32U3A6ZH devices.
  - This example has been developed for the NUCLEO-U3A6ZH-Q board.
  - The example uses the STM32 HAL drivers.

### <b>How to use it ?</b>

In order to make the program work, you must do the following:

 - Open the example project with a supported toolchain
 - Build the project
 - Program the application into the target device
 - Run the example