# Asignación de NRCs a Docentes — ESPE

Proyecto de **Estructura de Datos** (C++). Las asignaturas se leen de un archivo de texto. El administrador genera los **NRCs** (paralelos) de cada asignatura, cada uno en una de las 7 franjas horarias (puede haber varios en la misma franja). El docente entra con su código, escoge sus NRCs (máximo 3) y cada asignación queda registrada como un **movimiento** con la fecha del sistema. Además, el docente marca su asistencia (entrada / salida) solo en días laborables según el calendario de Ecuador, y el campus se modela como un grafo.

## Modelo

| Clase | Qué guarda |
|---|---|
| `Persona` (base) | cédula, nombre, apellido (validados) |
| `Profesor` (hereda de `Persona`) | código de 4 dígitos (`0001`) y hasta 3 NRCs (arreglo dinámico, regla de tres) |
| `Asignatura` | código (`01`, `02`…), nombre y referencia (el NRC real, ej. `36865`) |
| `Nrc` | código secuencial de 4 dígitos (`0001`, `0002`…), descripción, código de asignatura y franja |
| `Franja` (enum) | 1 = 07-09, 2 = 09-11, 3 = 11-13, 4 = 13-15, 5 = 15-17, 6 = 17-19, 7 = 19-21 |
| `Dias` (enum) | 1 = LMV (lunes, miércoles y viernes), 2 = MJ (martes y jueves). Cada asignatura tiene sus días y sus NRCs los copian |
| `BloqueHorario` | una clase en el horario semanal: día (lunes a viernes), franja, materia, NRC y color |
| `Fecha`, `Hora` | clases propias con operadores sobrecargados |
| `Movimiento` | profesor, NRC, franja, fecha (automática), hora del registro, hora inicio y hora fin (salen de la franja) |
| `Asistencia` | profesor, NRC, fecha, entrada y salida |
| `Camino`, `Feriado`, `ReglaFeriado` | mapa del campus y calendario laboral |

Todo se relaciona **por código**: el NRC guarda el código de la asignatura, y el profesor guarda los códigos de sus NRCs. Al profesor se le asigna el **NRC**, no la asignatura: la materia y la franja se conocen por el NRC.

## Flujo

1. **Asignaturas**: se leen de `asignaturas.txt`. No están en el código: si se agrega una línea al archivo, aparece al volver a correr el programa.
2. **Administrador → Generar NRCs**: elige la asignatura y cuántos NRCs quiere (hasta 20 por vez), y escoge una misma franja para todos o una para cada uno (menú del 1 al 7). Una materia puede tener varios NRCs en la misma franja. Las horas nunca se escriben a mano.
3. **Docente**: entra con su código, ve sus datos y sus NRCs, ve la tabla `NRC | Asignatura | Franja | Libre/Ocupado` y escoge uno. Se registra con la fecha del sistema y la hora actual, o con una hora escrita para simular.

En la asignación solo se asigna y se genera el movimiento: no se edita.

## Validaciones

| Prueba | Mensaje |
|---|---|
| Código del docente | muestra sus datos y sus NRCs (materia y franja) |
| Escoger NRC | se registra con la fecha automática |
| Otro NRC en una franja que ya tiene (mismos días) | *"Ya esta asignado en la franja 1 (07:00 - 09:00) de LMV con el NRC 0001 (Estructura de Datos)."* |
| Misma franja pero otros días (LMV y MJ) | se acepta: no chocan |
| NRC que ya tiene otro profesor | *"NRC ya ocupado por otro profesor (0001 Paz Martin)."* |
| Cuarto NRC | *"Ya tiene el maximo de 3 NRCs."* |
| Franja fuera de 1-7 | el menú solo acepta del 1 al 7 |
| Varios NRCs de la misma asignatura en la misma franja | se permite (son paralelos, ej. 5 NRCs de Estadística de 07-09) |

Otras reglas: la cédula es ecuatoriana real y no se repite. La asistencia es solo de **hoy**, en un día laborable en el que se dicte el NRC (un NRC de MJ no se marca un lunes) y sin hora futura, con 10 minutos de tolerancia: la entrada va desde el inicio de la franja hasta 10 min después, y la salida desde 10 min antes del fin. Al eliminar un profesor, sus NRCs quedan libres. Los archivos se vuelven a validar al cargarlos.

## Estructuras de datos

