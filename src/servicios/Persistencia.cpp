// ============================================================================
//  Persistencia.cpp
//  Implementacion de la lectura y escritura de los archivos de texto.
// ============================================================================
#include "servicios/Persistencia.h"
#include "servicios/GestorAsignacion.h"
#include "servicios/Validador.h"
#include "algoritmos/Grafo.h"
#include <fstream>

// ---------------------------- Auxiliares ----------------------------

void Persistencia::quitarRetorno(string& linea) {
    if (!linea.empty() && linea.back() == '\r') linea.pop_back();
}

// "a;b;c" -> campos = {"a","b","c"}, devuelve 3. Si hay mas de "maximo" devuelve maximo+1.
int Persistencia::separar(const string& linea, string* campos, int maximo) {
    int n = 0;
    string actual = "";
    for (char c : linea) {
        if (c == ';') {
            if (n < maximo) *(campos + n) = actual;
            n++;
            actual = "";
        } else {
            actual += c;
        }
    }
    if (n < maximo) *(campos + n) = actual;
    n++;
    return n > maximo ? maximo + 1 : n;
}

// ---------------------------- Guardar ----------------------------

bool Persistencia::guardarNrcs(const ListaDoble<Nrc>& lista, string ruta) {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;
    lista.recorrerAdelante([&](const Nrc& n) {
        archivo << n.getCodigo() << ";" << n.getCodigoAsignatura() << ";" << (int)n.getFranja() << ";"
                << n.getDescripcion() << "\n";
    });
    return true;
}

bool Persistencia::guardarProfesores(const ListaDoble<Profesor>& lista, string ruta) {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;
    lista.recorrerAdelante([&](const Profesor& p) {
        archivo << p.getCodigo() << ";" << p.getCedula() << ";" << p.getNombre() << ";" << p.getApellido() << "\n";
    });
    return true;
}

bool Persistencia::guardarMovimientos(const ListaDoble<Movimiento>& lista, string ruta) {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;
    lista.recorrerAdelante([&](const Movimiento& m) {
        archivo << m.getCodigoProfesor() << ";" << m.getCodigoNrc() << ";" << m.getFecha() << ";"
                << m.getHoraRegistro() << "\n";
    });
    return true;
}

bool Persistencia::guardarAsistencias(const ListaDoble<Asistencia>& lista, string ruta) {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;
    lista.recorrerAdelante([&](const Asistencia& a) {
        archivo << a.getFecha() << ";" << a.getCodigoProfesor() << ";" << a.getCodigoNrc() << ";"
                << a.getEntrada() << ";" << (a.tieneSalida() ? a.getSalida().texto() : "--:--") << "\n";
    });
    return true;
}

// ---------------------------- Cargar ----------------------------

bool Persistencia::cargarAsignaturas(GestorAsignacion& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;
    string linea;
    string* campos = new string[5];   // arreglo dinamico con los campos de cada linea
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        // codigo;nombre[;referencia[;dias]]  -> dias: LMV o MJ (si no viene, LMV)
        int n = separar(linea, campos, 4);
        bool ok = false;
        if (n == 2) ok = gestor.restaurarAsignatura(*campos, *(campos + 1), "", LUN_MIE_VIE);   // sin referencia
        else if (n == 3) ok = gestor.restaurarAsignatura(*campos, *(campos + 1), *(campos + 2), LUN_MIE_VIE);
        else if (n == 4) ok = gestor.restaurarAsignatura(*campos, *(campos + 1), *(campos + 2), diasDesdeTexto(*(campos + 3)));
        if (!ok) ignoradas++;
    }
    delete[] campos;
    return true;
}

bool Persistencia::cargarNrcs(GestorAsignacion& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;
    string linea;
    string* campos = new string[5];
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        int n = separar(linea, campos, 4);
        bool ok = n == 4 && Validador::esEnteroEnRango(*(campos + 2), 1, TOTAL_FRANJAS) &&
                  gestor.restaurarNrc(*campos, *(campos + 1), stoi(*(campos + 2)), *(campos + 3));
        if (!ok) ignoradas++;
    }
    delete[] campos;
    return true;
}

bool Persistencia::cargarProfesores(GestorAsignacion& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;
    string linea;
    string* campos = new string[5];
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        int n = separar(linea, campos, 4);
        bool ok = n == 4 && gestor.restaurarProfesor(*campos, *(campos + 1), *(campos + 2), *(campos + 3));
        if (!ok) ignoradas++;
    }
    delete[] campos;
    return true;
}

bool Persistencia::cargarMovimientos(GestorAsignacion& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;
    string linea;
    string* campos = new string[5];
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        int n = separar(linea, campos, 4);
        bool ok = n == 4 && gestor.restaurarMovimiento(*campos, *(campos + 1), *(campos + 2), *(campos + 3));
        if (!ok) ignoradas++;
    }
    delete[] campos;
    return true;
}

bool Persistencia::cargarAsistencias(GestorAsignacion& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;
    string linea;
    string* campos = new string[6];
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        int n = separar(linea, campos, 5);
        bool ok = n == 5 && gestor.restaurarAsistencia(*campos, *(campos + 1), *(campos + 2), *(campos + 3), *(campos + 4));
        if (!ok) ignoradas++;
    }
    delete[] campos;
    return true;
}

bool Persistencia::cargarCampus(GestorAsignacion& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;
    string linea;
    string* campos = new string[5];
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        int n = separar(linea, campos, 4);
        bool ok = false;
        if (n == 2 && *campos == "L") {
            ok = gestor.agregarLugar(*(campos + 1));   // valida cada lugar
        } else if (n == 4 && *campos == "P") {
            ok = Validador::esEnteroEnRango(*(campos + 3), 1, MAX_METROS) &&
                 gestor.conectarLugares(*(campos + 1), *(campos + 2), stoi(*(campos + 3)));
        } else if (n == 2 && *campos == "R") {
            ok = existeLugar(gestor.getLugares(), *(campos + 1));
            if (ok) gestor.fijarReferenciaCargada(*(campos + 1));
        }
        if (!ok) ignoradas++;
    }
    delete[] campos;
    return true;
}
