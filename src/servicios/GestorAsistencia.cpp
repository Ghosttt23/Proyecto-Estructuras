// ============================================================================
//  GestorAsistencia.cpp
//  Implementacion del gestor: reglas de negocio, reportes con busqueda
//  binaria + hash, y rutas del campus con Dijkstra.
// ============================================================================
#include "servicios/GestorAsistencia.h"
#include "servicios/Validador.h"
#include "servicios/Persistencia.h"
#include "servicios/CalendarioLaboral.h"
#include "algoritmos/Ordenamiento.h"
#include "algoritmos/Busqueda.h"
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

bool OrdenPorApellido::vaAntes(const Docente* const& a, const Docente* const& b) {
    string apeA = Validador::aMayusculas(a->getApellido()), apeB = Validador::aMayusculas(b->getApellido());
    if (apeA != apeB) return apeA < apeB;
    string nomA = Validador::aMayusculas(a->getNombre()), nomB = Validador::aMayusculas(b->getNombre());
    if (nomA != nomB) return nomA < nomB;
    return a->getCedula() < b->getCedula();
}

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
    if (indiceDocentes.contiene(ced)) {
        mensaje = "Ya existe un docente con la cedula " + ced + ".";
        return false;
    }
    // Se guarda en la lista y su direccion en la tabla hash
    Docente* guardado = docentes.insertarFinal(nuevo);
    indiceDocentes.insertar(ced, guardado);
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
    if (exigirMapa && !campus.existeLugar(aula)) {
        mensaje = "El aula " + aula + " no existe en el mapa del campus. Agreguela primero en el menu del mapa.";
        return false;
    }
    if (d->tieneClaseEn(bloque)) {
        mensaje = "El docente ya tiene una clase en el bloque " + to_string(bloque) + ".";
        return false;
    }
    // La tabla hash dice al instante si el aula esta ocupada en ese bloque
    string* ocupante = aulasOcupadas.buscar(claveAula(bloque, aula));
    if (ocupante != nullptr) {
        Docente* otro = buscarDocente(*ocupante);
        mensaje = "El aula " + aula + " ya esta ocupada en el bloque " + to_string(bloque) +
                  " por " + (otro ? otro->nombreCompleto() : *ocupante) + ".";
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
    aulasOcupadas.insertar(claveAula(bloque, aula), ced);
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
    aulasOcupadas.eliminar(claveAula(bloque, clase->getAula()));   // el aula queda libre
    d->retirarClase(bloque);
    mensaje = "Clase del bloque " + to_string(bloque) + " retirada (su historial de asistencia se conserva).";
    return true;
}

bool GestorAsistencia::eliminarDocente(string ced) {
    Docente* d = buscarDocente(ced);
    if (d == nullptr) {
        mensaje = "No existe un docente con esa cedula.";
        return false;
    }
    // 1) Libera sus aulas
    for (int i = 0; i < d->getNumClases(); i++) {
        BloqueHorario c = d->getClase(i);
        aulasOcupadas.eliminar(claveAula(c.getNumero(), c.getAula()));
    }
    // 2) Borra sus asistencias (primero del indice hash y luego de la lista)
    asistencias.recorrerAdelante([&](const Asistencia& a) {
        if (a.getCedula() == ced) indiceAsistencias.eliminar(a.clave());
    });
    int borradas = asistencias.eliminarSi([&](const Asistencia& a) { return a.getCedula() == ced; });
    // 3) Lo quita del indice y de la lista (despues de esto el puntero d ya no sirve)
    string nombre = d->nombreCompleto();
    indiceDocentes.eliminar(ced);
    docentes.eliminarSi([&](const Docente& x) { return x.getCedula() == ced; });

    mensaje = "Docente " + nombre + " eliminado junto con " + to_string(borradas) + " asistencias.";
    return true;
}

Docente* GestorAsistencia::buscarDocente(string ced) const {
    Docente** encontrado = indiceDocentes.buscar(ced);
    return encontrado == nullptr ? nullptr : *encontrado;
}

