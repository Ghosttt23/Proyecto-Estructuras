// ============================================================================
//  GestorAsignacion.cpp
//  Implementacion del gestor: asignaturas, NRCs, profesores, asignaciones
//  (movimientos), asistencia, grafo de NRCs y mapa del campus.
//
//  Los arreglos dinamicos se recorren con *(p + i) y (*(p + i)).campo.
// ============================================================================
#include "servicios/GestorAsignacion.h"
#include "servicios/Validador.h"
#include "servicios/Persistencia.h"
#include "servicios/CalendarioLaboral.h"
#include "servicios/Ventana.h"
#include "algoritmos/Ordenamiento.h"
#include "algoritmos/Busqueda.h"
#include "algoritmos/Hash.h"
#include "algoritmos/Arbol.h"
#include "algoritmos/Grafo.h"
#include <iomanip>

const string GestorAsignacion::ARCHIVO_ASIGNATURAS = "asignaturas.txt";
const string GestorAsignacion::ARCHIVO_NRCS = "nrcs.txt";
const string GestorAsignacion::ARCHIVO_PROFESORES = "profesores.txt";
const string GestorAsignacion::ARCHIVO_MOVIMIENTOS = "movimientos.txt";
const string GestorAsignacion::ARCHIVO_ASISTENCIAS = "asistencias.txt";
const string GestorAsignacion::ARCHIVO_CAMPUS = "campus.txt";
const string GestorAsignacion::ARCHIVO_FERIADOS = "feriados.txt";
const string GestorAsignacion::ARCHIVO_FERIADOS_EXTRA = "feriados_extra.txt";

GestorAsignacion::GestorAsignacion() {
    puntoReferencial = "";
    ultimoNrc = 0;
    ultimoProfesor = 0;
    mensaje = "";
}

string GestorAsignacion::getMensaje() const { return mensaje; }

// ============================================================================
//                                ASIGNATURAS
// ============================================================================

int GestorAsignacion::totalAsignaturas() const { return asignaturas.getCantidad(); }

// BUSQUEDA BINARIA: se pasan las asignaturas a un arreglo, se ordenan por
// codigo (QuickSort) y la binaria recursiva parte el arreglo a la mitad en
// cada paso. La clave es el codigo como numero ("06" -> 6).
Asignatura* GestorAsignacion::buscarAsignatura(string codigo) const {
    int n = asignaturas.getCantidad();
    if (n == 0 || !Validador::esCodigo(codigo, 2)) return nullptr;
    Asignatura** arreglo = new Asignatura*[n];
    int i = 0;
    asignaturas.recorrerAdelante([&](Asignatura& a) { *(arreglo + i++) = &a; });
    quickSort(arreglo, n, [](Asignatura* a, Asignatura* b) { return (*a).getCodigo() < (*b).getCodigo(); });

    auto clave = [](Asignatura* a) { return stoi((*a).getCodigo()); };
    int pos = binariaRecursiva(arreglo, 0, n - 1, stoi(codigo), clave);
    Asignatura* encontrada = pos == -1 ? nullptr : *(arreglo + pos);
    delete[] arreglo;
    return encontrada;
}

int GestorAsignacion::nrcsDeAsignatura(const string& codAsig) const {
    int total = 0;
    nrcs.recorrerAdelante([&](const Nrc& n) { if (n.getCodigoAsignatura() == codAsig) total++; });
    return total;
}

string GestorAsignacion::nombreAsignaturaDe(const Nrc& n) const {
    Asignatura* a = buscarAsignatura(n.getCodigoAsignatura());
    return a == nullptr ? "(asignatura " + n.getCodigoAsignatura() + ")" : (*a).getNombre();
}

void GestorAsignacion::listarAsignaturas() const {
    if (asignaturas.estaVacia()) {
        cout << "No hay asignaturas. Revise el archivo " << ARCHIVO_ASIGNATURAS << "." << endl;
        return;
    }
    cout << "Asignaturas (leidas de " << ARCHIVO_ASIGNATURAS << "):" << endl;
    cout << "   Cod  Asignatura                      Ref.    Dias  NRCs" << endl;
    asignaturas.recorrerAdelante([&](const Asignatura& a) {
        cout << "   " << a.getCodigo() << "   " << left << setw(32) << a.getNombre() << setw(8)
             << (a.getReferencia() == "" ? "-" : a.getReferencia()) << setw(6) << codigoDias(a.getDias()) << right
             << nrcsDeAsignatura(a.getCodigo()) << endl;
    });
    cout << "Dias: LMV = lunes, miercoles y viernes | MJ = martes y jueves" << endl;
    cout << "Total: " << asignaturas.getCantidad() << " asignaturas." << endl;
}

bool GestorAsignacion::consultarAsignatura(string codigo) const {
    Asignatura* a = buscarAsignatura(codigo);
    if (a == nullptr) {
        cout << "[X] No existe la asignatura " << codigo << "." << endl;
        return false;
    }
    cout << "Asignatura: " << *a << endl;
    int total = nrcsDeAsignatura(codigo);
    if (total == 0) {
        cout << "   (todavia no tiene NRCs generados)" << endl;
        return true;
    }
    Nrc** arreglo = new Nrc*[total];
    int i = 0;
    nrcs.recorrerAdelante([&](Nrc& n) { if (n.getCodigoAsignatura() == codigo) *(arreglo + i++) = &n; });
    imprimirTablaNrcs(arreglo, total);
    delete[] arreglo;
    return true;
}

// Muestra las 7 franjas y cuantos NRCs (paralelos) tiene ya la materia en cada una (con hash)
void GestorAsignacion::mostrarFranjasDeAsignatura(string codAsig) const {
    Asignatura* a = buscarAsignatura(codAsig);
    cout << "Franjas" << (a == nullptr ? "" : " (los NRCs se dictan " + textoDias((*a).getDias()) + ")") << ":" << endl;
    for (int f = 1; f <= TOTAL_FRANJAS; f++) {
        int total = nrcsDeAsignaturaEnFranja(codAsig, franjaDesdeNumero(f));
        cout << "   " << textoFranja(franjaDesdeNumero(f))
             << (total == 0 ? "  sin NRCs" : "  ya tiene " + to_string(total) + " NRC(s)") << endl;
    }
}

// ============================================================================
//                                    NRCs
// ============================================================================

int GestorAsignacion::totalNrcs() const { return nrcs.getCantidad(); }

