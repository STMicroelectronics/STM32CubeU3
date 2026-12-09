call ../env.bat
:: Get config updated by OEMiROT_Boot
call img_config.bat

set param2=%2
set rdp_lev=%param2%
set rot_provisioning_path=%rot_provisioning_path:"=%
:: Enable delayed expansion
setlocal EnableDelayedExpansion

set bootpath=OEMiROT

:: Data updated with the postbuild of OEMiROT-Boot
set sec1_start=0x0
set sec1_end=0x1E
set sec2_start=0x3F
set sec2_end=0x0
set wrp1a_start=0x4
set wrp1a_end=0x15
set wrp2a_start=0x3A
set wrp2a_end=0x3F
set wrp2b_start=
set wrp2b_end=
set hdp1_start=
set hdp1_end=0x15
set hdp2_start=0x3f
set hdp2_end=0x15
set boot_lck=
set secbootadd0=0x1800C0
set flashsectnbr=0x3F

set slot0=0xC016000
set slot1=0xC01F000
set slot2=0xC051000
set slot3=0xC05A000
set slot4=0x0
set slot5=0x0
set slot6=0x0
set slot7=0x0

set keyaddress=0xC004000
set bootaddress=0xC006000
set oemirot_oemurot_slot0=0x0

set s_code_image=%oemirot_appli_secure%
set ns_code_image=%oemirot_appli_non_secure%
set s_data_image=s_data_init_sign.bin
set ns_data_image=ns_data_init_sign.bin

:: STM32CubeProgammer connection
set connect_no_reset=-c port=SWD mode=Hotplug
set connect_reset=-c port=SWD mode=UR
set connect_hardware_reset=-c port=SWD mode=powerdown -hardRst

:: Get config updated by OEMiROT_Boot
set appli_dir=..\..\%oemirot_appli_path_project%
set boot_dir="..\..\%oemirot_boot_path_project%"

:: =============================================== Remove protections and initialize Option Bytes ==========================================
set remove_protect_init=SRAM2_RST=0
set remove_bank1_protect=-ob SECWM1_PSTRT=%flashsectnbr% SECWM1_PEND=0 WRP1A_PSTRT=%flashsectnbr% WRP1A_PEND=0 WRP1B_PSTRT=%flashsectnbr% WRP1B_PEND=0 %remove_protect_init%
set remove_bank2_protect=-ob SECWM2_PSTRT=%flashsectnbr% SECWM2_PEND=0 WRP2A_PSTRT=%flashsectnbr% WRP2A_PEND=0 WRP2B_PSTRT=%flashsectnbr% WRP2B_PEND=0
set erase_all=-e all
set remove_hdp_protection=-ob HDP1_PEND=0 HDP1EN=0xB4 HDP2_PEND=0 HDP2EN=0xB4
set remove_boot_lock=-ob BOOT_LOCK=0
set wrp_protect=
:: lock write protection when rdp level >= 1
if %rdp_lev% GEQ 1 (
  set wrp_protect=UNLOCK_1A=0 UNLOCK_1B=0 UNLOCK_2A=0 UNLOCK_2B=0
)

:: =============================================================== Hardening ===============================================================
set hide_protect_1=HDP1_PEND=%hdp1_end% HDP1EN=0x1
set hide_protect_2=HDP2_PEND=%hdp2_end% HDP2EN=0x1
set boot_write_protect=WRP1A_PSTRT=%wrp1a_start% WRP1A_PEND=%wrp1a_end%
set sec_water_mark=SECWM1_PSTRT=%sec1_start% SECWM1_PEND=%sec1_end% SECWM2_PSTRT=%sec2_start% SECWM2_PEND=%sec2_end%
set boot_address=-ob SECBOOTADD0=%secbootadd0% NSBOOTADD0=%secbootadd0% NSBOOTADD1=%secbootadd0%
:: lock boot protection when rdp level >= 1
set boot_lock=
if %rdp_lev% GEQ 1 (
  set boot_lock=BOOT_LOCK=1
)

:: =============================================== Configure Option Bytes ==================================================================
set "action=Set TZEN = 1"
echo %action%
:: Trust zone enabled is mandatory in order to execute OEM-iRoT
call :log_and_run %stm32programmercli% %connect_no_reset% -ob TZEN=1
IF !errorlevel! NEQ 0 goto :error

set "action=Remove hdp protection"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% %remove_hdp_protection%
IF !errorlevel! NEQ 0 goto :error

set "action=Remove Protection and erase All"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% %remove_bank1_protect%
IF !errorlevel! NEQ 0 goto :error
call :log_and_run %stm32programmercli% %connect_no_reset% %remove_bank2_protect% %erase_all%
IF !errorlevel! NEQ 0 goto :error