bool GestorAsistencia::existeDocente(string ced) const {
    return indiceDocentes.contiene(ced);
}

// Busca la misma cedula con hash y con busqueda secuencial para comparar el trabajo de cada una
void GestorAsistencia::compararBusquedas(string ced, int& compHash, int& compSecuencial) const {
    indiceDocentes.buscar(ced);
    compHash = indiceDocentes.getComparaciones();
    docentes.buscar([&](const Docente& d) { return d.getCedula() == ced; }, &compSecuencial);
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

    Ordenamiento::shellSort(arreglo, n, [](const Docente* a, const Docente* b) { return *a < *b; });

    cout << "Docentes ordenados por apellido (ShellSort):" << endl;
    for (int k = 0; k < n; k++)
        cout << setw(3) << k + 1 << ") " << (*(arreglo + k))->nombreCompleto()
             << " | " << (*(arreglo + k))->getCedula() << " | " << (*(arreglo + k))->getNumClases() << " clase(s)" << endl;
    delete[] arreglo;
}

// El arbol NO guarda docentes propios: se llena con punteros a los docentes que
// ya estan en la lista. El arreglo dinamico solo sirve para construirlo.
void GestorAsistencia::armarArbolDocentes(ArbolBinario<const Docente*, OrdenPorApellido>& arbol) const {
    int n = docentes.getCantidad();
    const Docente** arreglo = new const Docente*[n];
    int i = 0;
    docentes.recorrerAdelante([&](const Docente& d) { *(arreglo + i++) = &d; });
    arbol.construir(arreglo, n);   // ordena el arreglo y arma el arbol balanceado
    delete[] arreglo;              // el arbol ya tiene sus propios nodos
}

// Arma el arbol desde la lista y muestra su dibujo y sus recorridos
void GestorAsistencia::mostrarArbolDocentes() const {
    if (docentes.estaVacia()) {
        cout << "No hay docentes registrados." << endl;
        return;
    }
    ArbolBinario<const Docente*, OrdenPorApellido> arbolApellidos;
    armarArbolDocentes(arbolApellidos);
    auto texto = [](const Docente* const& d) { return d->getApellido() + " " + d->getNombre(); };
    cout << "Arbol binario de busqueda de docentes por apellido" << endl;
    cout << "Se armo desde la lista: se ordenaron (ShellSort) y el del medio quedo como raiz." << endl;
    cout << "(acostado: la raiz a la izquierda, los MAYORES arriba y los MENORES abajo)" << endl << endl;
    arbolApellidos.dibujar(texto);

    cout << endl << "Inorden (izq, raiz, der) -> ordenado:" << endl;
    int n = 1;
    arbolApellidos.inorden([&](const Docente* const& d) {
        cout << "   " << setw(3) << n++ << ") " << left << setw(28) << d->nombreCompleto() << right << d->getCedula() << endl;
    });
    cout << "Preorden  (raiz, izq, der):";
    arbolApellidos.preorden([](const Docente* const& d) { cout << " " << d->getApellido(); });
    cout << endl << "Postorden (izq, der, raiz):";
    arbolApellidos.postorden([](const Docente* const& d) { cout << " " << d->getApellido(); });
    cout << endl << "Por niveles:";
    int nivelActual = -1;
    arbolApellidos.porNiveles([&](const Docente* const& d, int nivel) {
        if (nivel != nivelActual) {
            cout << endl << "   nivel " << nivel << ":";
            nivelActual = nivel;
        }
        cout << " " << d->getApellido();
    });
    cout << endl << endl << "Raiz: " << (*arbolApellidos.getRaiz())->nombreCompleto()
         << " | nodos (contados recursivamente): " << arbolApellidos.contarNodosRecursivo()
         << " | hojas: " << arbolApellidos.contarHojas()
         << " | altura: " << arbolApellidos.altura() << endl;
}