// Hash "asignatura|franja" -> cuantos NRCs tiene, armado con la lista de NRCs.
// Una materia puede tener varios paralelos en la misma franja (ej. 5 NRCs de 07-09).
int GestorAsignacion::nrcsDeAsignaturaEnFranja(const string& codAsig, Franja f) const {
    int tam = tamanioHash(nrcs.getCantidad());
    string* claves;
    int* valores;
    crearHash(claves, valores, tam);
    nrcs.recorrerAdelante([&](const Nrc& n) {
        string clave = n.getCodigoAsignatura() + "|" + to_string((int)n.getFranja());
        int* cuenta = buscarHash(claves, valores, tam, clave);
        if (cuenta == nullptr) insertarHash(claves, valores, tam, clave, 1);
        else (*cuenta)++;
    });
    int* encontrado = buscarHash(claves, valores, tam, codAsig + "|" + to_string((int)f));
    int total = encontrado == nullptr ? 0 : *encontrado;
    liberarHash(claves, valores);
    return total;
}

// El codigo es SECUENCIAL: el ultimo generado + 1, con 4 digitos (0001, 0002...)
bool GestorAsignacion::generarNrc(string codAsig, int franja) {
    Asignatura* a = buscarAsignatura(codAsig);
    if (a == nullptr) {
        mensaje = "No existe la asignatura " + codAsig + ".";
        return false;
    }
    if (!esFranjaValida(franja)) {
        mensaje = "La franja debe estar entre 1 y 7.";
        return false;
    }
    Franja f = franjaDesdeNumero(franja);   // puede repetirse: varios paralelos en la misma franja
    if (ultimoNrc >= 9999) {
        mensaje = "Se llego al maximo de NRCs (9999).";
        return false;
    }
    string codigo = Validador::conCeros(ultimoNrc + 1, 4);
    string descripcion = ((*a).getReferencia() == "" ? (*a).getNombre() : "Ref. " + (*a).getReferencia()) +
                         " - " + codigoDias((*a).getDias()) + " " + inicioDeFranja(f).texto() + " a " +
                         finDeFranja(f).texto();
    Nrc nuevo(codigo, descripcion, codAsig, f, (*a).getDias());   // los dias salen de la asignatura
    if (!nuevo.datosCompletos()) {
        mensaje = "No se pudo generar el NRC.";
        return false;
    }
    nrcs.insertarFinal(nuevo);
    ultimoNrc++;
    mensaje = "NRC " + codigo + " generado: " + (*a).getNombre() + ", " + textoDias((*a).getDias()) + ", franja " +
              textoFranja(f) + ".";
    return true;
}

// BUSQUEDA BINARIA por codigo (igual que en las asignaturas)
Nrc* GestorAsignacion::buscarNrc(string codigo) const {
    int n = nrcs.getCantidad();
    if (n == 0 || !Validador::esCodigo(codigo, 4)) return nullptr;
    Nrc** arreglo = new Nrc*[n];
    int i = 0;
    nrcs.recorrerAdelante([&](Nrc& x) { *(arreglo + i++) = &x; });
    quickSort(arreglo, n, [](Nrc* a, Nrc* b) { return (*a).getCodigo() < (*b).getCodigo(); });

    auto clave = [](Nrc* x) { return stoi((*x).getCodigo()); };
    int pos = binariaRecursiva(arreglo, 0, n - 1, stoi(codigo), clave);
    Nrc* encontrado = pos == -1 ? nullptr : *(arreglo + pos);
    delete[] arreglo;
    return encontrado;
}

string GestorAsignacion::estadoNrc(const string& codNrc) const {
    const Movimiento* m = movimientoDeNrc(codNrc);
    if (m == nullptr) return "Libre";
    Profesor* p = buscarProfesor((*m).getCodigoProfesor());
    return "Ocupado por " + (*m).getCodigoProfesor() + (p == nullptr ? "" : " " + (*p).nombreCompleto());
}

void GestorAsignacion::imprimirTablaNrcs(Nrc** arreglo, int n) const {
    cout << "   NRC   Asignatura                  Dias  Franja               Estado" << endl;
    for (int i = 0; i < n; i++) {
        const Nrc& x = *(*(arreglo + i));
        cout << "   " << x.getCodigo() << "  " << left << setw(28) << nombreAsignaturaDe(x).substr(0, 27)
             << setw(6) << codigoDias(x.getDias()) << setw(21) << textoFranja(x.getFranja()) << right
             << estadoNrc(x.getCodigo()) << endl;
    }
}

// 1 = por codigo (orden de la lista), 2 = por asignatura y franja (ShellSort),
// 3 = por franja y asignatura (QuickSort)
void GestorAsignacion::listarNrcs(int orden) const {
    int n = nrcs.getCantidad();
    if (n == 0) {
        cout << "Todavia no se han generado NRCs." << endl;
        return;
    }
    Nrc** arreglo = new Nrc*[n];
    int i = 0;
    nrcs.recorrerAdelante([&](Nrc& x) { *(arreglo + i++) = &x; });
    if (orden == 2) {
        shellSort(arreglo, n, [](Nrc* a, Nrc* b) {
            if ((*a).getCodigoAsignatura() != (*b).getCodigoAsignatura()) return (*a).getCodigoAsignatura() < (*b).getCodigoAsignatura();
            return (*a).getFranja() < (*b).getFranja();
        });
        cout << "NRCs ordenados por asignatura (ShellSort):" << endl;
    } else if (orden == 3) {
        quickSort(arreglo, n, [](Nrc* a, Nrc* b) {
            if ((*a).getFranja() != (*b).getFranja()) return (*a).getFranja() < (*b).getFranja();
            return (*a).getCodigo() < (*b).getCodigo();
        });
        cout << "NRCs ordenados por franja (QuickSort):" << endl;
    } else {
        cout << "NRCs por codigo:" << endl;
    }
    imprimirTablaNrcs(arreglo, n);
    cout << "Total: " << n << " NRCs." << endl;
    delete[] arreglo;
}

// La tabla que ve el docente antes de escoger: por asignatura y franja
void GestorAsignacion::mostrarNrcsDisponibles() const {
    listarNrcs(2);
}

// ============================================================================
//                                 PROFESORES
// ============================================================================

int GestorAsignacion::totalProfesores() const { return profesores.getCantidad(); }

bool GestorAsignacion::existeCedula(string ced) const {
    return profesores.buscar([&](const Profesor& p) { return p.getCedula() == ced; }) != nullptr;
}

// El codigo es automatico y secuencial: 0001, 0002...
bool GestorAsignacion::registrarProfesor(string ced, string nom, string ape) {
    if (existeCedula(ced)) {
        mensaje = "Ya existe un profesor con la cedula " + ced + ".";
        return false;
    }
    if (ultimoProfesor >= 9999) {
        mensaje = "Se llego al maximo de profesores (9999).";
        return false;
    }
    string codigo = Validador::conCeros(ultimoProfesor + 1, 4);
    Profesor nuevo(codigo, ced, nom, ape);   // los setters validan cada dato
    if (!nuevo.datosCompletos()) {
        mensaje = "Datos invalidos: revise la cedula, el nombre y el apellido.";
        return false;
    }
    profesores.insertarFinal(nuevo);
    ultimoProfesor++;
    mensaje = "Profesor " + nuevo.nombreCompleto() + " registrado con el codigo " + codigo +
              " (es su usuario para entrar como docente).";
    return true;
}

