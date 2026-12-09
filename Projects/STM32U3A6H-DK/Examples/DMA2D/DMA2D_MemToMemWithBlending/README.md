## <b>DMA2D_MemToMemWithBlending Example Description</b>

This example demonstrates DMA2D Pixel Format Conversion (PFC) and DMA2D Memory-to-Memory blending on STM32U3A6H-DK,
then displays the RGB565 result on the external ST77916 TFT through the BSP LCD2 interface (FMC bus path).

Two source images are stored in Flash as RGB565 arrays:

1. `RGB565_240x130_1` (240 x 130)
2. `RGB565_240x130_2` (240 x 130)

The working destination buffer is `lcd_frame_buffer` in SRAM, size `240 x 130` in RGB565.

**The example acts as follows:**

1. Initializes HAL, system clock, GPIO, ICACHE, board LEDs, and LCD2 in landscape orientation, then explicitly turns the display on.
2. Reads LCD width and height through BSP and computes centered display coordinates at runtime.
3. Clears LCD to black.
4. Copies image 1 (Flash -> SRAM) using DMA2D M2M_PFC and displays it on TFT for 2 seconds.
5. Copies image 2 (Flash -> SRAM) using DMA2D M2M_PFC and displays it on TFT for 2 seconds.
6. Blends image 1 and image 2 using DMA2D M2M_BLEND (both layers RGB565, alpha 0x7F / 0x7F), writes result to SRAM.
7. Waits up to 1 second for the transfer-complete callback, then displays blended image on TFT for 2 seconds.
8. Repeats forever.

**Display behavior details:**

- The image is centered using LCD runtime size (`BSP_LCD2_GetXSize` and `BSP_LCD2_GetYSize`).
- Display upload uses line-by-line transfer with vertical flip correction to compensate panel orientation,
  so the shown image appears upright on screen.

STM32U3A6H-DK board LEDs monitor status:

- **LED_GREEN** turns on when DMA2D blending transfer complete callback is executed.
- **LED_BLUE** turns on when DMA2D transfer error callback is executed, before entering `Error_Handler()`.
- **LED_RED** turns on in `Error_Handler()` (init, DMA, LCD display failure, or blending timeout). Execution stops on error.

#### <b>Notes</b>

1. LCD display path uses `BSP_LCD2_FillRGBRect` (RGB565).
2. FMC clock must not be disabled by BSP configuration overrides.
3. Image uploads use 240-pixel rows, within the ST77916 driver's 360-pixel staging buffer capacity.
4. `HAL_Delay(2000)` is used between display phases to make each stage visible.
5. `BSP_LCD2_Init()` exits sleep mode but does not turn the display on. `BSP_LCD2_DisplayOn()` is required before the images can be visible.
6. DMA2D copy failures and LCD clear failures are checked instead of silently continuing with invalid display content.

### <b>Keywords</b>

DMA2D, Blending, PFC, RGB565, STM32U3A6H-DK, ST77916, FMC, LCD, Memory to memory, Graphics

### <b>Directory contents</b>

        - DMA2D/DMA2D_MemToMemWithBlending/Inc/main.h                          Header for main.c module
        - DMA2D/DMA2D_MemToMemWithBlending/Inc/stm32u3a6h_discovery_conf.h     BSP configuration file
        - DMA2D/DMA2D_MemToMemWithBlending/Inc/stm32u3xx_hal_conf.h             HAL configuration file
        - DMA2D/DMA2D_MemToMemWithBlending/Inc/stm32u3xx_it.h                   Interrupt handlers header file
        - DMA2D/DMA2D_MemToMemWithBlending/Inc/RGB565_240x130_1.h               RGB565 foreground image
        - DMA2D/DMA2D_MemToMemWithBlending/Inc/RGB565_240x130_2.h               RGB565 background image
        - DMA2D/DMA2D_MemToMemWithBlending/Src/main.c                           Main program
        - DMA2D/DMA2D_MemToMemWithBlending/Src/stm32u3xx_it.c                   Interrupt handlers
        - DMA2D/DMA2D_MemToMemWithBlending/Src/stm32u3xx_hal_msp.c              HAL MSP module
        - DMA2D/DMA2D_MemToMemWithBlending/Src/system_stm32u3xx.c               STM32U3xx system source file

### <b>Hardware and Software environment</b>

- This example runs on STM32U3A6xx devices.
- This example is intended for the STMicroelectronics STM32U3A6H-DK board with ST77916 LCD.

### <b>How to use it ?</b>

#### CubeMX configuration

`DMA2D_MemToMemWithBlending.ioc` targets STM32U3A6ZHT6Q (LQFP144,
TrustZone disabled), using the NUCLEO-U3A6ZH-Q DMA2D IOC device metadata.
It requires CubeMX 6.19.0 / DB.6.0.190 with STM32U3A6 support and
STM32Cube FW_U3 V1.5.0RC3. The target toolchain is EWARM V9.20.

The configuration selects 48 MHz MSIS/2, SMPS, voltage scale 2, two-way
ICACHE, RGB565 blending with alpha 0x7F on both layers, and DMA2D IRQ priority 0.
The LCD uses FMC bank 2, an 8-bit data bus, PF0/A0 register select, and
PG9/NE2 chip select. The board must provide the PG9-to-LCD-CS connection
used by the BSP (the BSP describes a fly-wire to the LCD CS on PF12).
PF11 is LCD reset, PF13 is TE input, and PE11 is active-low backlight.

Generate into a separate working copy before merging. The IOC configures
peripherals; it does not recreate the ST77916 BSP integration, image arrays,
framebuffer, callbacks, or demonstration loop. Retain the BSP's VddIO2 enable,
LCD reset sequence, and explicit `BSP_LCD2_DisplayOn()` call. Keep only one
owner of FMC initialization when merging generated `MX_FMC_Init()` with the
existing BSP-managed FMC path. Retain the per-blend `MX_DMA2D_Init()` call
because the polling copy helper reconfigures the same peripheral.
`KeepUserCode` and backup settings do not preserve arbitrary edits outside
USER CODE sections or guarantee preservation of the IAR project/linker setup.

The IOC was structurally checked and its FMC parameters checked against an
installed CubeMX peripheral schema. Exact-device CubeMX load/regeneration
and hardware validation remain pending: the installed 6.13/6.17 databases
do not contain STM32U3A6.

In order to make the program work, you must do the following:

- Open your preferred toolchain.
- Rebuild all files and load your image into target memory.
- Run the example.
