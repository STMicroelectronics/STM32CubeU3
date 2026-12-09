## <b>XSPI_NOR_ReadWrite_DMA_DTR Example Description</b>

This example demonstrates how to use the STM32U3 XSPI peripheral with an external NOR memory and GPDMA transfers in octal DTR mode.

The application initializes OCTOSPI1 and configures the IS25LX512M memory mounted on the STM32U3A6H-DK in octal DTR mode.
It repeatedly erases a 4-Kbyte subsector, programs one 256-byte page using GPDMA, reads the page back using GPDMA,
and compares the received data with the transmitted buffer.

#### <b>Clock and DLYB configuration</b>

The example uses the validated STM32U3A6H-DK DTR timing configuration:

- MSIS system clock: 96 MHz (`RCC_MSI_DIV1`)
- MSIK XSPI kernel clock: 96 MHz (`RCC_MSI_DIV1`)
- XSPI prescaler: 1, producing a 48 MHz XSPI clock
- Voltage scaling: range 1
- Flash latency: configured before and after the 96 MHz clock switch

DHQC is enabled before XSPI initialization. The OCTOSPI delay block is calibrated with
`HAL_XSPI_DLYB_GetClockPeriod()`, the detected phase is divided by four, and `PhaseSel` and
`Units` are read back after `HAL_XSPI_DLYB_SetConfig()`.

The OCTOSPI1 kernel clock is selected from MSIK.

#### <b>Example execution</b>

The erase command is issued in interrupt mode.
GPDMA1 Channel 1 handles XSPI transmission and GPDMA1 Channel 0 handles XSPI reception.
Completion callbacks advance the application state machine.
After each comparison, the address advances by one page and wraps to the beginning after reaching the end of the 64-Mbyte NOR memory.

STM32U3A6H-DK board LEDs report the result:

- **LED_GREEN** toggles after each successful comparison.
- **LED_RED** turns on when a comparison fails.
- **LED_RED** toggles when a HAL operation reports an error.

#### <b>Notes</b>

1. The board BSP is used only for LED status. NOR initialization and access use the HAL XSPI driver directly.
2. Memory commands, register values, and timing definitions are declared locally in `Inc/main.h`; the example does not depend on the IS25LX512M component driver.
3. GPDMA1 Channel 1 is configured for memory-to-OCTOSPI1 transfers and Channel 0 for OCTOSPI1-to-memory transfers.
4. The application erases one 4-Kbyte subsector before each 256-byte page program operation.
5. The SysTick time base must remain configured for a 1 ms tick for correct HAL delay and timeout operation.

### <b>Keywords</b>

Memory, XSPI, OCTOSPI, NOR, GPDMA, Read, Write, Octal, DTR

### <b>Directory contents</b>

        - XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Inc/main.h                      Main program and NOR definitions header
        - XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Inc/stm32u3a6h_discovery_conf.h BSP configuration file
        - XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Inc/stm32u3xx_hal_conf.h        HAL configuration file
        - XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Inc/stm32u3xx_it.h              Interrupt handlers header
        - XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Src/main.c                      Main program
        - XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Src/stm32u3xx_hal_msp.c         HAL MSP and DMA configuration
        - XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Src/stm32u3xx_it.c              Interrupt handlers
        - XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Src/system_stm32u3xx.c          STM32U3xx system source

### <b>Hardware and Software environment</b>

- This example runs on STM32U3A6xx devices.
- This example is intended for the STMicroelectronics STM32U3A6H-DK board with its on-board IS25LX512M NOR memory.

### <b>How to use it ?</b>

- Open `EWARM/Project.eww` with IAR Embedded Workbench for Arm.
- Rebuild the project and load the image into the target memory.
- Run the example.