// Busqueda con HASH: tabla codigo -> profesor armada con la lista
Profesor* GestorAsignacion::buscarProfesor(string codigo) const {
    int tam = tamanioHash(profesores.getCantidad());
    string* claves;
    Profesor** valores;
    crearHash(claves, valores, tam);
    profesores.recorrerAdelante([&](Profesor& p) { insertarHash(claves, valores, tam, p.getCodigo(), &p); });
    Profesor** encontrado = buscarHash(claves, valores, tam, codigo);
    Profesor* p = encontrado == nullptr ? nullptr : *encontrado;
    liberarHash(claves, valores);
    return p;
}

// Validacion 1 del ingeniero: con el codigo se ven los datos y sus NRCs
bool GestorAsignacion::mostrarProfesor(string codigo) const {
    Profesor* p = buscarProfesor(codigo);
    if (p == nullptr) {
        cout << "[X] No existe un profesor con el codigo " << codigo << "." << endl;
        return false;
    }
    cout << "Codigo  : " << (*p).getCodigo() << endl;
    cout << "Nombre  : " << (*p).nombreCompleto() << endl;
    cout << "Cedula  : " << (*p).getCedula() << endl;
    cout << "NRCs    : " << (*p).getNumNrcs() << " de " << Profesor::MAX_NRCS << endl;
    for (int i = 0; i < (*p).getNumNrcs(); i++) {
        Nrc* n = buscarNrc((*p).getNrc(i));
        if (n == nullptr) continue;
        cout << "   NRC " << (*n).getCodigo() << " | " << left << setw(28) << nombreAsignaturaDe(*n) << right
             << " | " << left << setw(3) << codigoDias((*n).getDias()) << right << " | Franja "
             << textoFranja((*n).getFranja()) << endl;
    }
    if ((*p).getNumNrcs() == 0) cout << "   (todavia no tiene NRCs)" << endl;
    return true;
}

// Sus NRCs quedan libres solos: el estado de un NRC sale de los movimientos
bool GestorAsignacion::eliminarProfesor(string codigo) {
    Profesor* p = buscarProfesor(codigo);
    if (p == nullptr) {
        mensaje = "No existe un profesor con el codigo " + codigo + ".";
        return false;
    }
    string nombre = (*p).nombreCompleto();
    int movs = movimientos.eliminarSi([&](const Movimiento& m) { return m.getCodigoProfesor() == codigo; });
    int asis = asistencias.eliminarSi([&](const Asistencia& a) { return a.getCodigoProfesor() == codigo; });
    profesores.eliminarSi([&](const Profesor& x) { return x.getCodigo() == codigo; });   // p ya no sirve
    mensaje = "Profesor " + nombre + " eliminado: se liberaron " + to_string(movs) + " NRC(s) y se borraron " +
              to_string(asis) + " asistencia(s).";
    return true;
}

void GestorAsignacion::listarProfesores(bool alReves) const {
    if (profesores.estaVacia()) {
        cout << "No hay profesores registrados." << endl;
        return;
    }
    auto imprimir = [&](const Profesor& p) { cout << "   " << p << endl; };
    if (alReves) profesores.recorrerAtras(imprimir);
    else profesores.recorrerAdelante(imprimir);
    cout << "Total (contado recursivamente): " << profesores.contarRecursivo() << " profesores." << endl;
}

// Copia los punteros a un arreglo dinamico, lo ordena con ShellSort y lo imprime
void GestorAsignacion::listarPorApellido() const {
    int n = profesores.getCantidad();
    if (n == 0) {
        cout << "No hay profesores registrados." << endl;
        return;
    }
    const Profesor** arreglo = new const Profesor*[n];
    int i = 0;
    profesores.recorrerAdelante([&](const Profesor& p) { *(arreglo + i++) = &p; });
    shellSort(arreglo, n, [](const Profesor* a, const Profesor* b) { return *a < *b; });

    cout << "Profesores ordenados por apellido (ShellSort):" << endl;
    for (int k = 0; k < n; k++) {
        const Profesor& p = *(*(arreglo + k));
        cout << setw(5) << k + 1 << ") " << left << setw(30) << p.nombreCompleto() << right
             << p.getCodigo() << " | " << p.getNumNrcs() << " NRC(s)" << endl;
    }
    delete[] arreglo;
}

// ARBOL: pasa los profesores a un arreglo, lo ordena por apellido (ShellSort)
// y arma el arbol balanceado. Devuelve la raiz (nullptr si no hay profesores).
NodoArbol<const Profesor*>* GestorAsignacion::armarArbolPorApellido() const {
    int n = profesores.getCantidad();
    if (n == 0) return nullptr;
    const Profesor** arreglo = new const Profesor*[n];
    int i = 0;
    profesores.recorrerAdelante([&](const Profesor& p) { *(arreglo + i++) = &p; });
    shellSort(arreglo, n, [](const Profesor* a, const Profesor* b) {
        return Validador::aMayusculas((*a).getApellido()) < Validador::aMayusculas((*b).getApellido());
    });
    NodoArbol<const Profesor*>* raiz = construirArbol(arreglo, 0, n - 1);
    delete[] arreglo;   // el arbol ya tiene sus propios nodos
    return raiz;
}

void GestorAsignacion::buscarPorApellido(string apellido) const {
    NodoArbol<const Profesor*>* raiz = armarArbolPorApellido();
    if (raiz == nullptr) {
        cout << "No hay profesores registrados." << endl;
        return;
    }
    string buscado = Validador::aMayusculas(apellido);
    NodoArbol<const Profesor*>* encontrado = buscarEnArbol(raiz, [&](const Profesor* p) {
        string ape = Validador::aMayusculas((*p).getApellido());
        if (buscado < ape) return -1;
        if (buscado > ape) return 1;
        return 0;
    });
    if (encontrado == nullptr) cout << "[X] No hay un profesor con el apellido " << apellido << "." << endl;
    else cout << *(*encontrado).dato << endl;
    liberarArbol(raiz);
}

// ============================================================================
//                         ASIGNACION (MOVIMIENTOS)
// ============================================================================

// Hash NRC -> movimiento: dice que profesor tiene el NRC
const Movimiento* GestorAsignacion::movimientoDeNrc(const string& codNrc) const {
    int tam = tamanioHash(movimientos.getCantidad());
    string* claves;
    const Movimiento** valores;
    crearHash(claves, valores, tam);
    movimientos.recorrerAdelante([&](const Movimiento& m) { insertarHash(claves, valores, tam, m.getCodigoNrc(), &m); });
    const Movimiento** encontrado = buscarHash(claves, valores, tam, codNrc);
    const Movimiento* m = encontrado == nullptr ? nullptr : *encontrado;
    liberarHash(claves, valores);
    return m;
}