// Arma el arbol desde la lista y baja por el comparando solo el apellido: si es
// menor va a la izquierda, si es mayor a la derecha; si coincide lo muestra y
// sigue por ambos lados (puede haber varios docentes con ese apellido)
void GestorAsistencia::buscarPorApellido(string apellido) const {
    if (docentes.estaVacia()) {
        cout << "No hay docentes registrados." << endl;
        return;
    }
    ArbolBinario<const Docente*, OrdenPorApellido> arbolApellidos;
    armarArbolDocentes(arbolApellidos);
    string buscado = Validador::aMayusculas(apellido);
    int encontrados = 0;
    arbolApellidos.buscarTodos(
        [&](const Docente* const& d) {
            string ape = Validador::aMayusculas(d->getApellido());
            if (buscado < ape) return -1;
            if (buscado > ape) return 1;
            return 0;
        },
        [&](const Docente* const& d) {
            cout << "   " << *d << endl;
            encontrados++;
        });
    int compArbol = arbolApellidos.getComparaciones();
    if (encontrados == 0) cout << "[X] No hay docentes con el apellido " << apellido << "." << endl;
    cout << "Encontrados: " << encontrados << ". El arbol reviso " << compArbol << " nodo(s) de "
         << arbolApellidos.getCantidad() << " (altura " << arbolApellidos.altura()
         << "); una busqueda secuencial revisaria los " << docentes.getCantidad() << "." << endl;
}

void GestorAsistencia::mostrarTablaHash() const {
    cout << "Tabla hash de docentes (cedula -> docente):" << endl;
    if (indiceDocentes.getCantidad() == 0) cout << "   (vacia)" << endl;
    indiceDocentes.mostrarDistribucion();
    cout << endl << "Tabla hash de aulas ocupadas (bloque|aula -> cedula):" << endl;
    aulasOcupadas.mostrarDistribucion();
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
    string clave = Asistencia::generarClave(ced, hoy, bloque);
    if (indiceAsistencias.contiene(clave)) {
        mensaje = "Ya se registro la entrada del bloque " + to_string(bloque) + " hoy.";
        return false;
    }
    Asistencia nueva(ced, hoy, bloque);
    nueva.marcarEntrada(h);
    indiceAsistencias.insertar(clave, asistencias.insertarFinal(nueva));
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
    // La tabla hash encuentra la entrada de hoy en ese bloque sin recorrer el historial
    Asistencia** encontrada = indiceAsistencias.buscar(Asistencia::generarClave(ced, hoy, bloque));
    Asistencia* a = (encontrada == nullptr) ? nullptr : *encontrada;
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
    Ordenamiento::quickSort(filas, total, [](const FilaHorario& a, const FilaHorario& b) {
        if (a.inicio != b.inicio) return a.inicio < b.inicio;
        return *a.docente < *b.docente;
    });

    int clave = BloqueHorario::inicioDe(bloque).enMinutos();
    auto obtenerClave = [](const FilaHorario& f) { return f.inicio; };

    cout << "Hora consultada " << h << " -> " << BloqueHorario(bloque) << endl;

    // Primero la version recursiva dice si hay al menos uno...
    if (Busqueda::binariaRecursiva(filas, 0, total - 1, clave, obtenerClave) == -1) {
        cout << "Ningun docente tiene clase en ese bloque." << endl;
        delete[] filas;
        return;
    }
    // ...y luego se buscan los limites del grupo completo
    int comparaciones = 0;
    int desde = Busqueda::primeraPosicion(filas, total, clave, obtenerClave, comparaciones);
    int hasta = Busqueda::posicionDespues(filas, total, clave, obtenerClave, comparaciones);

    cout << "Docentes con clase en ese bloque:" << endl;
    for (int i = desde; i < hasta; i++)
        cout << "   " << left << setw(28) << (filas + i)->docente->nombreCompleto() << right
             << (filas + i)->docente->getCedula() << " | " << (filas + i)->clase.getMateria()
             << " | Aula " << (filas + i)->clase.getAula() << endl;
    cout << "Encontrados: " << (hasta - desde) << " de " << total << " clases. La busqueda binaria hallo"
         << " los dos limites del grupo con " << comparaciones << " comparaciones." << endl;
    delete[] filas;
}

