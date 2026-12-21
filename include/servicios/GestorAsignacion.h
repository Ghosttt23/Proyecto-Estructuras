// ============================================================================
//  GestorAsignacion.h
//  QUE ES: el "cerebro" del sistema. Une todas las estructuras y aplica las
//  reglas de negocio. El menu solo pide datos y llama a este gestor.
//
//  FLUJO:  cargar asignaturas (TXT) -> generar N NRCs de una asignatura, cada
//          uno con su franja -> el profesor escoge un NRC -> se registra el
//          movimiento con la fecha del sistema.
//
//  DONDE SE GUARDAN LOS DATOS (listas dobles):
//   - asignaturas   (se leen de asignaturas.txt, no se escriben en el codigo)
//   - nrcs          (los genera el administrador)
//   - profesores
//   - movimientos   (cada asignacion profesor <- NRC)
//   - asistencias   (entrada / salida de cada NRC)
//   - lugares y caminos del mapa del campus (grafo, solo se leen de campus.txt)
//
//  ESTRUCTURAS QUE USA PARA BUSCAR (se arman desde las listas):
//   - Hash.h        codigo -> profesor; NRC -> movimiento (NRC ocupado);
//                   "profesor|dias|franja" -> movimiento (choque);
//                   "asignatura|franja" -> cuantos NRCs; clave -> asistencia
//   - Ordenamiento  QuickSort y ShellSort de NRCs, movimientos y profesores
//   - Busqueda.h    binaria por codigo (asignaturas y NRCs) y por franja
//   - Arbol.h       buscar profesores por apellido y dibujar el arbol
//   - Grafo.h       grafo asignatura - NRC - profesor y mapa del campus
//
//  REGLAS DE LA ASIGNACION:
//   - un NRC solo tiene un profesor ("NRC ya ocupado por otro profesor")
//   - un profesor no tiene dos NRCs en la misma franja de los mismos dias
//     ("ya esta asignado"); LMV franja 1 y MJ franja 1 no chocan
//   - maximo 3 NRCs por profesor; franja solo del 1 al 7
//   - una asignatura SI puede tener varios NRCs (paralelos) en la misma franja
//   - en la asignacion solo se asigna y se genera el movimiento: no se edita
//
//  Cada operacion devuelve true/false y deja la explicacion en getMensaje().
// ============================================================================
#ifndef SERVICIOS_GESTOR_ASIGNACION_H
#define SERVICIOS_GESTOR_ASIGNACION_H

#include "estructuras/ListaDoble.h"
#include "algoritmos/Arbol.h"
#include "modelo/Asignatura.h"
#include "modelo/Nrc.h"
#include "modelo/Profesor.h"
#include "modelo/Movimiento.h"
#include "modelo/Asistencia.h"
#include "modelo/Camino.h"
#include "modelo/BloqueHorario.h"

class GestorAsignacion {
private:
    ListaDoble<Asignatura> asignaturas;
    ListaDoble<Nrc> nrcs;
    ListaDoble<Profesor> profesores;
    ListaDoble<Movimiento> movimientos;
    ListaDoble<Asistencia> asistencias;
    ListaDoble<string> lugares;    // mapa del campus: lugares
    ListaDoble<Camino> caminos;    // mapa del campus: pasillos
    string puntoReferencial;       // desde donde se calculan las rutas (ej. ENTRADA)
    int ultimoNrc;                 // el siguiente NRC sera ultimoNrc + 1
    int ultimoProfesor;            // el siguiente profesor sera ultimoProfesor + 1
    string mensaje;

    // ---- Busquedas con hash (arman la tabla desde la lista, buscan y la liberan) ----
    const Movimiento* movimientoDeNrc(const string& codNrc) const;                  // quien tiene el NRC
    const Movimiento* movimientoEnFranja(const string& codProf, Dias d, Franja f) const;   // choque de franja
    int nrcsDeAsignaturaEnFranja(const string& codAsig, Franja f) const;            // cuantos paralelos tiene
    Asistencia* buscarAsistencia(const string& clave) const;

