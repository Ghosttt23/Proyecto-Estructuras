# Diagrama de clases

Se puede ver directamente en GitHub o en VS Code (extensión de Mermaid).

**Notación:** `-` privado, `+` público, `$` estático (de clase), `~T~` plantilla con el tipo `T`.
Las cajas con `<<funciones>>` (Hash, Arbol, Grafo, Ordenamiento, Busqueda) **no son clases**: son archivos de funciones sueltas en `include/algoritmos/`, como pidió el ingeniero. Se dibujan para mostrar quién las usa.
Los destructores, los constructores copia bloqueados (`= delete`) y los getters/setters obvios se nombran en la tabla de abajo para no recargar el dibujo.

```mermaid
classDiagram
    direction TB

    %% ============================ INTERFAZ ============================
    class MenuPrincipal {
        -GestorAsistencia gestor
        +iniciar() void
        -menuDocentes() void
        -menuAsistencia() void
        -menuReportes() void
        -menuCampus() void
        -menuCalendario() void
        -registrarDocente() void
        -asignarClase() void
        -retirarClase() void
        -buscarDocente() void
        -eliminarDocente() void
        -marcar(bool esEntrada) void
        -agregarLugar() void
        -conectarLugares() void
        -rutaEntreLugares() void
        -rutaAulaDocente() void
        -cambiarReferencia() void
        -consultarFecha() void
        -listarDiasLaborables() void
        -generarFechasDiaFijo() void
        -saludar() void
        -mostrarResultado(bool ok) void
        -guardar() void
        -pedirCedulaExistente() string
    }

    %% ============================ SERVICIOS ============================
    class GestorAsistencia {
        -ListaDoble~Docente~ docentes
        -ListaDoble~Asistencia~ asistencias
        -ListaDoble~string~ lugares
        -ListaDoble~Camino~ caminos
        -string puntoReferencial
        -string mensaje
        +string ARCHIVO_DOCENTES$
        +string ARCHIVO_ASISTENCIAS$
        +string ARCHIVO_CAMPUS$
        +string ARCHIVO_FERIADOS_EXTRA$
        +registrarDocente(string ced, string nom, string ape) bool
        +asignarClase(string ced, int bloque, string materia, string aula) bool
        +retirarClase(string ced, int bloque) bool
        +eliminarDocente(string ced) bool
        +buscarDocente(string ced) Docente#42;
        +existeDocente(string ced) bool
        +listarDocentes(bool alReves) void
        +listarPorApellido() void
        +buscarPorApellido(string apellido) void
        +mostrarTablaHash() void
        +marcarEntrada(string ced, Hora h) bool
        +marcarSalida(string ced, Hora h) bool
        +mostrarHistorial() void
        +mostrarHistorialDe(string ced) void
        +reporteHorarioPorHora(Hora h) void
        +reporteAsistenciaPorHora(Hora h, string fecha) void
        +mostrarMapa() void
        +cambiarPuntoReferencial(string lugar) bool
        +agregarLugar(string nombre) bool
        +conectarLugares(string a, string b, int metros) bool
        +mostrarRuta(string origen, string destino) bool
        +mostrarDistanciasDesdeReferencia() bool
        +mostrarArbolDeRutas() bool
        +rutaAlAulaDeDocente(string ced, int bloque) bool
        +restaurarDocente(string ced, string nom, string ape) bool
        +restaurarClase(string ced, int bloque, string materia, string aula) bool
        +restaurarAsistencia(string fecha, string ced, int bloque, string entrada, string salida) bool
        +guardarTodo() bool
        +cargarTodo() void
        -validarNuevaClase(Docente* d, int bloque, string materia, string aula, bool exigirMapa) bool
        -hoyEsLaborable(string hoy) bool
        -ocupanteDeAula(int bloque, string aula) string
        -buscarAsistencia(string clave) Asistencia#42;
        -imprimirRuta(string origen, string destino) void
        -claveAula(int bloque, string aula) string$
    }

    class Validador {
        <<static>>
        +esCedula(string ced) bool$
        +esNombre(string nom) bool$
        +esMateria(string mat) bool$
        +esAula(string aula) bool$
        +esLugar(string lugar) bool$
        +esNombreFeriado(string nom) bool$
        +esFecha(string fecha) bool$
        +esFechaNoFutura(string fecha) bool$
        +esDiaLaborable(string fecha) bool$
        +diaDeLaSemana(string fecha) int$
        +nombreDia(string fecha) string$
        +fechaHoy() string$
        +esHora(string hora) bool$
        +esEntero(string texto) bool$
        +esEnteroEnRango(string texto, int min, int max) bool$
        +aMayusculas(string texto) string$
        +leerTexto(string mensaje) string$
        +leerCedula(string mensaje) string$
        +leerNombre(string mensaje) string$
        +leerMateria(string mensaje) string$
        +leerAula(string mensaje) string$
        +leerLugar(string mensaje) string$
        +leerFechaOpcional(string mensaje) string$
        +leerFecha(string mensaje) Fecha$
        +leerFechaFinal(string mensaje, Fecha inicial, Fecha limite) Fecha$
        +leerHora(string mensaje) Hora$
        +leerHoraOActual(string mensaje) Hora$
        +leerEntero(string mensaje, int min, int max) int$
        +leerSiNo(string mensaje) bool$
        -esLetra(char c) bool$
        -esDigito(char c) bool$
        -recortar(string texto) string$
    }

    class Persistencia {
        <<static>>
        +guardarDocentes(ListaDoble~Docente~ lista, string ruta) bool$
        +guardarAsistencias(ListaDoble~Asistencia~ lista, string ruta) bool$
        +guardarCampus(ListaDoble~string~ lugares, ListaDoble~Camino~ caminos, string referencia, string ruta) bool$
        +cargarDocentes(GestorAsistencia gestor, string ruta, int& ignoradas) bool$
        +cargarAsistencias(GestorAsistencia gestor, string ruta, int& ignoradas) bool$
        +cargarCampus(GestorAsistencia gestor, string ruta, int& ignoradas) bool$
        -separar(string linea, string* campos, int maximo) int$
        -quitarRetorno(string& linea) void$
    }

    class CalendarioLaboral {
        <<static>>
        -ListaDoble~Feriado~ feriadosExtra$
        +int FERIADOS_NACIONALES = 11$
        +int MAX_DIAS_RANGO = 366$
        +int MAX_ANIOS_DIA_FIJO = 10$
        +domingoDePascua(int anio) Fecha$
        +feriadosDelAnio(int anio, ListaDoble~Feriado~& lista) int$
        +buscarFeriado(Fecha f, Feriado& encontrado) bool$
        +esFeriado(Fecha f) bool$
        +nombreFeriado(Fecha f) string$
        +esLaborable(Fecha f) bool$
        +siguienteLaborable(Fecha f) Fecha$
        +motivoNoLaborable(Fecha f) string$
        +generarFechasDiaFijo(Fecha inicio, Fecha fin, ListaDoble~FechaGenerada~& lista) int$
        +cargarFeriadosExtra(string ruta, int& ignoradas) bool$
        +agregarFeriadoExtra(Fecha f, string nombre) bool$
        +totalFeriadosExtra() int$
        +limpiarFeriadosExtra() void$
        +mostrarFeriadosDelAnio(int anio) void$
        +mostrarDiasLaborables(Fecha inicio, Fecha fin) void$
        +mostrarFechasDiaFijo(Fecha inicio, Fecha fin) void$
        -trasladar(Fecha original) Fecha$
        -buscarFeriadoExtra(Fecha f) string$
    }

    %% ============================ MODELO ============================
    class Docente {
        -string cedula
        -string nombre
        -string apellido
        -BloqueHorario* clases
        -int numClases
        -int capacidad
        -int MAX_CLASES = 7$
        -int CAPACIDAD_INICIAL = 2$
        +Docente()
        +Docente(string ced, string nom, string ape)
        +Docente(Docente otro)
        +operator=(Docente otro) Docente&
        +nombreCompleto() string
        +getClase(int indice) BloqueHorario
        +claseEnBloque(int numBloque) BloqueHorario#42;
        +datosCompletos() bool
        +asignarClase(BloqueHorario clase) bool
        +asignarClase(int numBloque, string materia, string aula) bool
        +retirarClase(int numBloque) bool
        +tieneClaseEn(int numBloque) bool
        +bloqueParaEntrada(Hora h) int
        +bloqueParaSalida(Hora h) int
        +operator==(Docente otro) bool
        +operator<(Docente otro) bool
        +operator<<(ostream os, Docente d) ostream&
        -crecer() void
        -copiarDe(Docente otro) void
    }

    class BloqueHorario {
        -int numero
        -string materia
        -string aula
        +int TOTAL_BLOQUES = 7$
        +int PRIMERA_HORA = 7$
        +int DURACION = 120$
        +int TOLERANCIA = 10$
        +BloqueHorario()
        +BloqueHorario(int numero)
        +BloqueHorario(int numero, string materia, string aula)
        +getInicio() Hora
        +getFin() Hora
        +estaCompleto() bool
        +permiteEntrada(Hora h) bool
        +permiteSalida(Hora h) bool
        +esNumeroValido(int n) bool$
        +inicioDe(int n) Hora$
        +bloqueQueContiene(Hora h) int$
        +operator==(BloqueHorario otro) bool
        +operator<(BloqueHorario otro) bool
        +operator<<(ostream os, BloqueHorario b) ostream&
    }

    class Asistencia {
        -string cedula
        -string fecha
        -int bloque
        -Hora entrada
        -Hora salida
        -bool conEntrada
        -bool conSalida
        +Asistencia()
        +Asistencia(string cedula, string fecha, int bloque)
        +tieneEntrada() bool
        +tieneSalida() bool
        +marcarEntrada(Hora h) void
        +marcarSalida(Hora h) void
        +clave() string
        +generarClave(string ced, string fecha, int bloque) string$
        +operator<<(ostream os, Asistencia a) ostream&
    }

    class Hora {
        -int horas
        -int minutos
        +Hora()
        +Hora(int h, int m)
        +Hora(string texto)
        +esValida(string texto) bool$
        +horaActual() Hora$
        +desdeMinutos(int totales) Hora$
        +enMinutos() int
        +texto() string
        +operator+(int mins) Hora
        +operator-(int mins) Hora
        +operator<(Hora otra) bool
        +operator>(Hora otra) bool
        +operator<=(Hora otra) bool
        +operator>=(Hora otra) bool
        +operator==(Hora otra) bool
        +operator!=(Hora otra) bool
        +operator<<(ostream os, Hora h) ostream&
    }

    class Fecha {
        -int dia
        -int mes
        -int anio
        +int ANIO_MIN = 1900$
        +int ANIO_MAX = 2200$
        +Fecha()
        +Fecha(int d, int m, int a)
        +Fecha(string texto)
        +esBisiesto(int a) bool$
        +diasDelMes(int m, int a) int$
        +esValida(int d, int m, int a) bool$
        +esValida(string texto) bool$
        +hoy() Fecha$
        +nombreMes(int m) string$
        +diaDeLaSemana() int
        +nombreDia() string
        +esFinDeSemana() bool
        +texto() string
        +textoConDia() string
        +sumarAnios(int n) Fecha
        +operator++() Fecha&
        +operator--() Fecha&
        +operator+(int dias) Fecha
        +operator-(int dias) Fecha
        +operator==(Fecha otra) bool
        +operator!=(Fecha otra) bool
        +operator<(Fecha otra) bool
        +operator<=(Fecha otra) bool
        +operator>(Fecha otra) bool
        +operator>=(Fecha otra) bool
        +operator<<(ostream os, Fecha f) ostream&
        -enNumero() int
    }

    class Feriado {
        -string nombre
        -Fecha fechaOriginal
        -Fecha fechaDescanso
        +Feriado()
        +Feriado(string nombre, Fecha fecha)
        +Feriado(string nombre, Fecha original, Fecha descanso)
        +fueTrasladado() bool
        +operator<<(ostream os, Feriado f) ostream&
    }

    class Camino {
        -string origen
        -string destino
        -int metros
        +Camino()
        +Camino(string origen, string destino, int metros)
        +une(string a, string b) bool
    }

    class FechaGenerada {
        -int numero
        -int diaFijo
        -int mesProgramado
        -int anioProgramado
        -Fecha fechaReal
        -int diasCorridos
        -string motivo
        +FechaGenerada()
        +FechaGenerada(int numero, int diaFijo, int mes, int anio, Fecha real, int corridos, string motivo)
        +existeDiaProgramado() bool
        +fueCorrida() bool
        +textoProgramado() string
        +operator<<(ostream os, FechaGenerada f) ostream&
    }

    %% ============================ ESTRUCTURAS ============================
    class ListaDoble~T~ {
        -Nodo* primero
        -Nodo* ultimo
        -int cantidad
        +insertarFinal(T d) T#42;
        +buscar(Condicion cumple) T#42;
        +eliminarSi(Condicion cumple) int
        +recorrerAdelante(Accion accion) void
        +recorrerAtras(Accion accion) void
        +vaciar() void
        +getCantidad() int
        +contarRecursivo() int
        +estaVacia() bool
        -contarDesde(Nodo* n) int
        -desenlazar(Nodo* n) void
    }

    class Pila~T~ {
        -Nodo* cima
        -int cantidad
        +apilar(T d) void
        +desapilar(T& salida) bool
        +vaciar() void
        +estaVacia() bool
        +getCantidad() int
    }

    class NodoArbol~T~ {
        <<struct>>
        +T dato
        +NodoArbol#42; izquierdo
        +NodoArbol#42; derecho
    }

    %% ======================= ALGORITMOS (funciones) =======================
    class Hash {
        <<funciones>>
        +funcionHash(string clave, int tam) int
        +tamanioHash(int n) int
        +crearHash(string*& claves, V*& valores, int tam) void
        +insertarHash(string* claves, V* valores, int tam, string clave, V valor) void
        +buscarHash(string* claves, V* valores, int tam, string clave) V#42;
        +liberarHash(string* claves, V* valores) void
        +mostrarHash(string* claves, int tam) void
    }

    class Arbol {
        <<funciones>>
        +construirArbol(T* ordenados, int izq, int der) NodoArbol#42;
        +buscarEnArbol(NodoArbol* n, Clave clave) NodoArbol#42;
        +liberarArbol(NodoArbol* n) void
    }

    class Grafo {
        <<funciones>>
        +int INFINITO
        +int MAX_METROS = 5000
        +existeLugar(ListaDoble lugares, string nombre) bool
        +estanConectados(ListaDoble caminos, string a, string b) bool
        +primerLugar(ListaDoble lugares) string
        +cargarMapaPorDefecto(ListaDoble& lugares, ListaDoble& caminos) void
        +lugaresEnArreglo(ListaDoble lugares) string#42;
        +posicionLugar(string* nombres, int n, string nombre) int
        +armarMatriz(string* nombres, int n, ListaDoble caminos) int#42;#42;
        +liberarMatriz(int** matriz, int n) void
        +dijkstra(int** matriz, int n, int origen, int* distancia, int* previo) void
        +rutaMasCorta(ListaDoble lugares, ListaDoble caminos, string origen, string destino, Pila& camino) int
        +padreEnArbolDeRutas(ListaDoble lugares, ListaDoble caminos, string origen, string lugar) string
        +mostrarMapaCampus(ListaDoble lugares, ListaDoble caminos) void
        +mostrarDistancias(ListaDoble lugares, ListaDoble caminos, string origen) void
        +dibujarArbolDeRutas(ListaDoble lugares, ListaDoble caminos, string origen) void
        -dibujarRama(string* nombres, int n, int v, int nivel, int* distancia, int* previo) void
    }

    class Ordenamiento {
        <<funciones>>
        +quickSort(T* arr, int n, Comparador vaAntes) void
        +quickSortRec(T* arr, int izq, int der, Comparador vaAntes) void
        +shellSort(T* arr, int n, Comparador vaAntes) void
        +intercambiar(T& a, T& b) void
    }

    class Busqueda {
        <<funciones>>
        +primeraPosicion(T* arr, int n, int clave, ObtenerClave obtener) int
        +posicionDespues(T* arr, int n, int clave, ObtenerClave obtener) int
        +binariaRecursiva(T* arr, int izq, int der, int clave, ObtenerClave obtener) int
    }

    %% ============================ RELACIONES ============================
    %% Composicion (*--): la parte vive y muere con el todo
    MenuPrincipal "1" *-- "1" GestorAsistencia : gestor
    GestorAsistencia "1" *-- "4" ListaDoble : docentes, asistencias, lugares, caminos
    CalendarioLaboral "1" *-- "1" ListaDoble : feriadosExtra
    Docente "1" *-- "0..7" BloqueHorario : clases
    Asistencia "1" *-- "2" Hora : entrada, salida
    Feriado "1" *-- "2" Fecha : original, descanso
    FechaGenerada "1" *-- "1" Fecha : fechaReal

    %% Agregacion (o--): la estructura guarda datos del modelo
    ListaDoble "1" o-- "0..*" Docente
    ListaDoble "1" o-- "0..*" Asistencia
    ListaDoble "1" o-- "0..*" Feriado
    ListaDoble "1" o-- "0..*" FechaGenerada
    ListaDoble "1" o-- "0..*" Camino
    NodoArbol "1" o-- "0..2" NodoArbol : hijos
    NodoArbol "1" o-- "1" Docente : puntero

    %% Dependencia (..>): la usa dentro de un metodo
    MenuPrincipal ..> Validador
    MenuPrincipal ..> CalendarioLaboral
    GestorAsistencia ..> Hash : buscar cedula, aula, asistencia
    GestorAsistencia ..> Arbol : buscar por apellido
    GestorAsistencia ..> Grafo : rutas
    GestorAsistencia ..> Persistencia
    GestorAsistencia ..> Ordenamiento
    GestorAsistencia ..> Busqueda
    GestorAsistencia ..> Validador
    GestorAsistencia ..> CalendarioLaboral
    Arbol ..> NodoArbol
    Grafo ..> ListaDoble
    Grafo ..> Camino
    Grafo ..> Pila : ruta
    Persistencia ..> Grafo
    CalendarioLaboral ..> Ordenamiento : quickSort
    CalendarioLaboral ..> Hash : feriados extra, fechas por mes
    CalendarioLaboral ..> Feriado
    CalendarioLaboral ..> FechaGenerada
    Validador ..> CalendarioLaboral
    Validador ..> Fecha
    Validador ..> Hora
    BloqueHorario ..> Hora
    Persistencia ..> GestorAsistencia
```

