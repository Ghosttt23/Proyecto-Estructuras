# Diagrama de clases

Se puede ver directamente en GitHub o en VS Code (extensión de Mermaid).

```mermaid
classDiagram
    direction LR

    class MenuPrincipal {
        -GestorAsistencia gestor
        +iniciar()
    }

    class GestorAsistencia {
        -ListaDoble~Docente~ docentes
        -TablaHash~Docente*~ indiceDocentes
        -TablaHash~string~ aulasOcupadas
        -ListaDoble~Asistencia~ asistencias
        -TablaHash~Asistencia*~ indiceAsistencias
        -GrafoCampus campus
        -string puntoReferencial
        +registrarDocente()
        +asignarClase()
        +marcarEntrada()
        +marcarSalida()
        +reporteHorarioPorHora()
        +reporteAsistenciaPorHora()
        +rutaAlAulaDeDocente()
    }

    class Persistencia {
        +guardarDocentes()$
        +cargarDocentes()$
        +guardarCampus()$
        +cargarCampus()$
    }

    class Validador {
        +esCedula()$
        +esAula()$
        +esFecha()$
        +esDiaLaborable()$
        +leerCedula()$
        +leerHora()$
        +leerFecha()$
        +leerFechaFinal()$
    }

    class CalendarioLaboral {
        -TablaHash~string~ feriadosExtra$
        -trasladar(Fecha) Fecha$
        +domingoDePascua(int) Fecha$
        +feriadosDelAnio(int, ListaDoble~Feriado~&) int$
        +buscarFeriado(Fecha, Feriado&) bool$
        +esFeriado(Fecha) bool$
        +nombreFeriado(Fecha) string$
        +esLaborable(Fecha) bool$
        +siguienteLaborable(Fecha) Fecha$
        +motivoNoLaborable(Fecha) string$
        +generarFechasDiaFijo(Fecha, Fecha, ListaDoble~FechaGenerada~&) int$
        +mostrarFechasDiaFijo(Fecha, Fecha)$
        +cargarFeriadosExtra(string, int&) bool$
        +agregarFeriadoExtra(Fecha, string) bool$
        +mostrarFeriadosDelAnio(int)$
        +mostrarDiasLaborables(Fecha, Fecha)$
    }

    class Fecha {
        -int dia
        -int mes
        -int anio
        +Fecha()
        +Fecha(int, int, int)
        +Fecha(string)
        +diaDeLaSemana() int
        +nombreDia() string
        +esFinDeSemana() bool
        +texto() string
        +sumarAnios(int) Fecha
        +nombreMes(int) string$
        +operator++() Fecha&
        +operator--() Fecha&
        +operator+(int) Fecha
        +operator-(int) Fecha
        +operator<(Fecha) bool
        +operator==(Fecha) bool
    }

    class Feriado {
        -string nombre
        -Fecha fechaOriginal
        -Fecha fechaDescanso
        +fueTrasladado() bool
    }

    class FechaGenerada {
        -int numero
        -int diaFijo
        -int mesProgramado
        -int anioProgramado
        -Fecha fechaReal
        -int diasCorridos
        -string motivo
        +existeDiaProgramado() bool
        +fueCorrida() bool
        +textoProgramado() string
    }

    class Docente {
        -string cedula
        -string nombre
        -string apellido
        -BloqueHorario* clases
        +asignarClase()
        +retirarClase()
        +bloqueParaEntrada()
    }

    class BloqueHorario {
        -int numero
        -string materia
        -string aula
        +permiteEntrada()
        +permiteSalida()
        +bloqueQueContiene()$
    }

    class Asistencia {
        -string cedula
        -string fecha
        -int bloque
        -Hora entrada
        -Hora salida
        +clave()
    }

    class Hora {
        -int horas
        -int minutos
        +operator+()
        +operator<()
    }

    class ListaDoble~T~
    class ArbolBinario~T~ {
        -Nodo* raiz
        -int cantidad
        +insertar()
        +buscar()
        +eliminar()
        +inorden()
        +preorden()
        +postorden()
        +porNiveles()
        +altura()
        +dibujar()
    }
    class Pila~T~
    class TablaHash~V~
    class GrafoCampus {
        -string* nombres
        -Arista** adyacencia
        -TablaHash~int~ indice
        +rutaMasCorta()
        +mostrarDistanciasDesde()
        +mostrarArbolDeRutas()
    }
    class Ordenamiento {
        +quickSort()$
        +shellSort()$
    }
    class Busqueda {
        +primeraPosicion()$
        +posicionDespues()$
        +binariaRecursiva()$
    }

    MenuPrincipal *-- GestorAsistencia
    GestorAsistencia *-- ListaDoble
    GestorAsistencia *-- TablaHash
    GestorAsistencia *-- GrafoCampus
    GestorAsistencia *-- ArbolBinario
    ArbolBinario o-- Docente
    GestorAsistencia ..> Persistencia
    GestorAsistencia ..> Ordenamiento
    GestorAsistencia ..> Busqueda
    GestorAsistencia ..> Validador
    GestorAsistencia ..> CalendarioLaboral
    MenuPrincipal ..> CalendarioLaboral
    Validador ..> CalendarioLaboral
    Validador ..> Fecha
    CalendarioLaboral *-- TablaHash
    CalendarioLaboral ..> ListaDoble
    CalendarioLaboral ..> Ordenamiento
    CalendarioLaboral ..> Feriado
    Feriado *-- "2" Fecha
    FechaGenerada *-- Fecha
    CalendarioLaboral ..> FechaGenerada
    GrafoCampus *-- TablaHash
    GrafoCampus ..> Pila
    Docente *-- BloqueHorario
    BloqueHorario *-- Hora
    Asistencia *-- Hora
    ListaDoble o-- Docente
    ListaDoble o-- Asistencia
    ListaDoble o-- Feriado
    ListaDoble o-- FechaGenerada
```
