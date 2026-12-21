@echo off
rem ==========================================================================
rem  compilar.bat
rem  Compila el sistema y lo ejecuta. Se puede abrir con doble clic.
rem  -lgdi32 es la libreria de dibujo de Windows (la usa Ventana.cpp).
rem  %~dp0 es la carpeta donde esta este archivo (la carpeta del proyecto).
rem ==========================================================================
cd /d "%~dp0"

echo Compilando...
g++ -std=c++11 -Wall -Iinclude ^
    src/main.cpp ^
    src/interfaz/MenuPrincipal.cpp ^
    src/servicios/GestorAsignacion.cpp src/servicios/Persistencia.cpp src/servicios/Validador.cpp ^
    src/servicios/CalendarioLaboral.cpp src/servicios/Ventana.cpp ^
    src/algoritmos/Grafo.cpp ^
    src/modelo/Hora.cpp src/modelo/Fecha.cpp src/modelo/Feriado.cpp ^
    src/modelo/ReglaFeriado.cpp src/modelo/Franja.cpp src/modelo/Persona.cpp src/modelo/Profesor.cpp ^
    src/modelo/Asignatura.cpp src/modelo/Nrc.cpp src/modelo/Movimiento.cpp src/modelo/Asistencia.cpp ^
    src/modelo/Camino.cpp ^
    -o sistema.exe -lgdi32
if errorlevel 1 (
    echo.
    echo Hubo un error al compilar. Revisa los mensajes de arriba.
    pause
    exit /b 1
)

echo Listo. Iniciando el sistema...
echo.
"%~dp0sistema.exe"
pause
