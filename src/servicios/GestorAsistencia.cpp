// ============================================================================
//  GestorAsistencia.cpp
//  Implementacion del gestor: reglas de negocio, busquedas con hash y con
//  arbol, reportes con busqueda binaria, y rutas del campus con Dijkstra.
// ============================================================================
#include "servicios/GestorAsistencia.h"
#include "servicios/Validador.h"
#include "servicios/Persistencia.h"
#include "servicios/CalendarioLaboral.h"
#include "algoritmos/Ordenamiento.h"
#include "algoritmos/Busqueda.h"
#include "algoritmos/Hash.h"
#include "algoritmos/Arbol.h"
#include "algoritmos/Grafo.h"
#include <iomanip>

const string GestorAsistencia::ARCHIVO_DOCENTES = "docentes.txt";
const string GestorAsistencia::ARCHIVO_ASISTENCIAS = "asistencias.txt";
const string GestorAsistencia::ARCHIVO_CAMPUS = "campus.txt";
const string GestorAsistencia::ARCHIVO_FERIADOS_EXTRA = "feriados_extra.txt";

GestorAsistencia::GestorAsistencia() {
    puntoReferencial = "ENTRADA";
    mensaje = "";
}

string GestorAsistencia::getMensaje() const { return mensaje; }

string GestorAsistencia::claveAula(int bloque, const string& aula) {
    return to_string(bloque) + "|" + Validador::aMayusculas(aula);
}

// ============================================================================
//                                  DOCENTES
// ============================================================================

bool GestorAsistencia::registrarDocente(string ced, string nom, string ape) {
    Docente nuevo(ced, nom, ape);   // los setters validan cada dato
    if (!nuevo.datosCompletos()) {
        mensaje = "Datos invalidos: revise la cedula, el nombre y el apellido.";
        return false;
    }
    if (existeDocente(ced)) {
        mensaje = "Ya existe un docente con la cedula " + ced + ".";
        return false;
    }
    Docente* guardado = docentes.insertarFinal(nuevo);
    mensaje = "Docente " + guardado->nombreCompleto() + " registrado.";
    return true;
}

// Revisa todas las reglas antes de asignar una clase. Deja el motivo en "mensaje".
bool GestorAsistencia::validarNuevaClase(Docente* d, int bloque, string materia, string aula, bool exigirMapa) {
    aula = Validador::aMayusculas(aula);
    if (d == nullptr) {
        mensaje = "No existe un docente con esa cedula.";
        return false;
    }
    if (!BloqueHorario::esNumeroValido(bloque)) {
        mensaje = "El bloque debe estar entre 1 y 7.";
        return false;
    }
    if (!Validador::esMateria(materia)) {
        mensaje = "Materia invalida.";
        return false;
    }
    if (!Validador::esAula(aula)) {
        mensaje = "Aula invalida (ej. A-204).";
        return false;
    }
    if (exigirMapa && !existeLugar(lugares, aula)) {
        mensaje = "El aula " + aula + " no existe en el mapa del campus. Agreguela primero en el menu del mapa.";
        return false;
    }
    if (d->tieneClaseEn(bloque)) {
        mensaje = "El docente ya tiene una clase en el bloque " + to_string(bloque) + ".";
        return false;
    }
    // Con hash se revisa si el aula ya esta ocupada en ese bloque
    string ocupante = ocupanteDeAula(bloque, aula);
    if (ocupante != "") {
        Docente* otro = buscarDocente(ocupante);
        mensaje = "El aula " + aula + " ya esta ocupada en el bloque " + to_string(bloque) +
                  " por " + (otro ? otro->nombreCompleto() : ocupante) + ".";
        return false;
    }
    return true;
}

bool GestorAsistencia::asignarClase(string ced, int bloque, string materia, string aula) {
    Docente* d = buscarDocente(ced);
    if (!validarNuevaClase(d, bloque, materia, aula, true)) return false;
    if (!d->asignarClase(bloque, materia, aula)) {
        mensaje = "No se pudo asignar la clase.";
        return false;
    }
    mensaje = "Clase asignada en el bloque " + to_string(bloque) + ".";
    return true;
}

