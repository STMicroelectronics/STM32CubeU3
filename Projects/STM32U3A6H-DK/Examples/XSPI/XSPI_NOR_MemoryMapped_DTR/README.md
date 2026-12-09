## <b>XSPI_NOR_MemoryMapped_DTR Example Description</b>

This example demonstrates how to use the STM32U3 XSPI peripheral with an external NOR memory in memory-mapped octal DTR mode.

The application initializes OCTOSPI1 and configures the IS25LX512M memory mounted on the STM32U3A6H-DK in octal DTR mode.
For each page, it erases the corresponding 4-Kbyte subsector and programs 256 bytes using indirect HAL XSPI commands.
It then configures memory-mapped mode, reads the programmed data directly through the OCTOSPI1 memory aperture,
and compares it with the transmitted buffer.

After each comparison, the application aborts memory-mapped mode, advances to the next page, and repeats.
The address wraps to the beginning after reaching the end of the 64-Mbyte NOR memory.

#### <b>Clock and DLYB configuration</b>

The example uses the DTR clock arrangement validated on the STM32U3A6H-DK:

- MSIS system clock: 96 MHz (`RCC_MSI_DIV1`)
- MSIK XSPI kernel clock: 96 MHz (`RCC_MSI_DIV1`)
- XSPI prescaler: 1, producing a 48 MHz XSPI clock
- Voltage scaling: range 1
- Flash latency: configured before and after the 96 MHz clock switch

DHQC is enabled before the initial XSPI initialization. The OCTOSPI delay block is calibrated
with `HAL_XSPI_DLYB_GetClockPeriod()`, the detected phase is divided by four, and the programmed
`PhaseSel` and `Units` values are read back and checked.

For OPI DTR, DQS is enabled for reset, erase, register polling, and memory-mapped reads. It is
disabled for page-program and memory-mapped write configuration, matching the IS25LX512M data
phase requirements.

STM32U3A6H-DK board LEDs report the result:

- **LED_GREEN** toggles after each successful comparison.
- **LED_RED** turns on when a comparison fails.
- **LED_RED** toggles when a HAL operation reports an error.

#### <b>Notes</b>

1. The board BSP is used only for LED status. NOR initialization and access use the HAL XSPI driver directly.
2. Memory commands, register values, and timing definitions are declared locally in `Inc/main.h`; the example does not depend on the IS25LX512M component driver.
3. The application erases one 4-Kbyte subsector before each 256-byte page program operation.
4. The SysTick time base must remain configured for a 1 ms tick for correct HAL delay and timeout operation.

### <b>Keywords</b>

Memory, XSPI, OCTOSPI, NOR, Memory mapped, Read, Write, Octal, DTR

### <b>Directory contents</b>

        - XSPI/XSPI_NOR_MemoryMapped_DTR/Inc/main.h                       Main program and NOR definitions header
        - XSPI/XSPI_NOR_MemoryMapped_DTR/Inc/stm32u3a6h_discovery_conf.h BSP configuration file
        - XSPI/XSPI_NOR_MemoryMapped_DTR/Inc/stm32u3xx_hal_conf.h        HAL configuration file
        - XSPI/XSPI_NOR_MemoryMapped_DTR/Inc/stm32u3xx_it.h              Interrupt handlers header
        - XSPI/XSPI_NOR_MemoryMapped_DTR/Src/main.c                      Main program
        - XSPI/XSPI_NOR_MemoryMapped_DTR/Src/stm32u3xx_hal_msp.c         HAL MSP module
        - XSPI/XSPI_NOR_MemoryMapped_DTR/Src/stm32u3xx_it.c              Interrupt handlers
        - XSPI/XSPI_NOR_MemoryMapped_DTR/Src/system_stm32u3xx.c          STM32U3xx system source

### <b>Hardware and Software environment</b>

- This example runs on STM32U3A6xx devices.
- This example is intended for the STMicroelectronics STM32U3A6H-DK board with its on-board IS25LX512M NOR memory.

### <b>How to use it ?</b>

- Open `EWARM/Project.eww` with IAR Embedded Workbench for Arm.
- Rebuild the project and load the image into the target memory.
- Run the example.
