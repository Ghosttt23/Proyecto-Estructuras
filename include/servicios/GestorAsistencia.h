// ============================================================================
//  GestorAsistencia.h
//  QUE ES: el "cerebro" del sistema. Une todas las estructuras y aplica
//  las reglas de negocio. El menu solo pide datos y llama a este gestor.
//
//  ESTRUCTURAS QUE USA:
//   - ListaDoble<Docente>      docentes en orden de registro (recorrible en 2 sentidos)
//   - TablaHash<Docente*>      cedula -> docente (busqueda O(1))
//   - TablaHash<string>        "bloque|AULA" -> cedula (aula ocupada en ese bloque)
//   - ListaDoble<Asistencia>   historial de asistencias
//   - TablaHash<Asistencia*>   "cedula|fecha|bloque" -> asistencia (evita repetidos)
//   - ArbolBinario<Docente*>   SOLO para buscar por apellido: se arma desde la lista
//                              de docentes cuando se necesita (no se inserta aparte)
//   - GrafoCampus              mapa del campus para rutas mas cortas (Dijkstra)
//
//  REGLAS:
//   - la cedula no se repite y debe ser ecuatoriana valida
//   - un docente no dicta dos clases en el mismo bloque
//   - dos docentes no usan la misma aula en el mismo bloque
//   - el aula debe existir en el mapa del campus
//   - la asistencia solo se marca HOY, en un dia laborable (de lunes a viernes
//     y que no sea feriado, ver CalendarioLaboral) y no con hora futura
//   - entrada: hasta 10 min despues del inicio; salida: desde 10 min antes del fin
//   - no hay salida sin entrada, ni entradas/salidas repetidas
//
//  Cada operacion devuelve true/false y deja la explicacion en getMensaje().
// ============================================================================
#ifndef SERVICIOS_GESTOR_ASISTENCIA_H
#define SERVICIOS_GESTOR_ASISTENCIA_H

#include "estructuras/ListaDoble.h"
#include "estructuras/TablaHash.h"
#include "estructuras/GrafoCampus.h"
#include "estructuras/ArbolBinario.h"
#include "modelo/Docente.h"
#include "modelo/Asistencia.h"

// Regla de orden del arbol de docentes: por apellido, luego nombre (sin importar
// mayusculas) y, si se llaman igual, por cedula.
struct OrdenPorApellido {
    static bool vaAntes(const Docente* const& a, const Docente* const& b);
};

class GestorAsistencia {
private:
    ListaDoble<Docente> docentes;
    TablaHash<Docente*> indiceDocentes;
    TablaHash<string> aulasOcupadas;
    ListaDoble<Asistencia> asistencias;
    TablaHash<Asistencia*> indiceAsistencias;
    GrafoCampus campus;
    string puntoReferencial;   // desde donde se calculan las rutas (ej. ENTRADA)
    string mensaje;

    static string claveAula(int bloque, const string& aula);   // "1|A-204"
    bool validarNuevaClase(Docente* d, int bloque, string materia, string aula, bool exigirMapa);
    bool hoyEsLaborable(const string& hoy);   // si no lo es, explica el motivo en "mensaje"
    // Pasa los docentes de la lista a un arreglo y con el arma el arbol (para buscar)
    void armarArbolDocentes(ArbolBinario<const Docente*, OrdenPorApellido>& arbol) const;
    void imprimirRuta(const string& origen, const string& destino);

public:
    static const string ARCHIVO_DOCENTES;
    static const string ARCHIVO_ASISTENCIAS;
    static const string ARCHIVO_CAMPUS;
    static const string ARCHIVO_FERIADOS_EXTRA;   // opcional, solo se lee

    GestorAsistencia();
    string getMensaje() const;

    // ---- Docentes ----
    bool registrarDocente(string ced, string nom, string ape);
    bool asignarClase(string ced, int bloque, string materia, string aula);
    bool retirarClase(string ced, int bloque);
    bool eliminarDocente(string ced);            // tambien borra sus asistencias
    Docente* buscarDocente(string ced) const;    // con la tabla hash
    bool existeDocente(string ced) const;
    void compararBusquedas(string ced, int& compHash, int& compSecuencial) const;
    int totalDocentes() const;
    void listarDocentes(bool alReves) const;
    void listarPorApellido() const;              // ShellSort
    void mostrarArbolDocentes() const;           // dibujo, recorridos, altura y hojas del ABB
    void buscarPorApellido(string apellido) const;   // ABB: todos los que tienen ese apellido
    void mostrarTablaHash() const;

    // ---- Asistencia (siempre con la fecha de hoy) ----
    bool marcarEntrada(string ced, Hora h);
    bool marcarSalida(string ced, Hora h);
    void mostrarHistorial() const;
    void mostrarHistorialDe(string ced) const;

    // ---- Reportes con busqueda binaria ----
    void reporteHorarioPorHora(Hora h);                          // segun el horario asignado
    void reporteAsistenciaPorHora(Hora h, string fecha);        // segun asistencias ("" = todas)

    // ---- Mapa del campus (grafo) ----
    const GrafoCampus& getCampus() const;
    string getPuntoReferencial() const;
    bool cambiarPuntoReferencial(string lugar);
    bool agregarLugar(string nombre);
    bool conectarLugares(string a, string b, int metros);
    bool mostrarRuta(string origen, string destino);
    bool mostrarDistanciasDesdeReferencia();
    bool mostrarArbolDeRutas();                  // arbol de Dijkstra desde el punto referencial
    bool rutaAlAulaDeDocente(string ced, int bloque);

    // ---- Usadas por Persistencia al cargar archivos (validan igual que el menu) ----
    const ListaDoble<Docente>& getDocentes() const;
    const ListaDoble<Asistencia>& getAsistencias() const;
    GrafoCampus& campusEditable();
    void fijarReferenciaCargada(string lugar);
    bool restaurarDocente(string ced, string nom, string ape);
    bool restaurarClase(string ced, int bloque, string materia, string aula);
    bool restaurarAsistencia(string fecha, string ced, int bloque, string entrada, string salida);

    // ---- Archivos ----
    bool guardarTodo();
    void cargarTodo();
};

#endif