// Un docente debe conservar al menos una clase; para quitar la ultima se elimina al docente
bool GestorAsistencia::retirarClase(string ced, int bloque) {
    Docente* d = buscarDocente(ced);
    if (d == nullptr) {
        mensaje = "No existe un docente con esa cedula.";
        return false;
    }
    const BloqueHorario* clase = d->claseEnBloque(bloque);
    if (clase == nullptr) {
        mensaje = "El docente no tiene clase en el bloque " + to_string(bloque) + ".";
        return false;
    }
    if (d->getNumClases() == 1) {
        mensaje = "Es su unica clase: un docente debe tener al menos una. Si ya no dicta clases, eliminelo.";
        return false;
    }
    d->retirarClase(bloque);   // el aula queda libre porque ya no esta en sus clases
    mensaje = "Clase del bloque " + to_string(bloque) + " retirada (su historial de asistencia se conserva).";
    return true;
}

bool GestorAsistencia::eliminarDocente(string ced) {
    Docente* d = buscarDocente(ced);
    if (d == nullptr) {
        mensaje = "No existe un docente con esa cedula.";
        return false;
    }
    // 1) Borra sus asistencias
    int borradas = asistencias.eliminarSi([&](const Asistencia& a) { return a.getCedula() == ced; });
    // 2) Lo quita de la lista (despues de esto el puntero d ya no sirve).
    //    Sus aulas quedan libres solas: el hash de aulas se arma desde la lista.
    string nombre = d->nombreCompleto();
    docentes.eliminarSi([&](const Docente& x) { return x.getCedula() == ced; });

    mensaje = "Docente " + nombre + " eliminado junto con " + to_string(borradas) + " asistencias.";
    return true;
}

// Busqueda con HASH: se arma la tabla cedula -> docente con la lista,
// se busca la cedula y se libera la tabla
Docente* GestorAsistencia::buscarDocente(string ced) const {
    int tam = tamanioHash(docentes.getCantidad());
    string* claves;
    Docente** valores;
    crearHash(claves, valores, tam);
    docentes.recorrerAdelante([&](Docente& d) { insertarHash(claves, valores, tam, d.getCedula(), &d); });

    Docente** encontrado = buscarHash(claves, valores, tam, ced);
    Docente* d = encontrado == nullptr ? nullptr : *encontrado;
    liberarHash(claves, valores);
    return d;
}

bool GestorAsistencia::existeDocente(string ced) const {
    return buscarDocente(ced) != nullptr;
}

// Hash "bloque|AULA" -> cedula armado con las clases de todos los docentes
string GestorAsistencia::ocupanteDeAula(int bloque, const string& aula) const {
    int totalClases = 0;
    docentes.recorrerAdelante([&](const Docente& d) { totalClases += d.getNumClases(); });
    int tam = tamanioHash(totalClases);
    string* claves;
    string* cedulas;
    crearHash(claves, cedulas, tam);
    docentes.recorrerAdelante([&](const Docente& d) {
        for (int i = 0; i < d.getNumClases(); i++) {
            BloqueHorario c = d.getClase(i);
            insertarHash(claves, cedulas, tam, claveAula(c.getNumero(), c.getAula()), d.getCedula());
        }
    });
    string* encontrada = buscarHash(claves, cedulas, tam, claveAula(bloque, aula));
    string ocupante = encontrada == nullptr ? "" : *encontrada;
    liberarHash(claves, cedulas);
    return ocupante;
}

