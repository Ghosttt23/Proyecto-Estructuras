@echo off
rem ==========================================================================
rem  ejecutar_pruebas.bat
rem  Compila y ejecuta las 4 pruebas automaticas (estructuras, validador,
rem  modelo y grafo). Los .exe quedan en la carpeta pruebas\bin.
rem ==========================================================================
cd /d "%~dp0.."
if not exist pruebas\bin mkdir pruebas\bin

g++ -std=c++11 -Iinclude pruebas/pruebaEstructuras.cpp -o pruebas/bin/pruebaEstructuras.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaValidador.cpp src/servicios/Validador.cpp src/modelo/Hora.cpp -o pruebas/bin/pruebaValidador.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaModelo.cpp src/modelo/Hora.cpp src/modelo/BloqueHorario.cpp src/modelo/Docente.cpp src/modelo/Asistencia.cpp src/servicios/Validador.cpp -o pruebas/bin/pruebaModelo.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaGrafo.cpp src/estructuras/GrafoCampus.cpp src/servicios/Validador.cpp src/modelo/Hora.cpp -o pruebas/bin/pruebaGrafo.exe || goto error

pruebas\bin\pruebaEstructuras.exe
pruebas\bin\pruebaValidador.exe
pruebas\bin\pruebaModelo.exe
pruebas\bin\pruebaGrafo.exe
pause
exit /b 0

:error
echo Hubo un error al compilar las pruebas.
pause
exit /b 1