// Hash "profesor|dias|franja" -> movimiento: dice si el profesor ya tiene esa franja esos dias
const Movimiento* GestorAsignacion::movimientoEnFranja(const string& codProf, Dias d, Franja f) const {
    int tam = tamanioHash(movimientos.getCantidad());
    string* claves;
    const Movimiento** valores;
    crearHash(claves, valores, tam);
    movimientos.recorrerAdelante([&](const Movimiento& m) {
        insertarHash(claves, valores, tam, m.claveProfesorFranja(), &m);
    });
    const Movimiento** encontrado = buscarHash(claves, valores, tam, Movimiento::generarClave(codProf, d, f));
    const Movimiento* m = encontrado == nullptr ? nullptr : *encontrado;
    liberarHash(claves, valores);
    return m;
}

// Las validaciones del ingeniero, en orden. Deja el motivo en "mensaje".
bool GestorAsignacion::validarAsignacion(Profesor* p, Nrc* n) {
    if (p == nullptr) {
        mensaje = "No existe ese profesor.";
        return false;
    }
    if (n == nullptr) {
        mensaje = "No existe ese NRC.";
        return false;
    }
    const Movimiento* dueno = movimientoDeNrc((*n).getCodigo());   // hash NRC -> movimiento
    if (dueno != nullptr) {
        if ((*dueno).getCodigoProfesor() == (*p).getCodigo()) {
            mensaje = "El NRC " + (*n).getCodigo() + " ya esta asignado a usted.";
        } else {
            Profesor* otro = buscarProfesor((*dueno).getCodigoProfesor());
            mensaje = "NRC ya ocupado por otro profesor (" + (*dueno).getCodigoProfesor() +
                      (otro == nullptr ? "" : " " + (*otro).nombreCompleto()) + ").";
        }
        return false;
    }
    if (!(*p).tieneCupo()) {
        mensaje = "Ya tiene el maximo de " + to_string(Profesor::MAX_NRCS) + " NRCs.";
        return false;
    }
    // hash profesor|dias|franja: solo choca si es la misma franja en los mismos dias
    const Movimiento* choque = movimientoEnFranja((*p).getCodigo(), (*n).getDias(), (*n).getFranja());
    if (choque != nullptr) {
        Nrc* ocupado = buscarNrc((*choque).getCodigoNrc());
        mensaje = "Ya esta asignado en la franja " + textoFranja((*n).getFranja()) + " de " +
                  codigoDias((*n).getDias()) + " con el NRC " +
                  (*choque).getCodigoNrc() + (ocupado == nullptr ? "" : " (" + nombreAsignaturaDe(*ocupado) + ")") + ".";
        return false;
    }
    return true;
}

// Solo asigna y genera el movimiento (no se edita). La fecha es la del sistema.
bool GestorAsignacion::asignarNrc(string codProf, string codNrc, Hora horaRegistro) {
    Profesor* p = buscarProfesor(codProf);
    Nrc* n = buscarNrc(codNrc);
    if (!validarAsignacion(p, n)) return false;
    Movimiento m(codProf, codNrc, (*n).getFranja(), (*n).getDias(), Fecha::hoy(), horaRegistro);
    movimientos.insertarFinal(m);
    (*p).agregarNrc(codNrc);
    mensaje = "Asignado: NRC " + codNrc + " (" + nombreAsignaturaDe(*n) + ", " + codigoDias((*n).getDias()) +
              ", franja " + textoFranja((*n).getFranja()) +
              ") a " + (*p).nombreCompleto() + ". Registrado el " + m.getFecha().texto() + " a las " +
              horaRegistro.texto() + ".";
    return true;
}

void GestorAsignacion::mostrarMovimientos() const {
    if (movimientos.estaVacia()) {
        cout << "No hay movimientos registrados." << endl;
        return;
    }
    movimientos.recorrerAdelante([&](const Movimiento& m) {
        Profesor* p = buscarProfesor(m.getCodigoProfesor());
        Nrc* n = buscarNrc(m.getCodigoNrc());
        cout << "   " << m << " | " << (p ? (*p).nombreCompleto() : "") << " | " << (n ? nombreAsignaturaDe(*n) : "") << endl;
    });
    cout << "Total: " << movimientos.getCantidad() << " movimientos." << endl;
}

// Con el hash "profesor|dias|franja" se consultan las 7 franjas de LMV y de MJ
bool GestorAsignacion::movimientosDeProfesor(string codProf) const {
    Profesor* p = buscarProfesor(codProf);
    if (p == nullptr) {
        cout << "[X] No existe un profesor con el codigo " << codProf << "." << endl;
        return false;
    }
    cout << "Movimientos de " << (*p).nombreCompleto() << " (consultados con hash profesor|dias|franja):" << endl;
    int total = 0;
    for (int d = 1; d <= TOTAL_DIAS; d++)
        for (int f = 1; f <= TOTAL_FRANJAS; f++) {
            const Movimiento* m = movimientoEnFranja(codProf, diasDesdeNumero(d), franjaDesdeNumero(f));
            if (m == nullptr) continue;
            Nrc* n = buscarNrc((*m).getCodigoNrc());
            cout << "   " << *m << " | " << (n ? nombreAsignaturaDe(*n) : "") << endl;
            total++;
        }
    if (total == 0) cout << "   (sin movimientos)" << endl;
    return true;
}

// "Que NRCs hay en la franja 3?"
// 1) se arma un arreglo con todos los NRCs   2) se ordena por franja con QuickSort
// 3) con busqueda binaria se encuentran los limites del grupo de esa franja
void GestorAsignacion::reporteNrcsPorFranja(int franja) const {
    int total = nrcs.getCantidad();
    if (total == 0) {
        cout << "Todavia no se han generado NRCs." << endl;
        return;
    }
    Nrc** arreglo = new Nrc*[total];
    int i = 0;
    nrcs.recorrerAdelante([&](Nrc& n) { *(arreglo + i++) = &n; });
    quickSort(arreglo, total, [](Nrc* a, Nrc* b) {
        if ((*a).getFranja() != (*b).getFranja()) return (*a).getFranja() < (*b).getFranja();
        return (*a).getCodigo() < (*b).getCodigo();
    });
    auto clave = [](Nrc* n) { return (int)(*n).getFranja(); };

    cout << "Franja " << textoFranja(franjaDesdeNumero(franja)) << ":" << endl;
    if (binariaRecursiva(arreglo, 0, total - 1, franja, clave) == -1) {   // hay al menos uno?
        cout << "No hay NRCs en esa franja." << endl;
        delete[] arreglo;
        return;
    }
    int desde = primeraPosicion(arreglo, total, franja, clave);
    int hasta = posicionDespues(arreglo, total, franja, clave);
    imprimirTablaNrcs(arreglo + desde, hasta - desde);
    cout << "Encontrados: " << (hasta - desde) << endl;
    delete[] arreglo;
}