| Tema | Dónde |
|---|---|
| **Listas** (`ListaDoble<T>`) | asignaturas, NRCs, profesores, movimientos, asistencias, lugares y pasillos. Insertar, buscar, eliminar y mostrar (de inicio a fin y de fin a inicio) |
| **Hash** (`Hash.h`) | `codigo -> profesor`; consultas sobre los **movimientos**: `NRC -> movimiento` (NRC ocupado), `profesor\|dias\|franja -> movimiento` (choque de franja); `asignatura\|franja -> cuántos NRCs`; `profesor\|fecha\|nrc -> asistencia`; feriados extra |
| **Ordenamiento** | QuickSort (NRCs por código y por franja, feriados) y ShellSort (NRCs por asignatura, profesores por apellido) |
| **Búsqueda binaria** | asignatura y NRC por código; NRCs de una franja (límites del grupo) |
| **Grafos** | grafo **asignatura — NRC — profesor** (lista y matriz de adyacencia) y mapa del campus con metros (Dijkstra) |
| **Árbol** | árbol binario de búsqueda para buscar profesores por apellido |
| **Recursividad** | QuickSort, binaria recursiva, árbol, `contarRecursivo` |

Los arreglos dinámicos se recorren con `*(p + i)` y `(*(p + i)).campo`. Los constructores asignan en el cuerpo (`dato = d;`).

## Menú

```
1. Administrador   ver asignaturas, consultar asignatura, generar NRCs, listar NRCs,
                   registrar / listar / eliminar profesores
2. Docente         entrar con el código, ver NRCs, escoger NRC, marcar entrada / salida,
                   mis movimientos, mis asistencias, mi horario semanal (consola + ventana)
3. Consultas       profesor por código, historial de movimientos, NRCs por franja,
                   historial de asistencias, buscar profesor por apellido, grafo de NRCs,
                   horario semanal de un profesor, horario semanal de todos los NRCs
4. Mapa del campus bloques de la ESPE (solo se leen de campus.txt): distancias desde ENTRADA, árbol de rutas, matriz de adyacencia
5. Calendario      ver los feriados de un año, consultar si una fecha es laborable
```

## Archivos de datos

| Archivo | Formato | |
|---|---|---|
| `asignaturas.txt` | `codigo;nombre;referencia;dias` → `06;Estructura de Datos;36865;LMV` (días `LMV` o `MJ`; si falta, LMV) | solo se lee |
| `feriados.txt` | `F;dia;mes;nombre` fija, `T;...` se traslada (ley 2016), `S;...` día siguiente al anterior, `P;dias;nombre` desde Pascua | solo se lee |
| `feriados_extra.txt` (opcional) | `AAAA-MM-DD;Nombre` | solo se lee |
| `campus.txt` | `L;BLOQUE-A`, `P;BLOQUE-A;BLOQUE-C;80` (metros), `R;ENTRADA` (punto de partida). Para agregar un lugar se edita el archivo | solo se lee |
| `nrcs.txt` | `codigo;asignatura;franja;descripcion` | lo escribe el sistema |
| `profesores.txt` | `codigo;cedula;nombre;apellido` | lo escribe el sistema |
| `movimientos.txt` | `profesor;nrc;fecha;hora` | lo escribe el sistema |
| `asistencias.txt` | `fecha;profesor;nrc;entrada;salida` (`--:--` si aún no sale) | lo escribe el sistema |

Los NRCs de cada profesor no se guardan aparte: se reconstruyen con los movimientos al cargar.

## Compilar y ejecutar

Doble clic en `compilar.bat`, o desde la carpeta del proyecto:

```
g++ -std=c++11 -Iinclude src/main.cpp src/interfaz/*.cpp src/servicios/*.cpp src/algoritmos/*.cpp src/modelo/*.cpp -o sistema.exe -lgdi32
.\sistema.exe
```

### Pruebas automáticas

Doble clic en `pruebas\ejecutar_pruebas.bat`. Prueban la lista; el hash, el árbol, el ordenamiento y la búsqueda binaria; el validador; el modelo y **las validaciones del ingeniero** (`pruebaModelo`); el grafo con Dijkstra, y el calendario laboral.

### Demostración

`pruebas\datos_demo.txt` recorre el flujo completo con datos correctos e incorrectos. Ejecútala en una carpeta que solo tenga `asignaturas.txt`, `feriados.txt` y `campus.txt`:

```
.\sistema.exe < pruebas\datos_demo.txt
```

## Datos para probar

- Cédulas válidas: `1710034065`, `0912345675`, `1104680135`
- Cédula inválida: `1234567890`

## Horario semanal

Cada asignatura se dicta **LMV** (lunes, miércoles y viernes) o **MJ** (martes y jueves), según `asignaturas.txt`. Un NRC de LMV en la franja 1 ocupa lunes, miércoles y viernes de 07:00 a 09:00; por eso un profesor sí puede tener, en la misma franja, un NRC de LMV y otro de MJ.

El horario se ve en **Docente → 7** y en **Consultas → 7 / 8**: primero como cuadrícula en la consola y luego en una ventana con un bloque de color por materia (lunes a viernes, una fila por hora).
