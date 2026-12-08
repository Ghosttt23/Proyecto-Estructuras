# Control de Asistencia Docente — ESPE

Proyecto de **Estructura de Datos** (C++). Registra los docentes, sus clases por bloque horario y su asistencia (entrada / salida).
Permite buscar qué docentes tienen clase a una hora (por ejemplo, las 07:00) con **búsqueda binaria**, usa **tablas hash** para búsquedas inmediatas y modela el campus como un **grafo** para calcular, con **Dijkstra**, la ruta más corta desde un punto referencial hasta cualquier aula.

## Reglas del sistema

| Regla | Dónde se valida |
|---|---|
| 7 bloques de 2 horas: 07-09, 09-11, 11-13, 13-15, 15-17, 17-19, 19-21 | `BloqueHorario` |
| Cédula ecuatoriana real (provincia, tercer dígito y dígito verificador), sin repetirse | `Validador::esCedula`, hash de docentes |
| Un docente no dicta dos clases en el mismo bloque | `Docente::asignarClase` |
| Dos docentes no usan la misma aula en el mismo bloque | hash `bloque\|AULA -> cédula` |
| El aula debe existir en el mapa del campus | `GestorAsistencia::validarNuevaClase` |
| Un docente debe tener al menos una clase (al registrarlo y al retirar clases) | `MenuPrincipal`, `GestorAsistencia::retirarClase` |
| Asistencia solo con la fecha de **hoy**, de lunes a viernes, y nunca con una hora futura | `GestorAsistencia::marcarEntrada/Salida` |
| Entrada: desde el inicio hasta 10 min después (07:00–07:10) | `BloqueHorario::permiteEntrada` |
| Salida: desde 10 min antes del fin hasta el fin (08:50–09:00) | `BloqueHorario::permiteSalida` |
| No hay salida sin entrada; no se repiten entradas ni salidas | hash `cédula\|fecha\|bloque` |
| Al eliminar un docente se liberan sus aulas y se borran sus asistencias | `GestorAsistencia::eliminarDocente` |
| Los archivos se vuelven a validar al cargarlos; líneas dañadas o repetidas se ignoran y se avisa cuántas | `Persistencia` + `restaurar*` |

Los mensajes de rechazo explican el motivo (por ejemplo: *"llegó tarde, la entrada del bloque 1 se cerró a las 07:10"*).

## Temas del sílabo aplicados

| Tema (sílabo) | Dónde |
|---|---|
| 1.1 TDA y **plantillas** (clases genéricas) | `ListaDoble<T>`, `Pila<T>`, `TablaHash<V>`, `Ordenamiento`, `Busqueda` |
| 1.1 Sobrecarga de operadores y funciones | `Hora` (`+ - < > <= >= == != <<`), `BloqueHorario`, `Docente` (`== < = <<`), constructores sobrecargados, `asignarClase` |
| 1.1 Memoria dinámica | Nodos con `new/delete`; arreglo dinámico de clases en `Docente` (regla de tres); arreglos del grafo y de los reportes |
| 1.2 **Recursividad** | `QuickSort`, `binariaRecursiva`, `ListaDoble::contarRecursivo` |
| 1.3 **Listas** | `ListaDoble<T>`: docentes (se recorren inicio→fin y fin→inicio) e historial de asistencias |
| 1.4 **Pilas** | `Pila<T>`: reconstruye la ruta de Dijkstra en orden |
| 2.1 **Ordenamiento** | `QuickSort` (antes de la búsqueda binaria) y `ShellSort` (docentes por apellido) |
| 2.3 Búsqueda **secuencial**, **binaria** y **hash** | secuencial en la lista, binaria en los reportes por hora, hash para cédulas / aulas / asistencias / lugares. La opción "Buscar docente" compara cuántas comparaciones hace cada una |
| 2.5 **Grafos** y **Dijkstra** | `GrafoCampus`: lista de adyacencia con pesos (metros), ruta más corta desde el punto referencial |

### Búsqueda binaria: "¿quién tiene clase a las 7 de la mañana?"

Menú **3 → 1**. Se arma un arreglo con todas las clases, se ordena por hora de inicio con QuickSort, y la búsqueda binaria encuentra los **dos límites** del grupo (primera posición con esa hora y la primera posición después). Todo lo que queda entre ellos son los docentes de ese bloque. Cualquier hora dentro del bloque sirve (07:30 → bloque 1).

Menú **3 → 2** hace lo mismo con las **asistencias registradas** (opcionalmente de una fecha) y usa una tabla hash para contar cuántas veces asistió cada docente sin repetirlo.

### Grafo del campus

Menú **4**. La primera vez se crea un mapa de ejemplo (ENTRADA, BIBLIOTECA, CAFETERIA, aulas A/B/C y laboratorios). Se pueden agregar lugares y pasillos, cambiar el **punto referencial** y pedir:
- distancias desde el punto referencial a todos los lugares,
- la ruta más corta entre dos lugares,
- la ruta hasta el aula donde un docente dicta en un bloque.

## Estructura del proyecto

```
include/
  modelo/        Hora, BloqueHorario, Docente, Asistencia
  estructuras/   ListaDoble<T>, Pila<T>, TablaHash<V>, GrafoCampus
  algoritmos/    Ordenamiento (QuickSort, ShellSort), Busqueda (binaria)
  servicios/     Validador, GestorAsistencia (reglas), Persistencia (archivos)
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

## Compilar y ejecutar

Doble clic en `compilar.bat`, o desde la carpeta del proyecto:

```
g++ -std=c++11 -Iinclude src/main.cpp src/interfaz/MenuPrincipal.cpp src/servicios/GestorAsistencia.cpp src/servicios/Persistencia.cpp src/servicios/Validador.cpp src/estructuras/GrafoCampus.cpp src/modelo/Hora.cpp src/modelo/BloqueHorario.cpp src/modelo/Docente.cpp src/modelo/Asistencia.cpp -o sistema.exe
.\sistema.exe
```

### Pruebas automáticas

Doble clic en `pruebas\ejecutar_pruebas.bat`. Prueba las estructuras genéricas, el validador, el modelo y el grafo (Dijkstra).

### Demostración

`pruebas\datos_demo.txt` recorre todo el sistema con datos correctos e incorrectos. Debe empezar sin datos, así que ejecútala en una carpeta sin `docentes.txt`, `asistencias.txt` ni `campus.txt`:

```
.\sistema.exe < pruebas\datos_demo.txt
```

## Datos para probar

- Cédulas válidas: `1710034065`, `0912345675`, `1104680135`
- Cédula inválida: `1234567890`
