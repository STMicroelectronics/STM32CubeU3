## <b>Demo Description</b>

The STM32Cube demonstration platform comes on top of STM32Cube as a firmware
package that offers a full set of software components based on a modular
architecture. All modules can be reused separately in standalone applications.

This demonstration is based on the STM32Cube HAL, BSP, component drivers, and
Touch Sensing middleware components and runs on the STM32U3A6H-DK board.

### <b>Demonstration Overview</b>

At startup, once the "STM32U3A6H-DK DEMO" intro completes, the supported demos
are shown on the TFT LCD through the LCD2 BSP interface.

Use the joystick keys UP and DOWN to browse the demos. Use SEL or RIGHT to
launch the selected demo.

The current demonstration menu contains these entries:

- TOUCH
- ULP
- MIC
- IMU
- TFT
- TOF

### <b>Menu Navigation</b>

Joystick actions:

- RIGHT or SEL: launch the selected application or enter a sub-menu.
- LEFT: return to the upper menu level or exit the running demo.
- DOWN: move to the next menu item.
- UP: move to the previous menu item.

Joystick actions are debounced and handled as press-and-release events so that
one joystick action produces one menu transition.

In the ULP demo, one debounced LEFT press returns to the main menu. In the MIC,
IMU, TFT, and TOF demos, press and hold LEFT to exit.

### <b>LEDs</b>

- LED1 is the green LED, LED2 is the red LED, and LED3 is the blue LED.
- During board-level hardware initialization, all three LEDs are turned ON.
- Entering the ultra-low-power demo turns all three LEDs OFF.
- In the TouchWakeup demo, LED3 (blue) turns ON when a touch is detected.
- In the TouchWakeup demo, LED3 turns OFF before the demo prints the STOP2
  entry message and re-enters STOP2.
- In the ultra-low-power demo, LED3 (blue) is used as the activity indicator while the
  low-power mode selection screen is active and after wakeup processing resumes.

### <b>LCD Behavior And Hardware Limitation</b>

- The STM32U3A6H-DK provides a ST77916 TFT LCD.
- The two displays share board hardware resources and cannot be operated
  together reliably for this demonstration.
- To avoid display-resource conflicts, this demonstration intentionally uses
  the TFT LCD only. All menu, status, measurement, message, and graphics
  output is routed through the LCD2 BSP API.
- LCD scrolling and explicit delays are blocking in this application flow.
- While a message is being scrolled or a delay is running, touch and joystick
  handling are not serviced by the demo logic.

========================================
APPLICATIONS LIST
========================================

The current demonstration covers these STM32U3A6H-DK peripherals and external
components:

- TFT LCD driven by the ST77916 controller for all demonstration output.
- VL53L8CXV0GC/1 time-of-flight ranging sensor.
- Joystick for menu navigation and demo control.
- Three user LEDs.
- CMM-4030DT-261075L-TR PDM microphone.
- Touch sensing button used by the touch wakeup flow.
- LSM6DSV16X 3-axis accelerometer and 3-axis gyroscope.

+ TouchWakeup/Touchsensing Demo
========================================

The TouchWakeup demo detects a touch on touch sensor button TS1.

The touch demo displays centered two-line status messages on the TFT LCD. The
current message sequence is:

1. `TOUCH SETUP` / `IN PROGRESS` while the touch-sensing setup and calibration
   loop runs.
2. `TOUCH SETUP` / `COMPLETE` after setup finishes.
3. `VALIDATING` / `TOUCH DETECTION` while the demo enters its touch-detection
   run state.

Touch detection should be considered active after the `VALIDATING` /
`TOUCH DETECTION` message has been displayed.

The touch flow is:

1. Touch, comparator, RTC, and Touch Sensing middleware are initialized.
2. The demo runs its setup and calibration loop.
3. After setup completes, the demo enters run mode and starts the RTC wakeup
   timer with a 250 ms interval.
4. On wakeup, touch state is checked.
5. If touch is detected, LED3 turns ON and the TFT shows `WAKEUP` /
   `TOUCH DETECTED` on separate centered lines for 1 second.
