// ============================================================================
//  GestorAsistencia.h
//  QUE ES: el "cerebro" del sistema. Une todas las estructuras y aplica
//  las reglas de negocio. El menu solo pide datos y llama a este gestor.
//
//  DONDE SE GUARDAN LOS DATOS (listas):
//   - ListaDoble<Docente>      docentes en orden de registro (recorrible en 2 sentidos)
//   - ListaDoble<Asistencia>   historial de asistencias
//   - ListaDoble<string>       lugares del campus (vertices del grafo)
//   - ListaDoble<Camino>       pasillos del campus (aristas del grafo)
//
//  FUNCIONES QUE USA PARA BUSCAR (se arman desde las listas, no guardan nada):
//   - Hash.h   cedula -> docente, "bloque|AULA" -> cedula (aula ocupada),
//              "cedula|fecha|bloque" -> asistencia (evita repetidos)
//   - Arbol.h  buscar un docente por apellido
//   - Grafo.h  rutas mas cortas en el campus (Dijkstra)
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
#include "modelo/Docente.h"
#include "modelo/Asistencia.h"
#include "modelo/Camino.h"

class GestorAsistencia {
private:
    ListaDoble<Docente> docentes;
    ListaDoble<Asistencia> asistencias;
    ListaDoble<string> lugares;    // mapa del campus: lugares
    ListaDoble<Camino> caminos;    // mapa del campus: pasillos
    string puntoReferencial;   // desde donde se calculan las rutas (ej. ENTRADA)
    string mensaje;

    static string claveAula(int bloque, const string& aula);   // "1|A-204"
    bool validarNuevaClase(Docente* d, int bloque, string materia, string aula, bool exigirMapa);
    bool hoyEsLaborable(const string& hoy);   // si no lo es, explica el motivo en "mensaje"
    // Busquedas con hash (arman la tabla desde la lista, buscan y la liberan)
    string ocupanteDeAula(int bloque, const string& aula) const;      // cedula o "" si esta libre
    Asistencia* buscarAsistencia(const string& clave) const;          // nullptr si no existe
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
    Docente* buscarDocente(string ced) const;    // con hash
    bool existeDocente(string ced) const;
    int totalDocentes() const;
    void listarDocentes(bool alReves) const;
    void listarPorApellido() const;              // ShellSort
    void buscarPorApellido(string apellido) const;   // con el arbol binario de busqueda
    void mostrarTablaHash() const;               // como quedan repartidas las claves

    // ---- Asistencia (siempre con la fecha de hoy) ----
    bool marcarEntrada(string ced, Hora h);
    bool marcarSalida(string ced, Hora h);
    void mostrarHistorial() const;
    void mostrarHistorialDe(string ced) const;

    // ---- Reportes con busqueda binaria ----
    void reporteHorarioPorHora(Hora h);                          // segun el horario asignado
    void reporteAsistenciaPorHora(Hora h, string fecha);        // segun asistencias ("" = todas)

    // ---- Mapa del campus (grafo) ----
    void mostrarMapa() const;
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
    const ListaDoble<string>& getLugares() const;
    const ListaDoble<Camino>& getCaminos() const;
    void fijarReferenciaCargada(string lugar);
    bool restaurarDocente(string ced, string nom, string ape);
    bool restaurarClase(string ced, int bloque, string materia, string aula);
    bool restaurarAsistencia(string fecha, string ced, int bloque, string entrada, string salida);

    // ---- Archivos ----
    bool guardarTodo();
    void cargarTodo();
};

#endif
