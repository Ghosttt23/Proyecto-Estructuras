@echo off
rem ==========================================================================
rem  ejecutar_pruebas.bat
rem  Compila y ejecuta las 5 pruebas automaticas (estructuras, validador,
rem  modelo, grafo y calendario laboral). Los .exe quedan en la carpeta pruebas\bin.
rem  CAL son los .cpp que necesita el Validador (fechas y feriados).
rem ==========================================================================
cd /d "%~dp0.."
if not exist pruebas\bin mkdir pruebas\bin
set CAL=src/servicios/Validador.cpp src/servicios/CalendarioLaboral.cpp src/modelo/Hora.cpp src/modelo/Fecha.cpp src/modelo/Feriado.cpp src/modelo/FechaGenerada.cpp

g++ -std=c++11 -Iinclude pruebas/pruebaEstructuras.cpp -o pruebas/bin/pruebaEstructuras.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaValidador.cpp %CAL% -o pruebas/bin/pruebaValidador.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaModelo.cpp src/modelo/Hora.cpp src/modelo/BloqueHorario.cpp src/modelo/Docente.cpp src/modelo/Asistencia.cpp %CAL% -o pruebas/bin/pruebaModelo.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaGrafo.cpp src/algoritmos/Grafo.cpp src/modelo/Camino.cpp %CAL% -o pruebas/bin/pruebaGrafo.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaCalendario.cpp %CAL% -o pruebas/bin/pruebaCalendario.exe || goto error

pruebas\bin\pruebaEstructuras.exe
pruebas\bin\pruebaValidador.exe
pruebas\bin\pruebaModelo.exe
pruebas\bin\pruebaGrafo.exe
pruebas\bin\pruebaCalendario.exe
pause
exit /b 0

:error
echo Hubo un error al compilar las pruebas.
pause
exit /b 1
