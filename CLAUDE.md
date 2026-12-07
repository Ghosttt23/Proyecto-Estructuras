# Proyecto: Sistema de Registro de Profesores - ESPE

Proyecto de **Estructura de Datos** (ESPE, Ingeniería en Software) en **C++**, hecho en VS Code con g++ (MSYS2) en Windows.
Grupo: Martin Paz y Josué Erazo. Repositorio: https://github.com/Ghosttt23/Proyecto-Estructuras

Registra la asistencia (entrada y salida) de los profesores en las franjas horarias de la ESPE.

## Requisitos del curso (obligatorios)
1. Listas simples
2. Getters y setters
3. Listas doblemente enlazadas
4. Sobrecarga de operadores y funciones sobrecargadas
Además el docente valora mucho **punteros y memoria dinámica**.

## Reglas del sistema
- 7 franjas de 2 horas: 1) 07-09, 2) 09-11, 3) 11-13, 4) 13-15, 5) 15-17, 6) 17-19, 7) 19-21.
- Un profesor puede tener **varias clases, pero en franjas distintas** (máximo 7). Cada clase tiene su **materia** y su **aula**.
- **Dos profesores no pueden usar la misma aula en la misma franja.**
- **Entrada**: desde el inicio de la franja hasta 10 minutos después (07:00–07:10).
- **Salida**: desde 10 minutos antes del fin hasta el fin (08:50–09:00).
- No se marca salida sin entrada, ni dos veces la misma entrada/salida el mismo día.
- La **fecha** se toma sola del reloj (`Validacion::fechaHoy()`): solo se registra asistencia con la fecha de hoy. Solo lunes a viernes.
- La **hora** se escribe o, con Enter vacío, se toma la hora actual (`Hora::horaActual()`).
- Cédula ecuatoriana válida (10 dígitos, provincia 01–24 o 30, tercer dígito < 6, dígito verificador módulo 10) y no repetida.
- Al eliminar un profesor, su historial de registros **se conserva** (a propósito).

## Convenciones de código (respetarlas siempre)
- **Nunca usar corchetes para indexar** (`a[i]`, `*(p[i])`): usar aritmética de punteros `*(franjas + i)` o `(franjas + i)->metodo()`, y `texto.at(i)` en strings. Solo se permiten `new Tipo[n]` y `delete[]`.
- Memoria dinámica con `new`/`delete` (nunca `malloc`/`free`, porque las clases tienen `string`).
- Constructores: preferir **asignaciones en el cuerpo** (`dato = d;`) en lugar de lista de inicialización. (Pendiente: `NodoDoble` y `NodoSimple` todavía usan `: dato(p)`.)
- Lectura de teclado siempre con `getline` a través de `Validacion::leerXxx()`, que vuelve a pedir el dato si está mal (el docente quiere validar después del Enter, no con getch). Nunca `cin >>`.
- Todos los archivos llevan el encabezado de PowerDesigner (Module / Author / Modified / Purpose) y bloques `// Name: / Purpose: / Parameters: / Return:` sobre cada función. Guardas estilo `#if !defined(__SistemaRegistro_Clase_h)`.
- Comentarios en español, explicando qué hace cada parte (el alumno debe poder defenderlo).
- No regenerar el código desde PowerDesigner encima del existente (borraría la lógica); el modelo solo se actualiza para que coincida.

## Estructura (12 clases)
```
include/  .h        src/  .cpp + main.cpp        pruebas/  pruebas + datos_demo.txt        docs/  .oom + Diagrama_Clases.png
```
| Grupo | Clases | Responsabilidad |
|---|---|---|
| Interfaz | `Menu` | Habla con el usuario; solo `iniciar()` es público |
| Control | `SistemaRegistro` | Aplica las reglas; dueño de las dos listas; deja el resultado en `mensaje` (no imprime) |
| Estructuras | `ListaDoble`/`NodoDoble` | Profesores (mostrar adelante y atrás, eliminar, `buscarPorAula`) |
| | `ListaSimple`/`NodoSimple` | Historial de registros (sin eliminar) |
| Entidades | `Profesor` | Cédula, nombre, apellido y arreglo dinámico `Franja* franjas` (crece con `crecer()`; tiene destructor, constructor copia y `operator=`) |
| | `Franja` | Una clase: número, materia, aula, inicio y fin (horas calculadas del número; sin `setInicio/setFin`); `puedeEntrar()` / `puedeSalir()` |
| | `Registro` | Fecha, cédula, franja, hora de entrada y salida |
| | `Hora` | `int horas, minutos`; 3 constructores; operadores `+ - < > <= >= == <<` |
| Apoyo (static) | `Validacion` | Formato de datos y lectura con reintento |
| | `Archivo` | Guarda/carga `profesores.txt` y `registros.txt` |

Relaciones: composición entre capas (Menu→SistemaRegistro→listas→nodos→Profesor/Registro→Franja→Hora); dependencias "usa" hacia `Validacion` (Menu, Profesor, Franja, Archivo) y de SistemaRegistro hacia `Archivo`.
Las listas bloquean la copia (`= delete`); los getters de SistemaRegistro devuelven `ListaDoble&` / `ListaSimple&`.

## Archivos de datos
- `profesores.txt`: `cedula;nombre;apellido;numClases` y debajo una línea por clase `numFranja;materia;aula`
- `registros.txt`: `fecha;cedula;numFranja;horaEntrada;horaSalida` (`--:--` si no salió)
Se cargan al iniciar (revalidando todo, ignorando líneas dañadas) y se guardan después de cada opción que cambia datos. No subirlos a GitHub.

## Compilar y ejecutar (desde la carpeta principal, NO desde src)
```
g++ -Iinclude src/main.cpp src/Menu.cpp src/SistemaRegistro.cpp src/ListaDoble.cpp src/NodoDoble.cpp src/ListaSimple.cpp src/NodoSimple.cpp src/Registro.cpp src/Profesor.cpp src/Franja.cpp src/Hora.cpp src/Validacion.cpp src/Archivo.cpp -o sistema
.\sistema.exe
```
O doble clic en `compilar.bat`. No usar el botón de Code Runner (compila un solo archivo y deja la terminal en `src`).
Demo automática (borrar antes los .txt de datos): `Get-Content pruebas\datos_demo.txt | .\sistema.exe` — funciona solo de lunes a viernes porque usa la fecha real.

## Estado
- Código completo, probado (sin fugas de memoria) y subido a GitHub.
- Modelo de PowerDesigner (`docs/RegistroProfesorProyecto_Erazo_Paz.oom`): verificar que incluya lo último: aula en `Franja` (`aula`, `getAula`, `setAula`, constructor de 3 parámetros), `aula` en el constructor de `Profesor` y en `agregarFranja`, `esAula`/`leerAula`/`fechaHoy`/`leerHoraOActual` en `Validacion`, `horaActual` en `Hora`, `buscarPorAula` en `ListaDoble`, `aula` en `SistemaRegistro::agregarClase`.
