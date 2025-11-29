@echo off
set ESPTOOL=%USERPROFILE%\.platformio\packages\tool-esptoolpy\esptool.py

if not exist "%ESPTOOL%" (
    echo Erro: esptool.py nao encontrado em %ESPTOOL%
    echo Verifique se o PlatformIO esta instalado corretamente.
    pause
    exit /b 1
)

echo Limpando flash...
python "%ESPTOOL%" --chip esp32s3 --port COM7 erase_flash
if errorlevel 1 (
    echo Erro ao limpar flash. Continuando mesmo assim...
)

echo.
echo Compilando...
pio run
if errorlevel 1 (
    echo Erro na compilacao!
    pause
    exit /b 1
)

echo.
echo Corrigindo headers dos binarios para 4MB...
python fix_flash_header.py .pio\build\esp32-s3-devkitc-1\bootloader.bin
if errorlevel 1 (
    echo Erro ao corrigir bootloader!
    pause
    exit /b 1
)

python fix_flash_header.py .pio\build\esp32-s3-devkitc-1\firmware.bin
if errorlevel 1 (
    echo Erro ao corrigir firmware!
    pause
    exit /b 1
)

echo.
echo Fazendo upload...
python "%ESPTOOL%" --chip esp32s3 --port COM7 --baud 460800 --before default_reset --after hard_reset write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB 0x0 .pio\build\esp32-s3-devkitc-1\bootloader.bin 0x8000 .pio\build\esp32-s3-devkitc-1\partitions.bin 0x10000 .pio\build\esp32-s3-devkitc-1\firmware.bin

if errorlevel 1 (
    echo Erro no upload!
    pause
    exit /b 1
)

echo.
echo Upload concluido com sucesso!
echo.
echo Teste o ESP32 executando: pio run -t monitor
pause