// "Que docentes ASISTIERON a clases a las 07:00?" segun las asistencias registradas.
// Igual que el anterior (QuickSort + binaria) y ademas una tabla hash cuenta
// cuantas veces asistio cada docente, para mostrar a cada uno una sola vez.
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
    Ordenamiento::quickSort(filas, total, [](const FilaAsistencia& a, const FilaAsistencia& b) {
        if (a.inicio != b.inicio) return a.inicio < b.inicio;
        return a.asistencia->getFecha() < b.asistencia->getFecha();
    });

    int clave = BloqueHorario::inicioDe(bloque).enMinutos();
    auto obtenerClave = [](const FilaAsistencia& f) { return f.inicio; };
    int comparaciones = 0;
    int desde = Busqueda::primeraPosicion(filas, total, clave, obtenerClave, comparaciones);
    int hasta = Busqueda::posicionDespues(filas, total, clave, obtenerClave, comparaciones);

    cout << "Hora consultada " << h << " -> " << BloqueHorario(bloque)
         << (fecha == "" ? " | todas las fechas" : " | fecha " + fecha) << endl;

    TablaHash<int> vecesPorDocente;            // cedula -> numero de asistencias
    string* orden = new string[hasta - desde + 1];   // cedulas en el orden en que aparecen
    int distintos = 0;
    for (int i = desde; i < hasta; i++) {
        const Asistencia* a = (filas + i)->asistencia;
        if (fecha != "" && a->getFecha() != fecha) continue;
        int* veces = vecesPorDocente.buscar(a->getCedula());
        if (veces == nullptr) {
            vecesPorDocente.insertar(a->getCedula(), 1);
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
            int veces = *vecesPorDocente.buscar(*(orden + i));
            cout << "   " << left << setw(28) << (d ? d->nombreCompleto() : *(orden + i)) << right
                 << *(orden + i) << " | asistio " << veces << (veces == 1 ? " vez" : " veces") << endl;
        }
    }
    if (distintos == 0) cout << "Ningun docente registro asistencia en ese bloque." << endl;
    else cout << "Docentes distintos: " << distintos << ". Busqueda binaria: " << comparaciones
              << " comparaciones sobre " << total << " asistencias." << endl;
    delete[] orden;
    delete[] filas;
}

// ============================================================================
//                            MAPA DEL CAMPUS (GRAFO)
// ============================================================================

const GrafoCampus& GestorAsistencia::getCampus() const { return campus; }
GrafoCampus& GestorAsistencia::campusEditable() { return campus; }
string GestorAsistencia::getPuntoReferencial() const { return puntoReferencial; }

