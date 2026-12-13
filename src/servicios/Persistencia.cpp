// ============================================================================
//  Persistencia.cpp
//  Implementacion de la lectura y escritura de docentes.txt,
//  asistencias.txt y campus.txt.
// ============================================================================
#include "servicios/Persistencia.h"
#include "servicios/GestorAsistencia.h"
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

bool Persistencia::guardarDocentes(const ListaDoble<Docente>& lista, string ruta) {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;
    lista.recorrerAdelante([&](const Docente& d) {
        archivo << "D;" << d.getCedula() << ";" << d.getNombre() << ";" << d.getApellido() << "\n";
        for (int i = 0; i < d.getNumClases(); i++) {
            BloqueHorario c = d.getClase(i);
            archivo << "C;" << c.getNumero() << ";" << c.getMateria() << ";" << c.getAula() << "\n";
        }
    });
    return true;
}

bool Persistencia::guardarAsistencias(const ListaDoble<Asistencia>& lista, string ruta) {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;
    lista.recorrerAdelante([&](const Asistencia& a) {
        archivo << a.getFecha() << ";" << a.getCedula() << ";" << a.getBloque() << ";"
                << a.getEntrada() << ";" << (a.tieneSalida() ? a.getSalida().texto() : "--:--") << "\n";
    });
    return true;
}

bool Persistencia::guardarCampus(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos,
                                 string referencia, string ruta) {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;
    lugares.recorrerAdelante([&](const string& l) { archivo << "L;" << l << "\n"; });
    caminos.recorrerAdelante([&](const Camino& c) {
        archivo << "P;" << c.getOrigen() << ";" << c.getDestino() << ";" << c.getMetros() << "\n";
    });
    archivo << "R;" << referencia << "\n";
    return true;
}

// ---------------------------- Cargar ----------------------------

bool Persistencia::cargarDocentes(GestorAsistencia& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;

    string linea;
    string* campos = new string[5];   // arreglo dinamico con los campos de cada linea
    string cedulaActual = "";   // docente al que pertenecen las lineas C (vacio si el D fue invalido)
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        int n = separar(linea, campos, 4);

        if (n == 4 && *campos == "D") {
            if (gestor.restaurarDocente(*(campos + 1), *(campos + 2), *(campos + 3))) cedulaActual = *(campos + 1);
            else { cedulaActual = ""; ignoradas++; }
        } else if (n == 4 && *campos == "C" && cedulaActual != "" &&
                   Validador::esEnteroEnRango(*(campos + 1), 1, BloqueHorario::TOTAL_BLOQUES)) {
            if (!gestor.restaurarClase(cedulaActual, stoi(*(campos + 1)), *(campos + 2), *(campos + 3))) ignoradas++;
        } else {
            ignoradas++;   // formato desconocido o clase sin docente valido
        }
    }
    delete[] campos;
    return true;
}

bool Persistencia::cargarAsistencias(GestorAsistencia& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;

    string linea;
    string* campos = new string[6];   // arreglo dinamico con los campos de cada linea
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        int n = separar(linea, campos, 5);
        bool ok = n == 5 && Validador::esEnteroEnRango(*(campos + 2), 1, BloqueHorario::TOTAL_BLOQUES) &&
                  gestor.restaurarAsistencia(*campos, *(campos + 1), stoi(*(campos + 2)), *(campos + 3), *(campos + 4));
        if (!ok) ignoradas++;
    }
    delete[] campos;
    return true;
}

bool Persistencia::cargarCampus(GestorAsistencia& gestor, string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;

    string linea;
    string* campos = new string[5];   // arreglo dinamico con los campos de cada linea
    while (getline(archivo, linea)) {
        quitarRetorno(linea);
        if (linea == "") continue;
        int n = separar(linea, campos, 4);
        bool ok = false;
        if (n == 2 && *campos == "L") {
            ok = gestor.agregarLugar(*(campos + 1));   // valida igual que el menu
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
