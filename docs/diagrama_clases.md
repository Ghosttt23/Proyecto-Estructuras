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
        +leerCedula()$
        +leerHora()$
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
    class Pila~T~
    class TablaHash~V~
    class GrafoCampus {
        -string* nombres
        -Arista** adyacencia
        -TablaHash~int~ indice
        +rutaMasCorta()
        +mostrarDistanciasDesde()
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
    GestorAsistencia ..> Persistencia
    GestorAsistencia ..> Ordenamiento
    GestorAsistencia ..> Busqueda
    GestorAsistencia ..> Validador
    GrafoCampus *-- TablaHash
    GrafoCampus ..> Pila
    Docente *-- BloqueHorario
    BloqueHorario *-- Hora
    Asistencia *-- Hora
    ListaDoble o-- Docente
    ListaDoble o-- Asistencia
```