// Hash "cedula|fecha|bloque" -> asistencia armado con el historial
Asistencia* GestorAsistencia::buscarAsistencia(const string& clave) const {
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

int GestorAsistencia::totalDocentes() const { return docentes.getCantidad(); }

void GestorAsistencia::listarDocentes(bool alReves) const {
    if (docentes.estaVacia()) {
        cout << "No hay docentes registrados." << endl;
        return;
    }
    int n = 1;
    auto imprimir = [&](const Docente& d) { cout << setw(3) << n++ << ") " << d << endl; };
    if (alReves) docentes.recorrerAtras(imprimir);
    else docentes.recorrerAdelante(imprimir);
    cout << "Total (contado recursivamente): " << docentes.contarRecursivo() << " docentes." << endl;
}

// Copia los punteros a un arreglo dinamico, lo ordena con ShellSort y lo imprime
void GestorAsistencia::listarPorApellido() const {
    int n = docentes.getCantidad();
    if (n == 0) {
        cout << "No hay docentes registrados." << endl;
        return;
    }
    const Docente** arreglo = new const Docente*[n];
    int i = 0;
    docentes.recorrerAdelante([&](const Docente& d) { *(arreglo + i++) = &d; });

    shellSort(arreglo, n, [](const Docente* a, const Docente* b) { return *a < *b; });

    cout << "Docentes ordenados por apellido (ShellSort):" << endl;
    for (int k = 0; k < n; k++)
        cout << setw(3) << k + 1 << ") " << (*(arreglo + k))->nombreCompleto()
             << " | " << (*(arreglo + k))->getCedula() << " | " << (*(arreglo + k))->getNumClases() << " clase(s)" << endl;
    delete[] arreglo;
}

// ARBOL: pasa los docentes de la lista a un arreglo, lo ordena por apellido
// (ShellSort), arma el arbol y busca el apellido de forma recursiva
// (izquierda si es menor, derecha si es mayor). Al final libera el arbol.
void GestorAsistencia::buscarPorApellido(string apellido) const {
    int n = docentes.getCantidad();
    if (n == 0) {
        cout << "No hay docentes registrados." << endl;
        return;
    }
    const Docente** arreglo = new const Docente*[n];
    int i = 0;
    docentes.recorrerAdelante([&](const Docente& d) { *(arreglo + i++) = &d; });
    shellSort(arreglo, n, [](const Docente* a, const Docente* b) {
        return Validador::aMayusculas(a->getApellido()) < Validador::aMayusculas(b->getApellido());
    });
    NodoArbol<const Docente*>* raiz = construirArbol(arreglo, 0, n - 1);
    delete[] arreglo;   // el arbol ya tiene sus propios nodos

    string buscado = Validador::aMayusculas(apellido);
    NodoArbol<const Docente*>* encontrado = buscarEnArbol(raiz, [&](const Docente* d) {
        string ape = Validador::aMayusculas(d->getApellido());
        if (buscado < ape) return -1;
        if (buscado > ape) return 1;
        return 0;
    });
    if (encontrado == nullptr) cout << "[X] No hay un docente con el apellido " << apellido << "." << endl;
    else cout << *encontrado->dato << endl;
    liberarArbol(raiz);
}

// Arma las dos tablas hash desde la lista y muestra en que casilla quedo cada clave
void GestorAsistencia::mostrarTablaHash() const {
    cout << "Tabla hash de docentes (cedula -> docente):" << endl;
    int tam = tamanioHash(docentes.getCantidad());
    string* claves;
    const Docente** valores;
    crearHash(claves, valores, tam);
    docentes.recorrerAdelante([&](const Docente& d) { insertarHash(claves, valores, tam, d.getCedula(), &d); });
    mostrarHash(claves, tam);
    liberarHash(claves, valores);

    cout << endl << "Tabla hash de aulas ocupadas (bloque|aula -> cedula):" << endl;
    int totalClases = 0;
    docentes.recorrerAdelante([&](const Docente& d) { totalClases += d.getNumClases(); });
    tam = tamanioHash(totalClases);
    string* cedulas;
    crearHash(claves, cedulas, tam);
    docentes.recorrerAdelante([&](const Docente& d) {
        for (int i = 0; i < d.getNumClases(); i++) {
            BloqueHorario c = d.getClase(i);
            insertarHash(claves, cedulas, tam, claveAula(c.getNumero(), c.getAula()), d.getCedula());
        }
    });
    mostrarHash(claves, tam);
    liberarHash(claves, cedulas);
}

// ============================================================================
//                                 ASISTENCIA
// ============================================================================

// Revisa con el CalendarioLaboral que hoy se trabaje. Si no, explica por que
// y cual es el proximo dia laborable.
bool GestorAsistencia::hoyEsLaborable(const string& hoy) {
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

bool GestorAsistencia::marcarEntrada(string ced, Hora h) {
    Docente* d = buscarDocente(ced);
    if (d == nullptr) {
        mensaje = "No existe un docente con esa cedula.";
        return false;
    }
    string hoy = Validador::fechaHoy();
    if (!hoyEsLaborable(hoy)) return false;
    Hora ahora = Hora::horaActual();
    if (h > ahora) {
        mensaje = "La hora " + h.texto() + " todavia no llega (son las " + ahora.texto() + ").";
        return false;
    }
    int bloque = d->bloqueParaEntrada(h);
    if (bloque == 0) {
        int b = BloqueHorario::bloqueQueContiene(h);
        if (d->tieneClaseEn(b))
            mensaje = "Entrada rechazada: llego tarde. La entrada del bloque " + to_string(b) +
                      " se cerro a las " + (BloqueHorario::inicioDe(b) + BloqueHorario::TOLERANCIA).texto() + ".";
        else
            mensaje = "Entrada rechazada: no tiene ninguna clase que inicie a esa hora.";
        return false;
    }
    if (buscarAsistencia(Asistencia::generarClave(ced, hoy, bloque)) != nullptr) {
        mensaje = "Ya se registro la entrada del bloque " + to_string(bloque) + " hoy.";
        return false;
    }
    Asistencia nueva(ced, hoy, bloque);
    nueva.marcarEntrada(h);
    asistencias.insertarFinal(nueva);
    mensaje = "Entrada registrada: " + d->nombreCompleto() + ", bloque " + to_string(bloque) + " a las " + h.texto() + ".";
    return true;
}

bool GestorAsistencia::marcarSalida(string ced, Hora h) {
    Docente* d = buscarDocente(ced);
    if (d == nullptr) {
        mensaje = "No existe un docente con esa cedula.";
        return false;
    }
    string hoy = Validador::fechaHoy();
    if (!hoyEsLaborable(hoy)) return false;
    Hora ahora = Hora::horaActual();
    if (h > ahora) {
        mensaje = "La hora " + h.texto() + " todavia no llega (son las " + ahora.texto() + ").";
        return false;
    }
    int bloque = d->bloqueParaSalida(h);
    if (bloque == 0) {
        int b = BloqueHorario::bloqueQueContiene(h);
        if (d->tieneClaseEn(b))
            mensaje = "Salida rechazada: aun es temprano. La salida del bloque " + to_string(b) +
                      " se habilita a las " + (BloqueHorario::inicioDe(b) + (BloqueHorario::DURACION - BloqueHorario::TOLERANCIA)).texto() + ".";
        else
            mensaje = "Salida rechazada: no tiene ninguna clase que termine a esa hora.";
        return false;
    }
    // Con hash se busca la entrada de hoy en ese bloque
    Asistencia* a = buscarAsistencia(Asistencia::generarClave(ced, hoy, bloque));
    if (a == nullptr || !a->tieneEntrada()) {
        mensaje = "Salida rechazada: no marco la entrada del bloque " + to_string(bloque) + " hoy.";
        return false;
    }
    if (a->tieneSalida()) {
        mensaje = "Ya se registro la salida del bloque " + to_string(bloque) + " hoy.";
        return false;
    }
    a->marcarSalida(h);
    mensaje = "Salida registrada: " + d->nombreCompleto() + ", bloque " + to_string(bloque) + " a las " + h.texto() + ".";
    return true;
}

void GestorAsistencia::mostrarHistorial() const {
    if (asistencias.estaVacia()) {
        cout << "No hay asistencias registradas." << endl;
        return;
    }
    int sinSalida = 0;
    asistencias.recorrerAdelante([&](const Asistencia& a) {
        Docente* d = buscarDocente(a.getCedula());
        cout << "   " << a << " | " << a.getCedula() << " " << (d ? d->nombreCompleto() : "") << endl;
        if (!a.tieneSalida()) sinSalida++;
    });
    cout << "Total: " << asistencias.getCantidad() << " asistencias (" << sinSalida << " sin salida)." << endl;
}

void GestorAsistencia::mostrarHistorialDe(string ced) const {
    Docente* d = buscarDocente(ced);
    if (d == nullptr) {
        cout << "No existe un docente con esa cedula." << endl;
        return;
    }
    cout << "Historial de " << d->nombreCompleto() << ":" << endl;
    int total = 0;
    asistencias.recorrerAdelante([&](const Asistencia& a) {
        if (a.getCedula() != ced) return;
        cout << "   " << a << endl;
        total++;
    });
    if (total == 0) cout << "   (sin asistencias)" << endl;
}

// ============================================================================
//                  REPORTES: QuickSort + busqueda binaria + hash
// ============================================================================

// Una fila del reporte: la clave de busqueda es la hora de inicio en minutos
struct FilaHorario {
    int inicio;            // minutos desde 00:00 (07:00 -> 420)
    const Docente* docente;
    BloqueHorario clase;
};

struct FilaAsistencia {
    int inicio;
    const Asistencia* asistencia;
};

// "Que docentes tienen clase a las 07:00?" segun el horario asignado.
// 1) se arma un arreglo con TODAS las clases de todos los docentes
// 2) se ordena por hora de inicio con QuickSort
// 3) con busqueda binaria se encuentra el grupo de clases de ese bloque
void GestorAsistencia::reporteHorarioPorHora(Hora h) {
    int bloque = BloqueHorario::bloqueQueContiene(h);
    if (bloque == 0) {
        cout << "La hora " << h << " esta fuera del horario de clases (07:00 a 21:00)." << endl;
        return;
    }
    int total = 0;
    docentes.recorrerAdelante([&](const Docente& d) { total += d.getNumClases(); });
    if (total == 0) {
        cout << "No hay clases asignadas." << endl;
        return;
    }

    FilaHorario* filas = new FilaHorario[total];
    int k = 0;
    docentes.recorrerAdelante([&](const Docente& d) {
        for (int i = 0; i < d.getNumClases(); i++) {
            (filas + k)->clase = d.getClase(i);
            (filas + k)->inicio = (filas + k)->clase.getInicio().enMinutos();
            (filas + k)->docente = &d;
            k++;
        }
    });

    // Ordena por hora de inicio y, a igual hora, por apellido
    quickSort(filas, total, [](const FilaHorario& a, const FilaHorario& b) {
        if (a.inicio != b.inicio) return a.inicio < b.inicio;
        return *a.docente < *b.docente;
    });

    int clave = BloqueHorario::inicioDe(bloque).enMinutos();
    auto obtenerClave = [](const FilaHorario& f) { return f.inicio; };

    cout << "Hora consultada " << h << " -> " << BloqueHorario(bloque) << endl;

    // Primero la version recursiva dice si hay al menos uno...
    if (binariaRecursiva(filas, 0, total - 1, clave, obtenerClave) == -1) {
        cout << "Ningun docente tiene clase en ese bloque." << endl;
        delete[] filas;
        return;
    }
    // ...y luego se buscan los limites del grupo completo
    int desde = primeraPosicion(filas, total, clave, obtenerClave);
    int hasta = posicionDespues(filas, total, clave, obtenerClave);

    cout << "Docentes con clase en ese bloque:" << endl;
    for (int i = desde; i < hasta; i++)
        cout << "   " << left << setw(28) << (filas + i)->docente->nombreCompleto() << right
             << (filas + i)->docente->getCedula() << " | " << (filas + i)->clase.getMateria()
             << " | Aula " << (filas + i)->clase.getAula() << endl;
    cout << "Encontrados: " << (hasta - desde) << endl;
    delete[] filas;
}

// "Que docentes ASISTIERON a clases a las 07:00?" segun las asistencias registradas.
// Igual que el anterior (QuickSort + binaria) y ademas un hash cedula -> veces
// cuenta cuantas veces asistio cada docente, para mostrar a cada uno una sola vez.
void GestorAsistencia::reporteAsistenciaPorHora(Hora h, string fecha) {
    int bloque = BloqueHorario::bloqueQueContiene(h);
    if (bloque == 0) {
        cout << "La hora " << h << " esta fuera del horario de clases (07:00 a 21:00)." << endl;
        return;
    }
    int total = asistencias.getCantidad();
    if (total == 0) {
        cout << "No hay asistencias registradas." << endl;
        return;
    }

    FilaAsistencia* filas = new FilaAsistencia[total];
    int k = 0;
    asistencias.recorrerAdelante([&](const Asistencia& a) {
        (filas + k)->inicio = BloqueHorario::inicioDe(a.getBloque()).enMinutos();
        (filas + k)->asistencia = &a;
        k++;
    });
    quickSort(filas, total, [](const FilaAsistencia& a, const FilaAsistencia& b) {
        if (a.inicio != b.inicio) return a.inicio < b.inicio;
        return a.asistencia->getFecha() < b.asistencia->getFecha();
    });

    int clave = BloqueHorario::inicioDe(bloque).enMinutos();
    auto obtenerClave = [](const FilaAsistencia& f) { return f.inicio; };
    int desde = primeraPosicion(filas, total, clave, obtenerClave);
    int hasta = posicionDespues(filas, total, clave, obtenerClave);

    cout << "Hora consultada " << h << " -> " << BloqueHorario(bloque)
         << (fecha == "" ? " | todas las fechas" : " | fecha " + fecha) << endl;

    int tam = tamanioHash(hasta - desde);
    string* claves;
    int* vecesPorDocente;                            // cedula -> numero de asistencias
    crearHash(claves, vecesPorDocente, tam);
    string* orden = new string[hasta - desde + 1];   // cedulas en el orden en que aparecen
    int distintos = 0;
    for (int i = desde; i < hasta; i++) {
        const Asistencia* a = (filas + i)->asistencia;
        if (fecha != "" && a->getFecha() != fecha) continue;
        int* veces = buscarHash(claves, vecesPorDocente, tam, a->getCedula());
        if (veces == nullptr) {
            insertarHash(claves, vecesPorDocente, tam, a->getCedula(), 1);
            *(orden + distintos++) = a->getCedula();
        } else {
            (*veces)++;
        }
        if (fecha != "") {   // con fecha se muestra el detalle de esa clase
            Docente* d = buscarDocente(a->getCedula());
            cout << "   " << left << setw(28) << (d ? d->nombreCompleto() : a->getCedula()) << right
                 << " Entrada " << a->getEntrada() << " | Salida "
                 << (a->tieneSalida() ? a->getSalida().texto() : "--:--") << endl;
        }
    }
    if (fecha == "") {
        for (int i = 0; i < distintos; i++) {
            Docente* d = buscarDocente(*(orden + i));
            int veces = *buscarHash(claves, vecesPorDocente, tam, *(orden + i));
            cout << "   " << left << setw(28) << (d ? d->nombreCompleto() : *(orden + i)) << right
                 << *(orden + i) << " | asistio " << veces << (veces == 1 ? " vez" : " veces") << endl;
        }
    }
    if (distintos == 0) cout << "Ningun docente registro asistencia en ese bloque." << endl;
    else cout << "Docentes distintos: " << distintos << endl;
    liberarHash(claves, vecesPorDocente);
    delete[] orden;
    delete[] filas;
}

// ============================================================================
//                            MAPA DEL CAMPUS (GRAFO)
// ============================================================================

const ListaDoble<string>& GestorAsistencia::getLugares() const { return lugares; }
const ListaDoble<Camino>& GestorAsistencia::getCaminos() const { return caminos; }
string GestorAsistencia::getPuntoReferencial() const { return puntoReferencial; }

bool GestorAsistencia::cambiarPuntoReferencial(string lugar) {
    lugar = Validador::aMayusculas(lugar);
    if (!existeLugar(lugares, lugar)) {
        mensaje = "El lugar " + lugar + " no existe en el mapa.";
        return false;
    }
    puntoReferencial = lugar;
    mensaje = "Punto referencial cambiado a " + lugar + ".";
    return true;
}

bool GestorAsistencia::agregarLugar(string nombre) {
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

bool GestorAsistencia::conectarLugares(string a, string b, int metros) {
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

// Muestra la ruta en orden sacando los lugares de la pila
void GestorAsistencia::imprimirRuta(const string& origen, const string& destino) {
    Pila<string> camino;
    int metros = rutaMasCorta(lugares, caminos, origen, destino, camino);
    if (metros < 0) {
        mensaje = "No hay ningun camino entre " + origen + " y " + destino + ".";
        cout << mensaje << endl;
        return;
    }
    cout << "Ruta mas corta (Dijkstra): ";
    string lugar;
    bool primero = true;
    while (camino.desapilar(lugar)) {
        cout << (primero ? "" : " -> ") << lugar;
        primero = false;
    }
    int minutos = (metros + 79) / 80;   // caminando a ~80 metros por minuto (redondeo hacia arriba)
    cout << endl << "Distancia: " << metros << " m (aprox. " << minutos << " min caminando)" << endl;
    mensaje = "Ruta calculada.";
}

bool GestorAsistencia::mostrarRuta(string origen, string destino) {
    origen = Validador::aMayusculas(origen);
    destino = Validador::aMayusculas(destino);
    if (!existeLugar(lugares, origen) || !existeLugar(lugares, destino)) {
        mensaje = "Los dos lugares deben existir en el mapa.";
        return false;
    }
    if (origen == destino) {
        mensaje = "El origen y el destino son el mismo lugar (0 m).";
        return false;
    }
    imprimirRuta(origen, destino);
    return true;
}

void GestorAsistencia::mostrarMapa() const {
    mostrarMapaCampus(lugares, caminos);
}

bool GestorAsistencia::mostrarDistanciasDesdeReferencia() {
    if (!existeLugar(lugares, puntoReferencial)) {
        mensaje = "El punto referencial no existe en el mapa.";
        return false;
    }
    mostrarDistancias(lugares, caminos, puntoReferencial);
    return true;
}

bool GestorAsistencia::mostrarArbolDeRutas() {
    if (!existeLugar(lugares, puntoReferencial)) {
        mensaje = "El punto referencial no existe en el mapa.";
        return false;
    }
    dibujarArbolDeRutas(lugares, caminos, puntoReferencial);
    return true;
}

// Ruta desde el punto referencial hasta el aula donde el docente dicta en ese bloque
bool GestorAsistencia::rutaAlAulaDeDocente(string ced, int bloque) {
    Docente* d = buscarDocente(ced);
    if (d == nullptr) {
        mensaje = "No existe un docente con esa cedula.";
        return false;
    }
    const BloqueHorario* clase = d->claseEnBloque(bloque);
    if (clase == nullptr) {
        mensaje = "El docente no tiene clase en el bloque " + to_string(bloque) + ".";
        return false;
    }
    if (!existeLugar(lugares, clase->getAula())) {
        mensaje = "El aula " + clase->getAula() + " no esta en el mapa del campus.";
        return false;
    }
    cout << d->nombreCompleto() << " -> " << *clase << endl;
    if (clase->getAula() == puntoReferencial) {
        mensaje = "El aula es el mismo punto referencial (0 m).";
        return false;
    }
    cout << "Desde el punto referencial " << puntoReferencial << ":" << endl;
    imprimirRuta(puntoReferencial, clase->getAula());
    return true;
}

// ============================================================================
//                   CARGA DESDE ARCHIVOS (mismas validaciones)
// ============================================================================

const ListaDoble<Docente>& GestorAsistencia::getDocentes() const { return docentes; }
const ListaDoble<Asistencia>& GestorAsistencia::getAsistencias() const { return asistencias; }

void GestorAsistencia::fijarReferenciaCargada(string lugar) {
    puntoReferencial = Validador::aMayusculas(lugar);
}

bool GestorAsistencia::restaurarDocente(string ced, string nom, string ape) {
    return registrarDocente(ced, nom, ape);
}

// Al cargar no se exige que el aula este en el mapa, para no perder datos guardados
bool GestorAsistencia::restaurarClase(string ced, int bloque, string materia, string aula) {
    Docente* d = buscarDocente(ced);
    if (!validarNuevaClase(d, bloque, materia, aula, false)) return false;
    return d->asignarClase(bloque, materia, aula);
}

// Las asistencias de dias no laborables (fin de semana o feriado) se rechazan
// y Persistencia las cuenta como lineas ignoradas
bool GestorAsistencia::restaurarAsistencia(string fecha, string ced, int bloque, string entrada, string salida) {
    if (!Validador::esFechaNoFutura(fecha) || !Validador::esDiaLaborable(fecha)) return false;
    if (!existeDocente(ced)) return false;
    if (!BloqueHorario::esNumeroValido(bloque)) return false;

    BloqueHorario reglas(bloque);
    if (!Hora::esValida(entrada) || !reglas.permiteEntrada(Hora(entrada))) return false;
    bool conSalida = salida != "--:--";
    if (conSalida && (!Hora::esValida(salida) || !reglas.permiteSalida(Hora(salida)))) return false;

    if (buscarAsistencia(Asistencia::generarClave(ced, fecha, bloque)) != nullptr) return false;   // linea repetida

    Asistencia a(ced, fecha, bloque);
    a.marcarEntrada(Hora(entrada));
    if (conSalida) a.marcarSalida(Hora(salida));
    asistencias.insertarFinal(a);
    return true;
}

bool GestorAsistencia::guardarTodo() {
    bool ok = Persistencia::guardarDocentes(docentes, ARCHIVO_DOCENTES) &&
              Persistencia::guardarAsistencias(asistencias, ARCHIVO_ASISTENCIAS) &&
              Persistencia::guardarCampus(lugares, caminos, puntoReferencial, ARCHIVO_CAMPUS);
    if (!ok) mensaje = "No se pudieron guardar los datos en los archivos.";
    return ok;
}

// Orden de carga: primero el mapa, luego los docentes, los feriados extra y al
// final las asistencias (necesitan que el docente exista y que el dia sea laborable)
void GestorAsistencia::cargarTodo() {
    int ignoradas = 0;
    if (!Persistencia::cargarCampus(*this, ARCHIVO_CAMPUS, ignoradas) || lugares.getCantidad() == 0) {
        cargarMapaPorDefecto(lugares, caminos);
        puntoReferencial = "ENTRADA";
        Persistencia::guardarCampus(lugares, caminos, puntoReferencial, ARCHIVO_CAMPUS);
    }
    if (!existeLugar(lugares, puntoReferencial)) puntoReferencial = primerLugar(lugares);

    Persistencia::cargarDocentes(*this, ARCHIVO_DOCENTES, ignoradas);
    CalendarioLaboral::cargarFeriadosExtra(ARCHIVO_FERIADOS_EXTRA, ignoradas);
    Persistencia::cargarAsistencias(*this, ARCHIVO_ASISTENCIAS, ignoradas);

    mensaje = "Datos cargados: " + to_string(docentes.getCantidad()) + " docentes, " +
              to_string(asistencias.getCantidad()) + " asistencias, " +
              to_string(lugares.getCantidad()) + " lugares en el mapa";
    int extra = CalendarioLaboral::totalFeriadosExtra();
    if (extra > 0) mensaje += ", " + to_string(extra) + " feriados extra";
    mensaje += ".";
    if (ignoradas > 0)
        mensaje += "\nAviso: se ignoraron " + to_string(ignoradas) + " lineas con datos invalidos o repetidos.";
}
