# Proyecto: Control de Asistencia Docente - ESPE

Proyecto de **Estructura de Datos** (ESPE, Ingeniería en Software) en **C++**, hecho en VS Code con g++ (MSYS2) en Windows.
Grupo: Martin Paz y Josué Erazo. Repositorio: https://github.com/Ghosttt23/Proyecto-Estructuras

Registra los docentes, sus clases por bloque horario y su asistencia (entrada y salida). Busca qué docentes tienen clase a una hora con **búsqueda binaria**, usa **tablas hash** y modela el campus como **grafo** (ruta más corta con Dijkstra desde un punto referencial).

> El proyecto se rearmó (dic. 2026) porque el docente observó que los proyectos del curso eran muy parecidos. La versión anterior (Profesor / Franja / Registro / ListaSimple…) quedó en el historial de git.

## Instrucción del alumno
Agregar **comentarios básicos y entendibles** sobre lo que hace cada clase y archivo (.h, .cpp): un encabezado corto que diga "QUÉ ES" y comentarios breves en los métodos. El alumno debe poder defender cada parte.

## Temas del sílabo que se deben ver en el código
1. Plantillas (TDA genéricos), sobrecarga de operadores y funciones, memoria dinámica
2. Recursividad (QuickSort, búsqueda binaria recursiva, conteo recursivo de la lista)
3. Listas doblemente enlazadas, pilas
4. Ordenamiento (QuickSort, ShellSort)
5. Búsqueda secuencial, **binaria** y **hash**
6. **Grafos** y **algoritmo de Dijkstra**
Además, el docente valora mucho **punteros y memoria dinámica**.

## Reglas del sistema
- 7 bloques de 2 horas: 1) 07-09, 2) 09-11, 3) 11-13, 4) 13-15, 5) 15-17, 6) 17-19, 7) 19-21.
- Un docente puede tener **varias clases, pero en bloques distintos** (máximo 7) y **al menos una** (al registrarlo y al retirar clases). Cada clase tiene **materia** y **aula**.
- **Dos docentes no pueden usar la misma aula en el mismo bloque** (tabla hash `bloque|AULA -> cédula`).
- El aula debe **existir en el mapa del campus** (al asignar desde el menú; al cargar archivos no se exige para no perder datos).
- **Entrada**: desde el inicio hasta 10 minutos después (07:00–07:10). **Salida**: desde 10 minutos antes del fin hasta el fin (08:50–09:00).
- No hay salida sin entrada, ni entradas/salidas repetidas (tabla hash `cédula|fecha|bloque`).
- La **fecha** es siempre la de hoy (`Validador::fechaHoy()`), solo de lunes a viernes. La **hora** se escribe o, con Enter, se toma del reloj; **nunca puede ser una hora futura**.
- Cédula ecuatoriana válida (10 dígitos, provincia 01–24 o 30, tercer dígito < 6, dígito verificador módulo 10) y no repetida.
- Al eliminar un docente se **liberan sus aulas y se borran sus asistencias**.
- Los mensajes de rechazo explican el motivo (ej. "llegó tarde, la entrada se cerró a las 07:10").

## Convenciones de código (respetarlas siempre)
- **Nunca usar corchetes para indexar** (`a[i]`): usar aritmética de punteros `*(arr + i)`, `(arr + i)->metodo()` y `texto.at(i)` en strings. Tampoco declarar arreglos con corchetes (`int a[] = {...}`): usar `new Tipo[n]` y `delete[]`, que son los únicos corchetes permitidos.
- Memoria dinámica con `new`/`delete` (nunca `malloc`/`free`).
- Constructores: **asignaciones en el cuerpo** (`dato = d;`), nunca lista de inicialización (`: dato(d)`).
- Lectura de teclado siempre con `getline` a través de `Validador::leerXxx()`, que vuelve a pedir el dato si está mal (validar después del Enter, no con getch). Nunca `cin >>`.
- Encabezado de cada archivo: bloque `// ====` con el nombre del archivo y "QUÉ ES" en palabras simples. Guardas `#ifndef CARPETA_CLASE_H`.
- Comentarios en español, sin tildes dentro del código (evita problemas de codificación en la consola).
- `#include` con la ruta desde `include/`: `#include "modelo/Docente.h"`.
- Las plantillas (`ListaDoble`, `Pila`, `TablaHash`, `Ordenamiento`, `Busqueda`) van completas en su `.h`.
- Las estructuras bloquean la copia (`= delete`); `Docente` cumple la regla de tres (constructor copia, `operator=`, destructor).