## Detalle para PowerDesigner

| Clase | Constructores / destructor | Getters y setters | Notas |
|---|---|---|---|
| `Hora` | 3 constructores | `getHoras`, `getMinutos`, `setHoras`, `setMinutos` | operadores `+ - < > <= >= == != <<` |
| `Fecha` | 3 constructores | `getDia/Mes/Anio`, `setDia/Mes/Anio` (devuelven `bool`, validan) | operadores `++ -- + - == != < <= > >= <<` (también `f++`, `f--`) |
| `Feriado` | 3 constructores | `get/setNombre`, `get/setFechaOriginal`, `get/setFechaDescanso` | |
| `FechaGenerada` | 2 constructores | `getNumero`, `getDiaFijo`, `getMesProgramado`, `getAnioProgramado`, `getFechaReal`, `getDiasCorridos`, `getMotivo`, `setNumero`, `setFechaReal` | |
| `BloqueHorario` | 3 constructores | `getNumero/Materia/Aula`, `setNumero/Materia/Aula` (validan) | |
| `Docente` | 3 constructores, constructor copia, `operator=`, destructor (regla de tres) | `getCedula/Nombre/Apellido/NumClases/Capacidad`, `setCedula/Nombre/Apellido` | arreglo dinámico `clases` que crece con `crecer()` |
| `Asistencia` | 2 constructores | `getCedula/Fecha/Bloque/Entrada/Salida` | |
| `Camino` | 2 constructores | `getOrigen`, `getDestino`, `getMetros` | |
| `ListaDoble<T>`, `Pila<T>` | constructor y destructor; copia bloqueada (`= delete`) | | memoria dinámica con `new` / `delete` |
| `GestorAsistencia` | constructor | `getMensaje`, `getDocentes`, `getAsistencias`, `getLugares`, `getCaminos`, `getPuntoReferencial`, `totalDocentes`, `fijarReferenciaCargada` | |

**Clases internas (struct):** `ListaDoble::Nodo` (dato, siguiente, anterior), `Pila::Nodo` (dato, debajo). Además el `struct NodoArbol<T>` (dato, izquierdo, derecho) que usan las funciones del árbol.

**Dónde se guardan los datos y cómo se busca:**
- `ListaDoble`: **guarda** los datos (docentes, asistencias, lugares, caminos, feriados extra); búsqueda secuencial.
- Funciones de **hash**: arman la tabla (dos arreglos dinámicos de `2n+1` casillas, sondeo lineal) desde la lista, buscan y la liberan: cédula → docente, `bloque|AULA` → cédula, `cédula|fecha|bloque` → asistencia, fecha → feriado extra.
- Funciones del **árbol**: **solo para buscar**. Sin insertar ni eliminar: se arma desde la lista de docentes (se ordena y el del medio queda como raíz) cuando se busca un docente por apellido (menú 3 → 4), y se libera al terminar.
- Funciones del **grafo**: pasan las listas de lugares y caminos a una matriz de adyacencia y corren Dijkstra.