// ============================================================================
//                              HORARIO SEMANAL
// ============================================================================

// Cada NRC se vuelve un bloque por cada dia en que se dicta:
//   LMV franja 1 -> lunes, miercoles y viernes de 07:00 a 09:00
//   MJ  franja 2 -> martes y jueves de 09:00 a 11:00
// codProf "" = todos los NRCs (con el profesor que lo tiene o "libre").
void GestorAsignacion::armarHorario(ListaDoble<BloqueHorario>& bloques, string codProf) const {
    Profesor* p = codProf == "" ? nullptr : buscarProfesor(codProf);
    nrcs.recorrerAdelante([&](const Nrc& n) {
        string detalle = "NRC " + n.getCodigo();
        if (p != nullptr) {
            if (!(*p).tieneNrc(n.getCodigo())) return;
        } else {
            const Movimiento* m = movimientoDeNrc(n.getCodigo());
            detalle += m == nullptr ? " libre" : " Prof " + (*m).getCodigoProfesor();   // cabe en la columna
        }
        string titulo = Validador::aMayusculas(nombreAsignaturaDe(n));
        int color = Validador::esEntero(n.getCodigoAsignatura()) ? stoi(n.getCodigoAsignatura()) - 1 : 0;
        for (int d = 1; d <= DIAS_SEMANA_CLASE; d++)
            if (seDictaEl(n.getDias(), d)) bloques.insertarFinal(BloqueHorario(d, n.getFranja(), titulo, detalle, color));
    });
}

// Cuadricula en consola: una fila por franja (de la primera a la ultima con
// clases) y una columna por dia. Si en una celda hay varias clases, van una
// debajo de otra (materia y luego NRC).
void GestorAsignacion::imprimirHorario(const ListaDoble<BloqueHorario>& bloques) const {
    const int ANCHO = 21;
    int fMin = TOTAL_FRANJAS, fMax = 1;
    bloques.recorrerAdelante([&](const BloqueHorario& b) {
        if ((int)b.franja < fMin) fMin = (int)b.franja;
        if ((int)b.franja > fMax) fMax = (int)b.franja;
    });
    // El bloque numero "k" (0, 1, 2...) de esa celda, o nullptr si no hay tantos
    auto bloqueEn = [&](int dia, int franja, int k) -> const BloqueHorario* {
        const BloqueHorario* encontrado = nullptr;
        int vistos = 0;
        bloques.recorrerAdelante([&](const BloqueHorario& b) {
            if (b.diaSemana == dia && (int)b.franja == franja && vistos++ == k) encontrado = &b;
        });
        return encontrado;
    };
    auto separador = [&]() {
        cout << "  +-------------";
        for (int d = 1; d <= DIAS_SEMANA_CLASE; d++) cout << "+" << string(ANCHO, '-');
        cout << "+" << endl;
    };

    separador();
    cout << "  | " << left << setw(12) << "Hora";
    for (int d = 1; d <= DIAS_SEMANA_CLASE; d++) cout << "| " << setw(ANCHO - 1) << nombreDiaSemana(d);
    cout << "|" << right << endl;
    separador();
    for (int f = fMin; f <= fMax; f++) {
        int filas = 1;   // la celda con mas clases define cuantas lineas ocupa la franja
        for (int d = 1; d <= DIAS_SEMANA_CLASE; d++) {
            int k = 0;
            while (bloqueEn(d, f, k) != nullptr) k++;
            if (k > filas) filas = k;
        }
        for (int linea = 0; linea < 2 * filas; linea++) {
            Franja fr = franjaDesdeNumero(f);
            string hora = linea == 0 ? inicioDeFranja(fr).texto() + " -" : (linea == 1 ? finDeFranja(fr).texto() : "");
            cout << "  | " << left << setw(12) << hora;
            for (int d = 1; d <= DIAS_SEMANA_CLASE; d++) {
                const BloqueHorario* b = bloqueEn(d, f, linea / 2);
                string texto = b == nullptr ? "" : (linea % 2 == 0 ? (*b).titulo : (*b).detalle);
                cout << "| " << setw(ANCHO - 1) << texto.substr(0, ANCHO - 2);
            }
            cout << "|" << right << endl;
        }
        separador();
    }
}

bool GestorAsignacion::mostrarHorarioProfesor(string codProf) {
    Profesor* p = buscarProfesor(codProf);
    if (p == nullptr) {
        cout << "[X] No existe un profesor con el codigo " << codProf << "." << endl;
        return false;
    }
    ListaDoble<BloqueHorario> bloques;
    armarHorario(bloques, codProf);
    cout << "Horario semanal de " << (*p).nombreCompleto() << ":" << endl;
    if (bloques.estaVacia()) {
        cout << "   (todavia no tiene NRCs)" << endl;
        return true;
    }
    imprimirHorario(bloques);
    Ventana::mostrarHorario(bloques, "Horario semanal de " + (*p).nombreCompleto());
    return true;
}

void GestorAsignacion::mostrarHorarioGeneral() {
    ListaDoble<BloqueHorario> bloques;
    armarHorario(bloques, "");
    if (bloques.estaVacia()) {
        cout << "Todavia no se han generado NRCs." << endl;
        return;
    }
    cout << "Horario semanal de todos los NRCs:" << endl;
    imprimirHorario(bloques);
    Ventana::mostrarHorario(bloques, "Horario semanal de todos los NRCs");
}

// ============================================================================
//                                 ASISTENCIA
// ============================================================================

// Revisa con el CalendarioLaboral que hoy se trabaje. Si no, explica por que.
bool GestorAsignacion::hoyEsLaborable(const string& hoy) {
    Fecha f(hoy);
    Feriado feriado;
    if (CalendarioLaboral::buscarFeriado(f, feriado))
        mensaje = "Hoy es feriado (" + feriado.getNombre() + "): no se puede registrar asistencia.";
    else if (f.esFinDeSemana())
        mensaje = "Hoy es " + f.nombreDia() + ": no se labora en la universidad.";
    else
        return true;
    mensaje += " El proximo dia laborable es el " + CalendarioLaboral::siguienteLaborable(f).textoConDia() + ".";
    return false;
}

// Hash "profesor|fecha|nrc" -> asistencia armado con el historial
Asistencia* GestorAsignacion::buscarAsistencia(const string& clave) const {
    int tam = tamanioHash(asistencias.getCantidad());
    string* claves;
    Asistencia** valores;
    crearHash(claves, valores, tam);
    asistencias.recorrerAdelante([&](Asistencia& a) { insertarHash(claves, valores, tam, a.clave(), &a); });
    Asistencia** encontrada = buscarHash(claves, valores, tam, clave);
    Asistencia* a = encontrada == nullptr ? nullptr : *encontrada;
    liberarHash(claves, valores);
    return a;
}