6. If touch is released after a detected touch, LED3 turns OFF and the TFT
   shows `ENTERING` / `STOP2 MODE` for 1 second.
7. The TFT then shows `STOP2 MODE` / `ACTIVE` before the MCU re-enters STOP2
   and waits for the next RTC wakeup.

The status messages clear the TFT before drawing and are centered on separate
rows. Status rendering and explicit delays are blocking, so touch and joystick
input are not handled while those messages are displayed.

+ Ultra Low Power Demo
========================================

Users can switch between ULP modes using the UP and DOWN joystick keys. RIGHT
or SEL selects the highlighted mode.

The current ULP mode list in the project is:

- STDBY
- SLEEP
- LP SLP
- STOP2
- STOP3

The TFT LCD shows the selected mode name while browsing the menu.

Before entering the selected ULP mode, the demo configures a default RTC wakeup
timer to 0xFFFF with DIV16, which corresponds to approximately 32 seconds. STOP2,
STOP3, and Standby use this interval. SLEEP and LP SLEEP replace the default
timer with three RTC wake intervals of about 500 ms each.

The TFT behavior is mode-dependent:

- Before entering any ULP mode, its name and estimated current are displayed
  for two seconds, followed immediately by a final TFT image update attempt.
- During the low-power interval of every mode, the CPU is halted and no TFT
  writes occur, so the last successfully written frame remains static. In
  Sleep and LP Sleep, FMC is not lost; it is idle. The demo performs three
  approximately 500 ms RTC wake cycles; after each wakeup, the CPU writes the
  next frame in a different color without reinitializing the ST77916 controller
  before entering sleep again. LED3 is off while the CPU sleeps and turns on
  after each wake while the new frame is being written. After any ULP mode
  returns, LED3 is explicitly turned on.
- After Sleep or LP Sleep completes, the full TFT display is cleared before
  the selected mode label is shown, so the last image is not left behind the
  label.
- In STOP2 and STOP3, the MCU cannot access the TFT through FMC during the
  low-power interval, so no TFT writes occur and the last image remains static.
  STOP2 retains the image directly. STOP3 uses a low-power pull-up on PF11,
  which is connected to LCD_RST, to keep the ST77916 out of reset and retain
  the image. After wakeup, the system clock is restored and TFT writes resume
  without reinitializing the controller.
- In Standby, no TFT writes occur during the low-power interval. The PF11
  low-power pull-up keeps LCD_RST released so the ST77916 retains the last
  image. The approximately 32-second RTC wake resets the MCU; application
  startup then reinitializes the TFT.
- The normal system clock is restored after low-power wakeup before TFT and
  joystick processing resumes.

The TFT confirms wake, image-retention, and reset behavior, but it cannot
measure current. The displayed current values are estimates; external current
measurement is required to demonstrate the power-saving difference between
SLEEP and LP SLEEP or between STOP2 and STOP3 on the board.

+ Microphone Demo
========================================

The microphone demo uses the CMM-4030DT-261075L-TR PDM microphone path.

- The demo configures a 2 MHz PDM clock and 15.625 kHz PCM output.
- Captured audio is converted to PCM and displayed as synchronized EVT and
  RMS-based dBFS activity values on the TFT LCD.
- `EVTxxx` shows the MDF sound activity event count.
- `-xxDB` shows the microphone level in dBFS, referenced to the PCM16
  full-scale value 32767. This is a relative digital audio level, not an
  acoustic dB SPL measurement.
- Debug WAV capture can be enabled by making MIC_DEBUG_WAV_CAPTURE 1. The MIC
  demo records one second of mono 16-bit PCM at 15.625 kHz into RAM. This
  duration keeps the capture buffer within the project's 64 KiB application
  RAM region.
