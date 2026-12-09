## <b>XSPI_NOR_AutoPolling_DTR Example Description</b>
This example demonstrates direct use of the STM32U3 HAL XSPI driver with the IS25LX512M NOR
memory mounted on the STM32U3A6H-DK. No BSP memory access API is used. The BSP is used only
for board LED control and board configuration headers.

The example performs the following test at address `0x00000000`:
1. Configure OCTOSPI1 and calibrate its delay block.
2. Reset the memory in SPI STR, OPI STR, and OPI DTR command formats.
3. Configure the memory's OPI DTR dummy cycles and output-driver strength in SPI STR.
4. Switch the memory to OPI DTR and verify configuration register 0 with value `0xE7`.
5. Erase one 4-KB subsector and verify completion through the status and flag registers.
6. Program one 256-byte page with an incrementing pattern.
7. Read the page in OPI DTR and compare it with the transmit buffer.

#### <b>Clock and DLYB configuration</b>

The example uses the following clock configuration:

- MSIS system clock: 96 MHz (`RCC_MSI_DIV1`)
- MSIK XSPI kernel clock: 96 MHz (`RCC_MSI_DIV1`)
- XSPI prescaler: 1, producing a 48 MHz XSPI clock
- Voltage scaling: range 1
- Flash latency: configured before and after the 96 MHz clock switch

For DTR operation, the example enables DHQC and calibrates the OCTOSPI delay block with
`HAL_XSPI_DLYB_GetClockPeriod()`. It divides the detected phase by four, writes the result
with `HAL_XSPI_DLYB_SetConfig()`, and reads it back with `HAL_XSPI_DLYB_GetConfig()` to verify
that the selected `PhaseSel` and `Units` values were accepted.

#### <b>Command and protocol model</b>

Before the memory enters DOPI, configuration writes use SPI STR: one instruction line,
one address line, and one data line. After the switch, memory commands use OPI DTR:
instruction, address, and data phases use eight lines and both clock edges.

The `XSPI_ConfigCommand()` helper fills the HAL regular-command structure. The caller supplies
the line widths, instruction/address/data DTR modes, data length, and dummy cycles for the
specific memory operation.

DQS is enabled for OPI DTR reads and register polling. Page program explicitly disables DQS
because the IS25LX512M page-program data phase is clock-edge based. DHQC is enabled globally
for DTR timing.

#### <b>Automatic polling and status registers</b>

The example uses two memory status registers:

- Status Register, command `0x05FA` in OPI DTR: WEL confirms write-enable and WIP indicates
  that erase/program is still in progress. DTR register reads transfer two bytes; the example
  uses the first returned byte.
- Flag Status Register, command `0x70F0`: READY confirms completion, while protection,
  program-fail, erase-fail, and suspend bits are checked explicitly.

`HAL_XSPI_AutoPolling()` performs the repeated status-register access in hardware. The example
then performs explicit status and flag reads so the result can be inspected in a debugger.

#### <b>Result and diagnostics</b>

- **LED_GREEN** is on when the received page matches the transmit buffer.
- **LED_RED** is on when the comparison fails.
- **LED_RED** toggles in `Error_Handler()` when a HAL operation or validation check fails.

The following volatile variables are available for debugger inspection:

- `XSPI_StatusRegister`
- `XSPI_EraseStatusRegister`
- `XSPI_ProgramStatusRegister`
- `XSPI_FlagStatus`

#### <b>Notes</b>

1. Memory commands, register values, and timing definitions are declared locally in `Inc/main.h`.
2. The test uses the first 4-KB subsector and the first 256-byte page of the external NOR.
3. The SysTick time base must remain configured for a 1 ms tick for HAL delays and timeouts.
4. The example expects the IS25LX512M fitted to the STM32U3A6H-DK and the board's OCTOSPI1 pin mapping.

### <b>Keywords</b>

Memory, XSPI, OCTOSPI, NOR, Automatic polling, Read, Write, Octal, DTR

### <b>Directory contents</b>

        - XSPI/XSPI_NOR_AutoPolling_DTR/Inc/main.h                   Main program and NOR definitions header
        - XSPI/XSPI_NOR_AutoPolling_DTR/Inc/stm32u3a6h_discovery_conf.h BSP configuration file
        - XSPI/XSPI_NOR_AutoPolling_DTR/Inc/stm32u3xx_hal_conf.h    HAL configuration file
        - XSPI/XSPI_NOR_AutoPolling_DTR/Inc/stm32u3xx_it.h          Interrupt handlers header
        - XSPI/XSPI_NOR_AutoPolling_DTR/Src/main.c                  Main program
        - XSPI/XSPI_NOR_AutoPolling_DTR/Src/stm32u3xx_hal_msp.c     HAL MSP module
        - XSPI/XSPI_NOR_AutoPolling_DTR/Src/stm32u3xx_it.c          Interrupt handlers
        - XSPI/XSPI_NOR_AutoPolling_DTR/Src/system_stm32u3xx.c      STM32U3xx system source

### <b>Hardware and Software environment</b>

- This example runs on STM32U3A6xx devices.
- This example is intended for the STMicroelectronics STM32U3A6H-DK board with its on-board IS25LX512M NOR memory.

### <b>How to use it ?</b>

- Open `EWARM/Project.eww` with IAR Embedded Workbench for Arm.
- Rebuild the project and load the image into the target memory.
- Run the example.
- Use the debugger to inspect the status variables if the red LED indicates an error.