// La entrada se acepta desde el inicio de la franja de uno de sus NRCs hasta 10 min despues
bool GestorAsignacion::marcarEntrada(string codProf, Hora h) {
    Profesor* p = buscarProfesor(codProf);
    if (p == nullptr) {
        mensaje = "No existe un profesor con ese codigo.";
        return false;
    }
    string hoy = Validador::fechaHoy();
    if (!hoyEsLaborable(hoy)) return false;
    Hora ahora = Hora::horaActual();
    if (h > ahora) {
        mensaje = "La hora " + h.texto() + " todavia no llega (son las " + ahora.texto() + ").";
        return false;
    }
    int diaHoy = Validador::diaDeLaSemana(hoy);   // 1 = lunes ... 5 = viernes
    Nrc* clase = nullptr;
    Nrc* otroDia = nullptr;   // NRC con esa hora pero que no se dicta hoy
    for (int i = 0; i < (*p).getNumNrcs() && clase == nullptr; i++) {
        Nrc* n = buscarNrc((*p).getNrc(i));
        if (n == nullptr || !permiteEntrada((*n).getFranja(), h)) continue;
        if (seDictaEl((*n).getDias(), diaHoy)) clase = n;
        else if (otroDia == nullptr) otroDia = n;
    }
    if (clase == nullptr) {
        Franja f = franjaQueContiene(h);
        if (otroDia != nullptr)
            mensaje = "Entrada rechazada: hoy es " + nombreDiaSemana(diaHoy) + " y el NRC " + (*otroDia).getCodigo() +
                      " (" + nombreAsignaturaDe(*otroDia) + ") se dicta " + textoDias((*otroDia).getDias()) + ".";
        else if (f != SIN_FRANJA && movimientoEnFranja(codProf, diasDelDia(diaHoy), f) != nullptr)
            mensaje = "Entrada rechazada: llego tarde. La entrada de la franja " + to_string((int)f) +
                      " se cerro a las " + (inicioDeFranja(f) + TOLERANCIA).texto() + ".";
        else
            mensaje = "Entrada rechazada: no tiene ningun NRC que inicie a esa hora.";
        return false;
    }
    if (buscarAsistencia(Asistencia::generarClave(codProf, hoy, (*clase).getCodigo())) != nullptr) {
        mensaje = "Ya se registro la entrada del NRC " + (*clase).getCodigo() + " hoy.";
        return false;
    }
    Asistencia nueva(codProf, (*clase).getCodigo(), hoy, (*clase).getFranja());
    nueva.marcarEntrada(h);
    asistencias.insertarFinal(nueva);
    mensaje = "Entrada registrada: " + (*p).nombreCompleto() + ", NRC " + (*clase).getCodigo() + " (" +
              nombreAsignaturaDe(*clase) + ") a las " + h.texto() + ".";
    return true;
}

// La salida se acepta desde 10 min antes del fin de la franja hasta el fin
bool GestorAsignacion::marcarSalida(string codProf, Hora h) {
    Profesor* p = buscarProfesor(codProf);
    if (p == nullptr) {
        mensaje = "No existe un profesor con ese codigo.";
        return false;
    }
    string hoy = Validador::fechaHoy();
    if (!hoyEsLaborable(hoy)) return false;
    Hora ahora = Hora::horaActual();
    if (h > ahora) {
        mensaje = "La hora " + h.texto() + " todavia no llega (son las " + ahora.texto() + ").";
        return false;
    }
    int diaHoy = Validador::diaDeLaSemana(hoy);
    Nrc* clase = nullptr;
    Nrc* otroDia = nullptr;
    for (int i = 0; i < (*p).getNumNrcs() && clase == nullptr; i++) {
        Nrc* n = buscarNrc((*p).getNrc(i));
        if (n == nullptr || !permiteSalida((*n).getFranja(), h)) continue;
        if (seDictaEl((*n).getDias(), diaHoy)) clase = n;
        else if (otroDia == nullptr) otroDia = n;
    }
    if (clase == nullptr) {
        Franja f = franjaQueContiene(h);
        if (otroDia != nullptr)
            mensaje = "Salida rechazada: hoy es " + nombreDiaSemana(diaHoy) + " y el NRC " + (*otroDia).getCodigo() +
                      " (" + nombreAsignaturaDe(*otroDia) + ") se dicta " + textoDias((*otroDia).getDias()) + ".";
        else if (f != SIN_FRANJA && movimientoEnFranja(codProf, diasDelDia(diaHoy), f) != nullptr)
            mensaje = "Salida rechazada: aun es temprano. La salida de la franja " + to_string((int)f) +
                      " se habilita a las " + (finDeFranja(f) - TOLERANCIA).texto() + ".";
        else
            mensaje = "Salida rechazada: no tiene ningun NRC que termine a esa hora.";
        return false;
    }
    Asistencia* a = buscarAsistencia(Asistencia::generarClave(codProf, hoy, (*clase).getCodigo()));   // con hash
    if (a == nullptr || !(*a).tieneEntrada()) {
        mensaje = "Salida rechazada: no marco la entrada del NRC " + (*clase).getCodigo() + " hoy.";
        return false;
    }
    if ((*a).tieneSalida()) {
        mensaje = "Ya se registro la salida del NRC " + (*clase).getCodigo() + " hoy.";
        return false;
    }
    (*a).marcarSalida(h);
    mensaje = "Salida registrada: " + (*p).nombreCompleto() + ", NRC " + (*clase).getCodigo() + " a las " + h.texto() + ".";
    return true;
}

void GestorAsignacion::mostrarHistorial() const {
    if (asistencias.estaVacia()) {
        cout << "No hay asistencias registradas." << endl;
        return;
    }
    int sinSalida = 0;
    asistencias.recorrerAdelante([&](const Asistencia& a) {
        Profesor* p = buscarProfesor(a.getCodigoProfesor());
        cout << "   " << a << " | " << a.getCodigoProfesor() << " " << (p ? (*p).nombreCompleto() : "") << endl;
        if (!a.tieneSalida()) sinSalida++;
    });
    cout << "Total: " << asistencias.getCantidad() << " asistencias (" << sinSalida << " sin salida)." << endl;
}

void GestorAsignacion::mostrarHistorialDe(string codProf) const {
    Profesor* p = buscarProfesor(codProf);
    if (p == nullptr) {
        cout << "No existe un profesor con ese codigo." << endl;
        return;
    }
    cout << "Asistencias de " << (*p).nombreCompleto() << ":" << endl;
    int total = 0;
    asistencias.recorrerAdelante([&](const Asistencia& a) {
        if (a.getCodigoProfesor() != codProf) return;
        cout << "   " << a << endl;
        total++;
    });
    if (total == 0) cout << "   (sin asistencias)" << endl;
}

