# Control de Asistencia Docente — ESPE

Proyecto de **Estructura de Datos** (C++). Registra los docentes, sus clases por bloque horario y su asistencia (entrada / salida), solo en días laborables según el calendario de Ecuador (sin fines de semana ni feriados nacionales).
Permite buscar qué docentes tienen clase a una hora (por ejemplo, las 07:00) con **búsqueda binaria**, usa **funciones de hash** para buscar por clave y modela el campus como un **grafo** para calcular, con **Dijkstra**, la ruta más corta desde un punto referencial hasta cualquier aula.

## Reglas del sistema

| Regla | Dónde se valida |
|---|---|
| 7 bloques de 2 horas: 07-09, 09-11, 11-13, 13-15, 15-17, 17-19, 19-21 | `BloqueHorario` |
| Cédula ecuatoriana real (provincia, tercer dígito y dígito verificador), sin repetirse | `Validador::esCedula`, hash de docentes |
| Un docente no dicta dos clases en el mismo bloque | `Docente::asignarClase` |
| Dos docentes no usan la misma aula en el mismo bloque | hash `bloque\|AULA -> cédula` |
| El aula debe existir en el mapa del campus | `GestorAsistencia::validarNuevaClase` |
| Un docente debe tener al menos una clase (al registrarlo y al retirar clases) | `MenuPrincipal`, `GestorAsistencia::retirarClase` |
| Asistencia solo con la fecha de **hoy**, en un día laborable, y nunca con una hora futura | `GestorAsistencia::marcarEntrada/Salida` |
| Día laborable = de lunes a viernes y que no sea feriado nacional ni feriado extra; si no lo es, se indica el motivo y el próximo día laborable | `CalendarioLaboral::esLaborable`, `Validador::esDiaLaborable` |
| Feriados que no se trasladan: 1 de enero, Carnaval (lunes y martes, 48 y 47 días antes de Pascua), Viernes Santo (2 días antes de Pascua), 25 de diciembre | `CalendarioLaboral::feriadosDelAnio` |
| Domingo de Pascua con el algoritmo de Gauss / Meeus | `CalendarioLaboral::domingoDePascua` |
| Traslado (Ley 2016) de 1 may, 24 may, 10 ago, 9 oct, 2 y 3 nov: sábado → viernes anterior, domingo → lunes siguiente, martes → lunes anterior, miércoles o jueves → viernes de esa semana, lunes o viernes no se mueve | `CalendarioLaboral::trasladar` |
| Difuntos se traslada con la regla y la Independencia de Cuenca es el día siguiente al Difuntos ya trasladado | `CalendarioLaboral::feriadosDelAnio` |
| Feriados extra (decretos o locales) en `feriados_extra.txt`, opcional | `CalendarioLaboral::cargarFeriadosExtra` |
| Fechas de un día fijo del mes: siempre hacia adelante al siguiente laborable; día inexistente → día 1 del mes siguiente; cada mes vuelve al día fijo; máximo 10 años | `CalendarioLaboral::generarFechasDiaFijo` |
| Entrada: desde el inicio hasta 10 min después (07:00–07:10) | `BloqueHorario::permiteEntrada` |
| Salida: desde 10 min antes del fin hasta el fin (08:50–09:00) | `BloqueHorario::permiteSalida` |
| No hay salida sin entrada; no se repiten entradas ni salidas | hash `cédula\|fecha\|bloque` |
| Al eliminar un docente se liberan sus aulas y se borran sus asistencias | `GestorAsistencia::eliminarDocente` |
| Los archivos se vuelven a validar al cargarlos; líneas dañadas o repetidas (y asistencias de días no laborables) se ignoran y se avisa cuántas | `Persistencia` + `restaurar*`, `CalendarioLaboral::cargarFeriadosExtra` |

Los mensajes de rechazo explican el motivo (por ejemplo: *"llegó tarde, la entrada del bloque 1 se cerró a las 07:10"*).

## Temas del sílabo aplicados