set "action=Remove Boot lock"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% %remove_boot_lock%
IF !errorlevel! NEQ 0 goto :error

set "action=Set boot address @%secbootadd0%"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% %boot_address%
IF !errorlevel! NEQ 0 goto :error

:: =============================================== Download images =========================================================================
echo "Application images programming in download slots"

IF  "%app_image_number%" == "2" (
set "action=Write Appli Secure"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% -d %appli_dir%\Binary\%s_code_image% %slot0% -v --skipErase
IF !errorlevel! NEQ 0 goto :error
echo "TZ Appli Secure Written"
set "action=Write Appli NonSecure"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% -d %appli_dir%\Binary\%ns_code_image% %slot1% -v --skipErase
IF !errorlevel! NEQ 0 goto :error
echo "TZ Appli NonSecure Written"
)

IF  "%app_image_number%" == "1" (
IF  "%app_full_secure%" == "1" (
set "action=Write Appli Full Secure"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% -d %appli_dir%\Binary\%s_code_image% %slot0% -v --skipErase
IF !errorlevel! NEQ 0 goto :error
echo "Appli Full Secure Written"
)
)

IF  "%s_data_image_number%" == "1" (
set "action=Write Secure Data"
echo %action%
IF not exist %rot_provisioning_path%\%bootpath%\Binary\%s_data_image% (
@echo [31mError: %s_data_image% does not exist! use TPC to generate it[0m
goto :error
)

call :log_and_run %stm32programmercli% %connect_no_reset% -d %rot_provisioning_path%\%bootpath%\Binary\%s_data_image% %slot4% -v --skipErase
IF !errorlevel! NEQ 0 goto :error
)

IF  "%ns_data_image_number%" == "1" (
set "action=Write non Secure Data"
echo %action%
IF not exist %rot_provisioning_path%\%bootpath%\Binary\%ns_data_image% (
@echo [31mError: %ns_data_image% does not exist! use TPC to generate it[0m
goto :error
)

call :log_and_run %stm32programmercli% %connect_no_reset% -d %rot_provisioning_path%\%bootpath%\Binary\%ns_data_image% %slot5% -v --skipErase
IF !errorlevel! NEQ 0 goto :error
)

set "action=Write Binary Keys"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% -d %rot_provisioning_path%\%bootpath%\Binary\OEMiRoT_Keys.bin %keyaddress% -v --skipErase
IF !errorlevel! NEQ 0 goto :error
echo "Binary Keys Written"

set "action=Write OEMiROT_Boot"
echo %action%
call :log_and_run %stm32programmercli% %connect_no_reset% -d %boot_dir%\Binary\OEMiROT_Boot.bin %bootaddress% -v --skipErase
IF !errorlevel! NEQ 0 goto :error
echo "OEMiROT_Boot Written"

:: ======================================================= Extra board protections =========================================================
set "action=Configure Option Bytes"
echo %action%
echo "Configure Secure option Bytes: Write Protection, Hide Protection"
call :log_and_run %stm32programmercli% %connect_reset% -ob %boot_write_protect% %hide_protect_1% %wrp_protect%
IF !errorlevel! NEQ 0 goto :error

:retry_sec_water_mark
set "action=Do HW reset"
echo %action%
call :log_and_run %stm32programmercli% %connect_hardware_reset%
IF !errorlevel! NEQ 0 goto :error

set "action=Set sec watermark"
echo %action%
echo "Configure Secure option Bytes: sec watermark"
call :log_and_run %stm32programmercli% %connect_no_reset% -ob %sec_water_mark%
IF !errorlevel! NEQ 0 (
echo Waiting for 5 seconds...
timeout /t 5 /nobreak >nul

goto :retry_sec_water_mark
)

if %rdp_lev% GEQ 1 (
  set "action=Configure Secure option Bytes: boot lock"
  echo %action%
  echo "Configure Secure option Bytes: Write Protection, Hide Protection and boot lock"
  call :log_and_run %stm32programmercli% %connect_reset% -ob %boot_lock%
  IF !errorlevel! NEQ 0 goto :error
)

echo Programming success
IF [%1] NEQ [AUTO] cmd /k
exit 0

:error
echo      Error when trying to "%action%" >CON
echo      Programming aborted >CON
echo.
IF [%1] NEQ [AUTO] cmd /k
exit 1

:: Command to log (batch compatible)
:log_and_run
:: Usage: call :log_and_run <command>
echo %*
:: Log the command as a single string
echo %* >> %command_log%
:: Run the command
call %*
goto :eof
