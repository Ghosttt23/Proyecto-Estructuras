@echo off
rem ==========================================================================
rem  ejecutar_pruebas.bat
rem  Compila y ejecuta las 5 pruebas automaticas (estructuras, validador,
rem  modelo + validaciones del ingeniero, grafo y calendario laboral).
rem  Los .exe quedan en pruebas\bin. Se corren desde la carpeta del proyecto
rem  porque leen asignaturas.txt y feriados.txt (no escriben ningun archivo).
rem  CAL  = lo que necesita el Validador (fechas y feriados)
rem  TODO = el sistema completo menos main.cpp y el menu
rem ==========================================================================
cd /d "%~dp0.."
if not exist pruebas\bin mkdir pruebas\bin
set CAL=src/servicios/Validador.cpp src/servicios/CalendarioLaboral.cpp src/modelo/Hora.cpp src/modelo/Fecha.cpp src/modelo/Feriado.cpp src/modelo/ReglaFeriado.cpp
set MODELO=src/modelo/Franja.cpp src/modelo/Persona.cpp src/modelo/Profesor.cpp src/modelo/Asignatura.cpp src/modelo/Nrc.cpp src/modelo/Movimiento.cpp src/modelo/Asistencia.cpp src/modelo/Camino.cpp
set TODO=%CAL% %MODELO% src/servicios/GestorAsignacion.cpp src/servicios/Persistencia.cpp src/servicios/Ventana.cpp src/algoritmos/Grafo.cpp

g++ -std=c++11 -Iinclude pruebas/pruebaEstructuras.cpp -o pruebas/bin/pruebaEstructuras.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaValidador.cpp %CAL% -o pruebas/bin/pruebaValidador.exe || goto error
g++ -std=c++11 -Iinclude pruebas/pruebaModelo.cpp %TODO% -o pruebas/bin/pruebaModelo.exe -lgdi32 || goto error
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