| Tema (sílabo) | Dónde |
|---|---|
| 1.1 TDA y **plantillas** | Clases genéricas `ListaDoble<T>` y `Pila<T>`; funciones plantilla de hash, árbol, ordenamiento y búsqueda |
| 1.1 Sobrecarga de operadores y funciones | `Hora` (`+ - < > <= >= == != <<`), `Fecha` (`++ -- + - == != < <= > >= <<`), `Feriado` (`<<`), `BloqueHorario`, `Docente` (`== < = <<`), constructores sobrecargados, `asignarClase` |
| 1.1 Memoria dinámica | Nodos con `new/delete`; arreglo dinámico de clases en `Docente` (regla de tres); tablas hash (`new string[tam]`), matriz de adyacencia `int**`, nodos del árbol y arreglos de los reportes |
| 1.2 **Recursividad** | `QuickSort`, `binariaRecursiva`, `ListaDoble::contarRecursivo`, `construirArbol` / `buscarEnArbol` / `liberarArbol`, dibujo del árbol de rutas |
| 1.3 **Árboles** | Funciones de `Arbol.h`: árbol binario de búsqueda **solo para buscar** docentes por apellido. No hay insertar ni eliminar: los datos ya están en la lista, así que se pasan a un arreglo, se ordenan (ShellSort) y el árbol se construye recursivamente tomando el del medio como raíz (queda balanceado). Además, el **árbol de rutas más cortas** que genera Dijkstra (`dibujarArbolDeRutas`) |
| 1.3 **Listas** | `ListaDoble<T>`: docentes (se recorren inicio→fin y fin→inicio) e historial de asistencias |
| 1.4 **Pilas** | `Pila<T>`: reconstruye la ruta de Dijkstra en orden |
| 2.1 **Ordenamiento** | `QuickSort` (antes de la búsqueda binaria y para ordenar los feriados del año) y `ShellSort` (docentes por apellido) |
| 2.3 Búsqueda **secuencial**, **binaria** y **hash** | secuencial en la lista (también en la lista de feriados), binaria en los reportes por hora, funciones de hash (`Hash.h`) para cédulas / aulas / asistencias / feriados extra |
| 2.5 **Grafos** y **Dijkstra** | Funciones de `Grafo.h`: los lugares y pasillos están en listas; se pasan a una matriz de adyacencia con pesos (metros) y Dijkstra da la ruta más corta desde el punto referencial |

### Búsqueda binaria: "¿quién tiene clase a las 7 de la mañana?"

Menú **3 → 1**. Se arma un arreglo con todas las clases, se ordena por hora de inicio con QuickSort, y la búsqueda binaria encuentra los **dos límites** del grupo (primera posición con esa hora y la primera posición después). Todo lo que queda entre ellos son los docentes de ese bloque. Cualquier hora dentro del bloque sirve (07:30 → bloque 1).

Menú **3 → 2** hace lo mismo con las **asistencias registradas** (opcionalmente de una fecha) y usa un hash para contar cuántas veces asistió cada docente sin repetirlo.

### Calendario laboral

Menú **5**. Permite:
- ver los feriados de un año (con el Domingo de Pascua y cuáles se trasladaron y desde qué día),
- consultar si una fecha es laborable y, si no, cuál es el siguiente día laborable,
- listar los días laborables entre dos fechas (máximo 366 días; la final no puede ser anterior a la inicial),
- generar las fechas de un **día fijo del mes** (el día de la fecha inicial, por ejemplo todos los 30) hasta una fecha final (máximo 10 años). Si el día no es laborable se corre **hacia adelante** al siguiente laborable; si el mes no tiene ese día (30 de febrero) pasa al día 1 del mes siguiente. Cada mes vuelve a empezar desde el día fijo, así que un mes puede quedar sin fecha y otro con dos. Las fechas se guardan en una `ListaDoble<FechaGenerada>` y se muestran con la fecha programada, la real, los días corridos y el motivo; al final se listan los meses con 0 o 2 fechas (contados con un hash `AAAA-MM -> cantidad`).

Al marcar asistencia en un día no laborable el sistema explica el motivo, por ejemplo:
*"Hoy es feriado (Batalla de Pichincha): no se puede registrar asistencia. El proximo dia laborable es el martes 2026-05-26."*

### Hash, árbol y grafo: funciones, no clases

Los datos se guardan en las listas (`ListaDoble`). El hash, el árbol y el grafo son **funciones** (en `include/algoritmos/`) que reciben la lista, arman lo que necesitan con memoria dinámica, buscan y lo liberan:

- **Hash** (`Hash.h`): `funcionHash`, `crearHash`, `insertarHash`, `buscarHash`, `liberarHash`, `mostrarHash`. La tabla son dos arreglos dinámicos (claves y valores) de `2n+1` casillas; si hay colisión se prueba la casilla siguiente (sondeo lineal). Se usa para buscar un docente por cédula, saber si un aula está ocupada en un bloque, evitar asistencias repetidas y buscar feriados extra.
- **Árbol** (`Arbol.h`): `construirArbol`, `buscarEnArbol`, `liberarArbol` (todas recursivas) y un `struct NodoArbol`.
- **Grafo** (`Grafo.h`): los lugares están en `ListaDoble<string>` y los pasillos en `ListaDoble<Camino>`; `armarMatriz` los pasa a una matriz de adyacencia `int**` y `dijkstra` calcula las rutas.

