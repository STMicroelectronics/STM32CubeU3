---
pagetitle: Release Notes for STM32U3A6H_DK BSP Drivers
lang: en
header-includes: <link rel="icon" type="image/x-icon" href="_htmresc/favicon.png" />
---
::: {.row}
::: {.col-sm-12 .col-lg-4}

<center>
# Release Notes for <mark>STM32U3A6H_DK BSP Drivers</mark>
Copyright &copy; 2026 STMicroelectronics\

[![ST logo](_htmresc/st_logo_2020.png)](https://www.st.com){.logo}
</center>

# Purpose

The BSP (Board Specific Package) drivers are parts of the STM32Cube package based on the HAL drivers and provide a set of high level APIs relative to the hardware components and features in the evaluation boards, discovery kits and nucleo boards coming with the STM32Cube package for a given STM32 series.

The BSP drivers allow a quick access to the boards’ services using high level APIs and without any specific configuration as the link with the HAL and the external components is done in intrinsic within the drivers.

From project settings points of view, user has only to add the necessary driver’s files in the workspace and call the needed functions from examples. However some low level configuration functions are weak and can be overridden by the applications if user wants to change some BSP drivers default behavior.

:::

::: {.col-sm-12 .col-lg-8}
# Update History

::: {.collapse}
<input type="checkbox" id="collapse-section1" checked aria-hidden="true">
<label for="collapse-section1" aria-hidden="true">__V1.0.0 / 28-October-2026__</label>
<div>
## Official Release

- Official Release V1.0.0 of STM32CubeU3 Discovery BSP Drivers supporting STM32U396xx/STM32U3A6xx devices

## Contents

- Release of board drivers for **DK-U3A6ZH board**
	- in line with STM32Cube BSP drivers development guidelines (UM2298 - revision 2)
- BSP files have been validated on MB2433-U3A6H
- BSP driver provides APIs to access components/features present on Discovery board
    - Segment LCD: GH08172
    - TFT LCD: ST77916
    - Joystick: MT-008A
    - MEMs microphone: CMM-4030DT-261075L-TR
    - 3-axis digital accelerometer and a 3-axis digital gyroscope: LSM6DSV16X
    - Serial Flash memory: ISSI IS25LX512M
	- TOF sensor driver: VL53L8CX
	- Humidity and Temperature sensor driver: SHT40

## Known Limitations

- None

## Dependencies

- None

## Notes

- None
</div>
:::


:::
:::

<footer class="sticky">
For complete documentation on <mark>STM32 Microcontrollers</mark> ,
visit: [[www.st.com](http://www.st.com/STM32)]{style="font-color: blue;"}
</footer>