bool GestorAsistencia::cambiarPuntoReferencial(string lugar) {
    lugar = Validador::aMayusculas(lugar);
    if (!campus.existeLugar(lugar)) {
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
    if (campus.existeLugar(nombre)) {
        mensaje = "El lugar " + nombre + " ya existe.";
        return false;
    }
    campus.agregarLugar(nombre);
    mensaje = "Lugar " + nombre + " agregado. Conectelo con algun pasillo para poder llegar a el.";
    return true;
}

bool GestorAsistencia::conectarLugares(string a, string b, int metros) {
    a = Validador::aMayusculas(a);
    b = Validador::aMayusculas(b);
    if (!campus.existeLugar(a) || !campus.existeLugar(b)) {
        mensaje = "Los dos lugares deben existir en el mapa.";
        return false;
    }
    if (a == b) {
        mensaje = "No se puede conectar un lugar consigo mismo.";
        return false;
    }
    if (metros < 1 || metros > GrafoCampus::MAX_METROS) {
        mensaje = "La distancia debe estar entre 1 y " + to_string(GrafoCampus::MAX_METROS) + " metros.";
        return false;
    }
    if (campus.estanConectados(a, b)) {
        mensaje = a + " y " + b + " ya estan conectados.";
        return false;
    }
    campus.conectar(a, b, metros);
    mensaje = "Pasillo " + a + " <-> " + b + " (" + to_string(metros) + " m) agregado.";
    return true;
}

// Muestra la ruta en orden sacando los lugares de la pila
void GestorAsistencia::imprimirRuta(const string& origen, const string& destino) {
    Pila<string> camino;
    int metros = campus.rutaMasCorta(origen, destino, camino);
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
    if (!campus.existeLugar(origen) || !campus.existeLugar(destino)) {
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

bool GestorAsistencia::mostrarDistanciasDesdeReferencia() {
    if (!campus.existeLugar(puntoReferencial)) {
        mensaje = "El punto referencial no existe en el mapa.";
        return false;
    }
    campus.mostrarDistanciasDesde(puntoReferencial);
    return true;
}

bool GestorAsistencia::mostrarArbolDeRutas() {
    if (!campus.existeLugar(puntoReferencial)) {
        mensaje = "El punto referencial no existe en el mapa.";
        return false;
    }
    campus.mostrarArbolDeRutas(puntoReferencial);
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
    if (!campus.existeLugar(clase->getAula())) {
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
    if (!d->asignarClase(bloque, materia, aula)) return false;
    aulasOcupadas.insertar(claveAula(bloque, aula), ced);
    return true;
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

    string clave = Asistencia::generarClave(ced, fecha, bloque);
    if (indiceAsistencias.contiene(clave)) return false;   // linea repetida

    Asistencia a(ced, fecha, bloque);
    a.marcarEntrada(Hora(entrada));
    if (conSalida) a.marcarSalida(Hora(salida));
    indiceAsistencias.insertar(clave, asistencias.insertarFinal(a));
    return true;
}

bool GestorAsistencia::guardarTodo() {
    bool ok = Persistencia::guardarDocentes(docentes, ARCHIVO_DOCENTES) &&
              Persistencia::guardarAsistencias(asistencias, ARCHIVO_ASISTENCIAS) &&
              Persistencia::guardarCampus(campus, puntoReferencial, ARCHIVO_CAMPUS);
    if (!ok) mensaje = "No se pudieron guardar los datos en los archivos.";
    return ok;
}

// Orden de carga: primero el mapa, luego los docentes, los feriados extra y al
// final las asistencias (necesitan que el docente exista y que el dia sea laborable)
void GestorAsistencia::cargarTodo() {
    int ignoradas = 0;
    if (!Persistencia::cargarCampus(*this, ARCHIVO_CAMPUS, ignoradas) || campus.getNumLugares() == 0) {
        campus.cargarPorDefecto();
        puntoReferencial = "ENTRADA";
        Persistencia::guardarCampus(campus, puntoReferencial, ARCHIVO_CAMPUS);
    }
    if (!campus.existeLugar(puntoReferencial)) puntoReferencial = campus.getNombre(0);

    Persistencia::cargarDocentes(*this, ARCHIVO_DOCENTES, ignoradas);
    CalendarioLaboral::cargarFeriadosExtra(ARCHIVO_FERIADOS_EXTRA, ignoradas);
    Persistencia::cargarAsistencias(*this, ARCHIVO_ASISTENCIAS, ignoradas);

    mensaje = "Datos cargados: " + to_string(docentes.getCantidad()) + " docentes, " +
              to_string(asistencias.getCantidad()) + " asistencias, " +
              to_string(campus.getNumLugares()) + " lugares en el mapa";
    int extra = CalendarioLaboral::totalFeriadosExtra();
    if (extra > 0) mensaje += ", " + to_string(extra) + " feriados extra";
    mensaje += ".";
    if (ignoradas > 0)
        mensaje += "\nAviso: se ignoraron " + to_string(ignoradas) + " lineas con datos invalidos o repetidos.";
}