### Árboles

El árbol binario de búsqueda se usa **solo para buscar**. Los docentes se registran y eliminan en la lista; cuando se necesita el árbol, se arma desde la lista: los punteros a los docentes pasan a un arreglo, se ordenan por apellido y el del medio queda como raíz, recursivamente, así que el árbol sale balanceado. Al terminar se libera.

Menú **3 → 4** busca un docente por apellido bajando por el árbol de forma recursiva (izquierda si es menor, derecha si es mayor).

Menú **4 → 8** dibuja el **árbol de rutas más cortas**: Dijkstra guarda en `previo` desde qué lugar se llega a cada uno; uniendo cada lugar con su `previo` se forma un árbol cuya raíz es el punto referencial.

### Grafo del campus

Menú **4**. La primera vez se crea un mapa de ejemplo (ENTRADA, BIBLIOTECA, CAFETERIA, aulas A/B/C y laboratorios). Se pueden agregar lugares y pasillos, cambiar el **punto referencial** y pedir:
- distancias desde el punto referencial a todos los lugares,
- la ruta más corta entre dos lugares,
- la ruta hasta el aula donde un docente dicta en un bloque.

## Estructura del proyecto

```
include/
  modelo/        Hora, Fecha, Feriado, FechaGenerada, BloqueHorario, Docente, Asistencia, Camino
  estructuras/   ListaDoble<T>, Pila<T>  (las unicas clases de estructuras)
  algoritmos/    funciones: Hash, Arbol, Grafo (Dijkstra), Ordenamiento (QuickSort, ShellSort), Busqueda (binaria)
  servicios/     Validador, GestorAsistencia (reglas), Persistencia (archivos), CalendarioLaboral (feriados)
  interfaz/      MenuPrincipal (consola)
src/             los .cpp, con la misma organización, y main.cpp
pruebas/         pruebas automáticas y datos de demostración
docs/            diagrama de clases
```

## Archivos de datos

Se crean en la carpeta desde donde se ejecuta el programa y se guardan después de cada cambio:

| Archivo | Formato |
|---|---|
| `docentes.txt` | `D;cedula;nombre;apellido` y debajo `C;bloque;materia;aula` por cada clase |
| `asistencias.txt` | `fecha;cedula;bloque;entrada;salida` (`--:--` si aún no sale) |
| `campus.txt` | `L;LUGAR`, `P;LUGAR1;LUGAR2;metros`, `R;PUNTO_REFERENCIAL` |
| `feriados_extra.txt` (opcional, se escribe a mano y solo se lee) | `AAAA-MM-DD;Nombre`, por ejemplo `2026-12-24;Nochebuena` |

## Compilar y ejecutar

Doble clic en `compilar.bat`, o desde la carpeta del proyecto:

```
g++ -std=c++11 -Iinclude src/main.cpp src/interfaz/MenuPrincipal.cpp src/servicios/GestorAsistencia.cpp src/servicios/Persistencia.cpp src/servicios/Validador.cpp src/servicios/CalendarioLaboral.cpp src/algoritmos/Grafo.cpp src/modelo/Hora.cpp src/modelo/Fecha.cpp src/modelo/Feriado.cpp src/modelo/FechaGenerada.cpp src/modelo/BloqueHorario.cpp src/modelo/Docente.cpp src/modelo/Asistencia.cpp src/modelo/Camino.cpp -o sistema.exe
.\sistema.exe
```

### Pruebas automáticas

Doble clic en `pruebas\ejecutar_pruebas.bat`. Prueba la lista y la pila, las funciones de hash, árbol, ordenamiento y búsqueda binaria, el validador, el modelo, las funciones del grafo (matriz y Dijkstra) y el calendario laboral (Pascua, feriados 2026 y 2027, operadores de `Fecha`, siguiente día laborable, fechas de un día fijo del mes).

### Demostración

`pruebas\datos_demo.txt` recorre todo el sistema con datos correctos e incorrectos. Debe empezar sin datos, así que ejecútala en una carpeta sin `docentes.txt`, `asistencias.txt` ni `campus.txt`:

```
.\sistema.exe < pruebas\datos_demo.txt
```

## Datos para probar

- Cédulas válidas: `1710034065`, `0912345675`, `1104680135`
- Cédula inválida: `1234567890`