    int nrcsDeAsignatura(const string& codAsig) const;
    string nombreAsignaturaDe(const Nrc& n) const;
    string estadoNrc(const string& codNrc) const;      // "Libre" u "Ocupado por 0001 Paz Martin"
    bool validarAsignacion(Profesor* p, Nrc* n);       // deja el motivo en "mensaje"
    bool hoyEsLaborable(const string& hoy);
    NodoArbol<const Profesor*>* armarArbolPorApellido() const;   // quien lo pide lo libera
    void armarGrafoNrc(ListaDoble<string>& vertices, ListaDoble<Camino>& aristas) const;
    void imprimirTablaNrcs(Nrc** arreglo, int n) const;
    void armarHorario(ListaDoble<BloqueHorario>& bloques, string codProf) const;   // "" = todos los NRCs
    void imprimirHorario(const ListaDoble<BloqueHorario>& bloques) const;           // cuadricula en consola

public:
    static const string ARCHIVO_ASIGNATURAS;
    static const string ARCHIVO_NRCS;
    static const string ARCHIVO_PROFESORES;
    static const string ARCHIVO_MOVIMIENTOS;
    static const string ARCHIVO_ASISTENCIAS;
    static const string ARCHIVO_CAMPUS;
    static const string ARCHIVO_FERIADOS;
    static const string ARCHIVO_FERIADOS_EXTRA;   // opcional

    GestorAsignacion();
    string getMensaje() const;

    // ---- Asignaturas (solo se leen del archivo) ----
    int totalAsignaturas() const;
    Asignatura* buscarAsignatura(string codigo) const;   // busqueda binaria
    void listarAsignaturas() const;
    bool consultarAsignatura(string codigo) const;       // la asignatura y sus NRCs
    void mostrarFranjasDeAsignatura(string codAsig) const;   // las 7 franjas y cuantos NRCs tiene en cada una

    // ---- NRCs ----
    bool generarNrc(string codAsig, int franja);         // codigo secuencial 0001, 0002...
    Nrc* buscarNrc(string codigo) const;                 // busqueda binaria
    int totalNrcs() const;
    void listarNrcs(int orden) const;                    // 1 codigo, 2 asignatura (ShellSort), 3 franja (QuickSort)
    void mostrarNrcsDisponibles() const;                 // tabla NRC | materia | franja | estado

    // ---- Profesores ----
    bool registrarProfesor(string ced, string nom, string ape);   // codigo automatico
    Profesor* buscarProfesor(string codigo) const;       // con hash
    bool existeCedula(string ced) const;
    int totalProfesores() const;
    bool mostrarProfesor(string codigo) const;           // datos y NRCs con materia y franja
    bool eliminarProfesor(string codigo);                // libera sus NRCs, borra movimientos y asistencias
    void listarProfesores(bool alReves) const;
    void listarPorApellido() const;                      // ShellSort
    void buscarPorApellido(string apellido) const;       // arbol binario de busqueda

    // ---- Asignacion (movimientos) ----
    bool asignarNrc(string codProf, string codNrc, Hora horaRegistro);   // fecha automatica
    void mostrarMovimientos() const;
    bool movimientosDeProfesor(string codProf) const;    // con hash "profesor|franja"
    void reporteNrcsPorFranja(int franja) const;         // QuickSort + busqueda binaria

    // ---- Horario semanal (lunes a viernes, como el de la ESPE) ----
    bool mostrarHorarioProfesor(string codProf);         // consola + ventana con bloques de color
    void mostrarHorarioGeneral();                        // todos los NRCs generados

    // ---- Asistencia (siempre con la fecha de hoy) ----
    bool marcarEntrada(string codProf, Hora h);
    bool marcarSalida(string codProf, Hora h);
    void mostrarHistorial() const;
    void mostrarHistorialDe(string codProf) const;

    // ---- Grafo de NRCs ----
    void mostrarGrafoNrc();                              // lista de adyacencia + ventana con la matriz

    // ---- Mapa del campus (grafo): solo se LEE de campus.txt ----
    void mostrarMapa() const;
    string getPuntoReferencial() const;
    bool mostrarDistanciasDesdeReferencia();
    bool mostrarArbolDeRutas();
    bool abrirGrafoEnVentana();

    // ---- Usadas por Persistencia al cargar archivos (validan igual que el menu) ----
    const ListaDoble<Nrc>& getNrcs() const;
    const ListaDoble<Profesor>& getProfesores() const;
    const ListaDoble<Movimiento>& getMovimientos() const;
    const ListaDoble<Asistencia>& getAsistencias() const;
    const ListaDoble<string>& getLugares() const;
    const ListaDoble<Camino>& getCaminos() const;
    void fijarReferenciaCargada(string lugar);
    bool agregarLugar(string nombre);                  // cada linea L; de campus.txt
    bool conectarLugares(string a, string b, int metros);   // cada linea P; de campus.txt
    bool restaurarAsignatura(string cod, string nom, string ref, Dias d);
    bool restaurarNrc(string cod, string codAsig, int franja, string desc);
    bool restaurarProfesor(string cod, string ced, string nom, string ape);
    bool restaurarMovimiento(string codProf, string codNrc, string fecha, string hora);
    bool restaurarAsistencia(string fecha, string codProf, string codNrc, string entrada, string salida);

    // ---- Archivos ----
    bool guardarTodo();
    void cargarTodo();
};

#endif