- The TFT shows `RECxxx` while recording and `WAVOK` after a complete, frozen
  WAV image is ready. At `WAVOK`, halt the target and export exactly
  `MicDebugWavSizeBytes` bytes beginning at `MicDebugWavBuffer` as a `.wav`
  file. The expected completed size is 31,294 bytes: a 44-byte RIFF/WAVE header
  plus 31,250 PCM bytes.
- `MicDebugWavCapturedSamples`, `MicDebugWavCapturedBytes`,
  `MicDebugWavSizeBytes`, `MicDebugWavSampleRateHz`, and `MicDebugWavReady`
  are debugger-visible capture diagnostics. A valid completed capture has
  `MicDebugWavReady == 1`, `MicDebugWavCapturedSamples == 15625`, and
  `MicDebugWavSizeBytes == 31294`.

+ Motion Sensor Demo
========================================

The motion demo uses the LSM6DSV16X 3-axis accelerometer and 3-axis gyroscope.

- The TFT LCD shows accelerometer X-axis data by default.
- Pressing SEL toggles the display to gyroscope Z-axis data.
- The demo uses the board motion-sensor BSP wrapper with I3C1 selected by
  default. I2C3 remains an optional legacy selection through
  `STM32U3A6H_DK_LSM6DSV16X_BUS`.

+ TFT LCD Demo
========================================

The TFT demo uses the ST77916-driven color LCD.

- The demo initializes the TFT panel through the BSP LCD2 API.
- Color fills and geometry primitives are drawn on the TFT panel.

+ Time-of-Flight Demo
========================================

The time-of-flight demo uses the VL53L8CXV0GC/1 ranging sensor.

- The demo uses the board ranging BSP wrapper over the I2C3 bus.
- The sensor is configured in 4x4 continuous ranging mode with a 20 ms timing
  budget and 10 Hz measurement frequency.
- The demo starts blocking continuous ranging and scans all 16 zones in each
  frame.
- For every frame, the TFT LCD displays the minimum valid measured distance
  among all active zones.
- The current implementation does not visualize all zones individually; it
  reduces the ranging result to the nearest valid target distance.

#### <b>Notes</b>

1. Care must be taken when using HAL_Delay(). This function provides accurate
   delay in milliseconds based on a variable incremented in the SysTick ISR.
   If HAL_Delay() is called from a peripheral ISR process, then the SysTick
   interrupt must have higher priority (numerically lower) than the peripheral
   interrupt. Otherwise the caller ISR process will be blocked.

2. The application must keep the SysTick time base at 1 millisecond to ensure
   correct HAL operation.

3. Because several demo flows use blocking LCD scrolling and delay calls,
   reaction time to joystick or touch input depends on the currently active
   screen and processing path.

4. The microphone dBFS display is relative to digital full scale and should not
   be interpreted as a calibrated acoustic sound pressure level.

### <b>Keywords</b>

LCD, TFT, ST77916, VL53L8CX, joystick, LEDs, RTC, low power modes,
touch sensing, microphone, CMM4030, LSM6DSV16X, motion sensor,
time-of-flight

### <b>Directory Contents</b>

- Demo/Src/main.c main program entry point
- Demo/Src/system_stm32u3xx.c STM32U3xx system clock configuration file
- Demo/Src/stm32u3xx_it.c interrupt handlers
- Demo/Src/stm32u3xx_hal_msp.c HAL MSP module
- Demo/Inc/main.h main program header file
- Demo/Inc/stm32u3xx_hal_conf.h HAL configuration file
- Demo/Inc/stm32u3xx_it.h interrupt handlers header file
- main_app/app_main.c demo menu and application implementation
- main_app/touchsensing.c touch middleware initialization wrapper

### <b>Hardware And Software Environment</b>

- This demonstration runs on STM32U3A6xx devices.
- This demonstration has been compiled with EWARM 9.20.1.
- This demonstration has been tested with the STMicroelectronics
  STM32U3A6H-DK board.

### <b>How To Use It</b>

To run the demonstration:

- Open the project in your preferred toolchain.
- Rebuild all files and load the image into target memory.
- Run the application.
- Use the joystick to browse and launch the individual demos.