// ============================================================================
//                              GRAFO DE NRCs
// ============================================================================

// Vertices: cada asignatura, cada NRC y cada profesor con NRCs.
// Aristas:  asignatura -- NRC (el NRC pertenece a la materia)
//           NRC -- profesor  (el profesor tiene ese NRC)
// Los nombres van en mayusculas porque asi los busca Grafo.h.
void GestorAsignacion::armarGrafoNrc(ListaDoble<string>& vertices, ListaDoble<Camino>& aristas) const {
    asignaturas.recorrerAdelante([&](const Asignatura& a) {
        vertices.insertarFinal(Validador::aMayusculas(a.getNombre()));
    });
    nrcs.recorrerAdelante([&](const Nrc& n) {
        vertices.insertarFinal("NRC " + n.getCodigo());
        Asignatura* a = buscarAsignatura(n.getCodigoAsignatura());
        if (a != nullptr) aristas.insertarFinal(Camino(Validador::aMayusculas((*a).getNombre()), "NRC " + n.getCodigo(), 1));
    });
    profesores.recorrerAdelante([&](const Profesor& p) {
        if (p.getNumNrcs() == 0) return;
        vertices.insertarFinal("PROF " + p.getCodigo());
        for (int i = 0; i < p.getNumNrcs(); i++)
            aristas.insertarFinal(Camino("NRC " + p.getNrc(i), "PROF " + p.getCodigo(), 1));
    });
}

void GestorAsignacion::mostrarGrafoNrc() {
    if (nrcs.estaVacia()) {
        cout << "Todavia no se han generado NRCs." << endl;
        return;
    }
    cout << "Grafo de NRCs (lista de adyacencia): asignatura -- NRC -- profesor" << endl;
    asignaturas.recorrerAdelante([&](const Asignatura& a) {
        cout << "   " << a.getNombre() << ":";
        int total = 0;
        nrcs.recorrerAdelante([&](const Nrc& n) {
            if (n.getCodigoAsignatura() != a.getCodigo()) return;
            const Movimiento* m = movimientoDeNrc(n.getCodigo());
            cout << (total == 0 ? " " : ", ") << "NRC " << n.getCodigo() << " (" << codigoDias(n.getDias()) << " f"
                 << (int)n.getFranja() << ", "
                 << (m == nullptr ? "libre" : "PROF " + (*m).getCodigoProfesor()) << ")";
            total++;
        });
        if (total == 0) cout << " (sin NRCs)";
        cout << endl;
    });
    ListaDoble<string> vertices;
    ListaDoble<Camino> aristas;
    ListaDoble<Camino> ninguna;
    armarGrafoNrc(vertices, aristas);
    cout << "Vertices: " << vertices.getCantidad() << " | aristas: " << aristas.getCantidad() << endl;
    Ventana::mostrarGrafo(vertices, aristas, ninguna, "",
                          "Grafo de NRCs y matriz de adyacencia (1 = relacionados)", true, "");
}

// ============================================================================
//                            MAPA DEL CAMPUS (GRAFO)
// ============================================================================

const ListaDoble<string>& GestorAsignacion::getLugares() const { return lugares; }
const ListaDoble<Camino>& GestorAsignacion::getCaminos() const { return caminos; }
string GestorAsignacion::getPuntoReferencial() const { return puntoReferencial; }

bool GestorAsignacion::agregarLugar(string nombre) {
    nombre = Validador::aMayusculas(nombre);
    if (!Validador::esLugar(nombre)) {
        mensaje = "Nombre de lugar invalido.";
        return false;
    }
    if (existeLugar(lugares, nombre)) {
        mensaje = "El lugar " + nombre + " ya existe.";
        return false;
    }
    lugares.insertarFinal(nombre);
    mensaje = "Lugar " + nombre + " agregado. Conectelo con algun pasillo para poder llegar a el.";
    return true;
}

bool GestorAsignacion::conectarLugares(string a, string b, int metros) {
    a = Validador::aMayusculas(a);
    b = Validador::aMayusculas(b);
    if (!existeLugar(lugares, a) || !existeLugar(lugares, b)) {
        mensaje = "Los dos lugares deben existir en el mapa.";
        return false;
    }
    if (a == b) {
        mensaje = "No se puede conectar un lugar consigo mismo.";
        return false;
    }
    if (metros < 1 || metros > MAX_METROS) {
        mensaje = "La distancia debe estar entre 1 y " + to_string(MAX_METROS) + " metros.";
        return false;
    }
    if (estanConectados(caminos, a, b)) {
        mensaje = a + " y " + b + " ya estan conectados.";
        return false;
    }
    caminos.insertarFinal(Camino(a, b, metros));
    mensaje = "Pasillo " + a + " <-> " + b + " (" + to_string(metros) + " m) agregado.";
    return true;
}

void GestorAsignacion::mostrarMapa() const {
    if (lugares.estaVacia()) {
        cout << "El mapa esta vacio. Revise el archivo " << ARCHIVO_CAMPUS << "." << endl;
        return;
    }
    mostrarMapaCampus(lugares, caminos);
}

bool GestorAsignacion::mostrarDistanciasDesdeReferencia() {
    if (!existeLugar(lugares, puntoReferencial)) {
        mensaje = "El punto referencial no existe en el mapa.";
        return false;
    }
    mostrarDistancias(lugares, caminos, puntoReferencial);
    ListaDoble<Camino> rutas;   // cada lugar unido con el lugar desde donde se llega a el
    lugares.recorrerAdelante([&](const string& l) {
        string padre = padreEnArbolDeRutas(lugares, caminos, puntoReferencial, l);
        if (padre != "") rutas.insertarFinal(Camino(padre, l, 1));
    });
    Ventana::mostrarGrafo(lugares, caminos, rutas, puntoReferencial,
                          "Rutas mas cortas desde " + puntoReferencial, false, "m");
    return true;
}

bool GestorAsignacion::mostrarArbolDeRutas() {
    if (!existeLugar(lugares, puntoReferencial)) {
        mensaje = "El punto referencial no existe en el mapa.";
        return false;
    }
    dibujarArbolDeRutas(lugares, caminos, puntoReferencial);
    return true;
}

bool GestorAsignacion::abrirGrafoEnVentana() {
    if (lugares.estaVacia()) {
        mensaje = "El mapa no tiene lugares.";
        return false;
    }
    ListaDoble<Camino> ninguno;
    bool ok = Ventana::mostrarGrafo(lugares, caminos, ninguno, puntoReferencial,
                                    "Grafo del campus y matriz de adyacencia (metros, 0 = sin pasillo)", true, "m");
    if (!ok) mensaje = "No se pudo abrir la ventana.";
    return ok;
}

// ============================================================================
//                   CARGA DESDE ARCHIVOS (mismas validaciones)
// ============================================================================