## Estructura
```
include/  modelo/ estructuras/ algoritmos/ servicios/ interfaz/     (.h)
src/      modelo/ estructuras/ servicios/ interfaz/ + main.cpp       (.cpp)
pruebas/  4 pruebas automaticas + Comprobar.h + datos_demo.txt + ejecutar_pruebas.bat
docs/     diagrama_clases.md (Mermaid)
```
| Grupo | Clases | Responsabilidad |
|---|---|---|
| Interfaz | `MenuPrincipal` | Submenús (Docentes, Asistencia, Búsquedas y reportes, Mapa); pide datos y muestra `[OK]`/`[X]` + mensaje del gestor |
| Servicios | `GestorAsistencia` | Reglas de negocio; dueño de todas las estructuras; deja el resultado en `mensaje` |
| | `Validador` (static) | Validaciones `esXxx` y lectura con reintento `leerXxx` |
| | `Persistencia` (static) | Guarda/carga los 3 archivos; al cargar revalida todo con los `restaurar*` del gestor |
| Estructuras | `ListaDoble<T>` | Docentes e historial de asistencias (recorre en 2 sentidos, `eliminarSi`, `contarRecursivo`) |
| | `Pila<T>` | Reconstruye la ruta de Dijkstra en orden |
| | `TablaHash<V>` | Encadenamiento + rehash (factor de carga 0.75): cédula→docente, aula ocupada, asistencia, lugar→posición |
| | `GrafoCampus` | Lista de adyacencia con pesos (metros), Dijkstra O(V²), mapa por defecto de 15 lugares |
| Algoritmos | `Ordenamiento` | QuickSort (recursivo) y ShellSort |
| | `Busqueda` | Binaria: `primeraPosicion` / `posicionDespues` (límites del grupo) y `binariaRecursiva` |
| Modelo | `Docente` | Cédula, nombre, apellido y arreglo dinámico `BloqueHorario* clases` (crece con `crecer()`) |
| | `BloqueHorario` | Número, materia, aula; horas calculadas del número; `permiteEntrada()` / `permiteSalida()`; `bloqueQueContiene(hora)` |
| | `Asistencia` | Cédula, fecha, bloque, entrada, salida; `clave()` para el hash |
| | `Hora` | `int horas, minutos`; 3 constructores; operadores `+ - < > <= >= == != <<` |

## Archivos de datos (no subirlos a GitHub)
- `docentes.txt`: `D;cedula;nombre;apellido` y debajo `C;bloque;materia;aula`
- `asistencias.txt`: `fecha;cedula;bloque;entrada;salida` (`--:--` si no salió)
- `campus.txt`: `L;LUGAR`, `P;LUGAR1;LUGAR2;metros`, `R;PUNTO_REFERENCIAL`

Se cargan al iniciar (campus → docentes → asistencias), revalidando todo y avisando cuántas líneas se ignoraron; se guardan después de cada cambio.

## Compilar y ejecutar (desde la carpeta principal, NO desde src)
```
g++ -std=c++11 -Iinclude src/main.cpp src/interfaz/MenuPrincipal.cpp src/servicios/GestorAsistencia.cpp src/servicios/Persistencia.cpp src/servicios/Validador.cpp src/estructuras/GrafoCampus.cpp src/modelo/Hora.cpp src/modelo/BloqueHorario.cpp src/modelo/Docente.cpp src/modelo/Asistencia.cpp -o sistema.exe
.\sistema.exe
```
O doble clic en `compilar.bat`. Pruebas: `pruebas\ejecutar_pruebas.bat`.
Demo (en una carpeta sin los .txt de datos): `Get-Content pruebas\datos_demo.txt | .\sistema.exe`.

## Estado
- Código completo; compila sin advertencias con `-Wall -Wextra`; las 4 pruebas pasan; la demo corre completa.
- Pendiente: si el docente pide el modelo de PowerDesigner, rehacerlo con las clases nuevas (el diagrama actual está en `docs/diagrama_clases.md`).