const ListaDoble<Nrc>& GestorAsignacion::getNrcs() const { return nrcs; }
const ListaDoble<Profesor>& GestorAsignacion::getProfesores() const { return profesores; }
const ListaDoble<Movimiento>& GestorAsignacion::getMovimientos() const { return movimientos; }
const ListaDoble<Asistencia>& GestorAsignacion::getAsistencias() const { return asistencias; }

void GestorAsignacion::fijarReferenciaCargada(string lugar) {
    puntoReferencial = Validador::aMayusculas(lugar);
}

bool GestorAsignacion::restaurarAsignatura(string cod, string nom, string ref, Dias d) {
    Asignatura a(cod, nom, ref, d);
    if (!a.datosCompletos() || a.getReferencia() != ref) return false;
    if (buscarAsignatura(cod) != nullptr) return false;   // codigo repetido
    asignaturas.insertarFinal(a);
    return true;
}

// El codigo leido debe ser mayor que el ultimo, asi la secuencia sigue en orden
bool GestorAsignacion::restaurarNrc(string cod, string codAsig, int franja, string desc) {
    if (!Validador::esCodigo(cod, 4) || stoi(cod) <= ultimoNrc) return false;
    Asignatura* a = buscarAsignatura(codAsig);
    if (a == nullptr || !esFranjaValida(franja)) return false;
    Nrc n(cod, desc, codAsig, franjaDesdeNumero(franja), (*a).getDias());   // los dias salen de la asignatura
    if (!n.datosCompletos()) return false;
    nrcs.insertarFinal(n);
    ultimoNrc = stoi(cod);
    return true;
}

bool GestorAsignacion::restaurarProfesor(string cod, string ced, string nom, string ape) {
    if (!Validador::esCodigo(cod, 4) || stoi(cod) <= ultimoProfesor) return false;
    if (existeCedula(ced)) return false;
    Profesor p(cod, ced, nom, ape);
    if (!p.datosCompletos()) return false;
    profesores.insertarFinal(p);
    ultimoProfesor = stoi(cod);
    return true;
}

// Se vuelven a aplicar las mismas validaciones de la asignacion
bool GestorAsignacion::restaurarMovimiento(string codProf, string codNrc, string fecha, string hora) {
    if (!Validador::esFecha(fecha) || !Hora::esValida(hora)) return false;
    Profesor* p = buscarProfesor(codProf);
    Nrc* n = buscarNrc(codNrc);
    if (!validarAsignacion(p, n)) return false;
    movimientos.insertarFinal(Movimiento(codProf, codNrc, (*n).getFranja(), (*n).getDias(), Fecha(fecha), Hora(hora)));
    (*p).agregarNrc(codNrc);
    return true;
}

// Las asistencias de dias no laborables o de NRCs que el profesor no tiene se rechazan
bool GestorAsignacion::restaurarAsistencia(string fecha, string codProf, string codNrc, string entrada, string salida) {
    if (!Validador::esFechaNoFutura(fecha) || !Validador::esDiaLaborable(fecha)) return false;
    Profesor* p = buscarProfesor(codProf);
    Nrc* n = buscarNrc(codNrc);
    if (p == nullptr || n == nullptr || !(*p).tieneNrc(codNrc)) return false;
    if (!seDictaEl((*n).getDias(), Validador::diaDeLaSemana(fecha))) return false;   // ese dia no hay clase
    Franja f = (*n).getFranja();
    if (!Hora::esValida(entrada) || !permiteEntrada(f, Hora(entrada))) return false;
    bool conSalida = salida != "--:--";
    if (conSalida && (!Hora::esValida(salida) || !permiteSalida(f, Hora(salida)))) return false;
    if (buscarAsistencia(Asistencia::generarClave(codProf, fecha, codNrc)) != nullptr) return false;   // repetida

    Asistencia a(codProf, codNrc, fecha, f);
    a.marcarEntrada(Hora(entrada));
    if (conSalida) a.marcarSalida(Hora(salida));
    asistencias.insertarFinal(a);
    return true;
}

// asignaturas.txt, feriados.txt y campus.txt solo se leen: nunca se sobrescriben
bool GestorAsignacion::guardarTodo() {
    bool ok = Persistencia::guardarNrcs(nrcs, ARCHIVO_NRCS) &&
              Persistencia::guardarProfesores(profesores, ARCHIVO_PROFESORES) &&
              Persistencia::guardarMovimientos(movimientos, ARCHIVO_MOVIMIENTOS) &&
              Persistencia::guardarAsistencias(asistencias, ARCHIVO_ASISTENCIAS);
    if (!ok) mensaje = "No se pudieron guardar los datos en los archivos.";
    return ok;
}

// Orden de carga: cada archivo necesita lo que se cargo antes
//   feriados -> campus -> asignaturas -> NRCs -> profesores -> movimientos -> asistencias
void GestorAsignacion::cargarTodo() {
    int ignoradas = 0;
    string avisos = "";
    if (!CalendarioLaboral::cargarFeriadosNacionales(ARCHIVO_FERIADOS, ignoradas))
        avisos += "\nAviso: no se encontro " + ARCHIVO_FERIADOS + " (no se conoceran los feriados nacionales).";
    CalendarioLaboral::cargarFeriadosExtra(ARCHIVO_FERIADOS_EXTRA, ignoradas);
    if (!Persistencia::cargarCampus(*this, ARCHIVO_CAMPUS, ignoradas))
        avisos += "\nAviso: no se encontro " + ARCHIVO_CAMPUS + " (el mapa del campus queda vacio).";
    if (!existeLugar(lugares, puntoReferencial)) puntoReferencial = primerLugar(lugares);
    if (!Persistencia::cargarAsignaturas(*this, ARCHIVO_ASIGNATURAS, ignoradas))
        avisos += "\nAviso: no se encontro " + ARCHIVO_ASIGNATURAS + " (no hay asignaturas).";
    Persistencia::cargarNrcs(*this, ARCHIVO_NRCS, ignoradas);
    Persistencia::cargarProfesores(*this, ARCHIVO_PROFESORES, ignoradas);
    Persistencia::cargarMovimientos(*this, ARCHIVO_MOVIMIENTOS, ignoradas);
    Persistencia::cargarAsistencias(*this, ARCHIVO_ASISTENCIAS, ignoradas);

    mensaje = "Datos cargados: " + to_string(asignaturas.getCantidad()) + " asignaturas, " +
              to_string(nrcs.getCantidad()) + " NRCs, " + to_string(profesores.getCantidad()) + " profesores, " +
              to_string(movimientos.getCantidad()) + " movimientos, " + to_string(asistencias.getCantidad()) +
              " asistencias, " + to_string(lugares.getCantidad()) + " lugares del campus.";
    mensaje += avisos;
    if (ignoradas > 0)
        mensaje += "\nAviso: se ignoraron " + to_string(ignoradas) + " lineas con datos invalidos o repetidos.";
}
