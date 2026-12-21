// ============================================================================
//  CalendarioLaboral.cpp
//  Implementacion del calendario laborable de Ecuador: Domingo de Pascua,
//  feriados con traslado, feriados extra y dias laborables.
// ============================================================================
#include "servicios/CalendarioLaboral.h"
#include "servicios/Validador.h"
#include "algoritmos/Ordenamiento.h"
#include "algoritmos/Hash.h"
#include <fstream>
#include <iomanip>   // setw para alinear la lista

// La lista static de feriados extra se crea una sola vez para todo el programa
ListaDoble<Feriado> CalendarioLaboral::feriadosExtra;
ListaDoble<ReglaFeriado> CalendarioLaboral::reglas;

// ============================================================================
//                         CALCULO DE LOS FERIADOS
// ============================================================================

// Algoritmo de Gauss / Meeus (computus) para el calendario gregoriano.
// La Pascua es el primer domingo despues de la primera luna llena de primavera
// (del hemisferio norte). Cada variable tiene un significado:
//   a: posicion del anio en el ciclo lunar de 19 anios (ciclo de Meton)
//   b, c: siglo y anio dentro del siglo
//   d, e: correccion de los anios bisiestos de cada siglo
//   f, g: correccion de la orbita de la luna
//   h: dias desde el 21 de marzo hasta la luna llena (epacta)
//   i, k: correccion de los bisiestos dentro del siglo
//   l: dias que faltan desde la luna llena hasta el domingo
//   m: ajuste para casos raros (luna llena muy tarde)
// Ejemplos: 2025 -> 20 abr, 2026 -> 5 abr, 2027 -> 28 mar.
Fecha CalendarioLaboral::domingoDePascua(int anio) {
    int a = anio % 19;
    int b = anio / 100;
    int c = anio % 100;
    int d = b / 4;
    int e = b % 4;
    int f = (b + 8) / 25;
    int g = (b - f + 1) / 3;
    int h = (19 * a + b - d - g + 15) % 30;
    int i = c / 4;
    int k = c % 4;
    int l = (32 + 2 * e + 2 * i - h - k) % 7;
    int m = (a + 11 * h + 22 * l) / 451;
    int mes = (h + l - 7 * m + 114) / 31;          // 3 = marzo, 4 = abril
    int dia = ((h + l - 7 * m + 114) % 31) + 1;
    return Fecha(dia, mes, anio);
}

// Regla de traslado (Ley reformatoria 2016)
Fecha CalendarioLaboral::trasladar(Fecha original) {
    switch (original.diaDeLaSemana()) {
        case 2: return original - 1;   // martes    -> lunes anterior
        case 3: return original + 2;   // miercoles -> viernes de esa semana
        case 4: return original + 1;   // jueves    -> viernes de esa semana
        case 6: return original - 1;   // sabado    -> viernes anterior
        case 7: return original + 1;   // domingo   -> lunes siguiente
        default: return original;      // lunes o viernes: no se mueve
    }
}

// 1) Se arma un arreglo dinamico con los feriados nacionales (calculados con las
//    reglas de feriados.txt) y los extra del anio
// 2) Se ordena por fecha de descanso con QuickSort
// 3) Se pasan a la lista doble
int CalendarioLaboral::feriadosDelAnio(int anio, ListaDoble<Feriado>& lista) {
    lista.vaciar();
    Feriado* arreglo = new Feriado[reglas.getCantidad() + feriadosExtra.getCantidad()];
    int n = 0;

    // ---- Nacionales: cada regla dice como se calcula el dia ----
    Fecha pascua = domingoDePascua(anio);
    Fecha descansoAnterior = pascua;   // para las reglas tipo S
    reglas.recorrerAdelante([&](const ReglaFeriado& r) {
        Fecha original;
        Fecha descanso;
        if (r.getTipo() == 'P') {
            int dias = r.getDiasDesdePascua();
            original = dias < 0 ? pascua - (-dias) : pascua + dias;
            descanso = original;
        } else {
            if (!Fecha::esValida(r.getDia(), r.getMes(), anio)) return;   // 29 de febrero en anio no bisiesto
            original = Fecha(r.getDia(), r.getMes(), anio);
            if (r.getTipo() == 'F') descanso = original;                  // no se traslada
            else if (r.getTipo() == 'T') descanso = trasladar(original);  // ley de 2016
            else descanso = descansoAnterior + 1;                         // 'S': junto al anterior
        }
        *(arreglo + n++) = Feriado(r.getNombre(), original, descanso);
        descansoAnterior = descanso;
    });

    // ---- Extra (del archivo) que caen en ese anio ----
    feriadosExtra.recorrerAdelante([&](const Feriado& extra) {
        if (extra.getFechaDescanso().getAnio() == anio) *(arreglo + n++) = extra;
    });

    quickSort(arreglo, n, [](const Feriado& a, const Feriado& b) {
        return a.getFechaDescanso() < b.getFechaDescanso();
    });
    for (int i = 0; i < n; i++) lista.insertarFinal(*(arreglo + i));
    delete[] arreglo;
    return n;
}

// ============================================================================
//                                CONSULTAS
// ============================================================================

// Arma un hash fecha -> nombre con la lista de feriados extra y busca la fecha
string CalendarioLaboral::buscarFeriadoExtra(const Fecha& f) {
    int tam = tamanioHash(feriadosExtra.getCantidad());
    string* claves;
    string* nombres;
    crearHash(claves, nombres, tam);
    feriadosExtra.recorrerAdelante([&](const Feriado& x) {
        insertarHash(claves, nombres, tam, x.getFechaDescanso().texto(), x.getNombre());
    });
    string* encontrado = buscarHash(claves, nombres, tam, f.texto());
    string nombre = encontrado == nullptr ? "" : *encontrado;
    liberarHash(claves, nombres);
    return nombre;
}

// Primero busca en los extra (con hash); si no esta, calcula los feriados
// de ese anio y los recorre con busqueda secuencial en la lista.
bool CalendarioLaboral::buscarFeriado(const Fecha& f, Feriado& encontrado) {
    string extra = buscarFeriadoExtra(f);
    if (extra != "") {
        encontrado = Feriado(extra, f);
        return true;
    }
    ListaDoble<Feriado> lista;
    feriadosDelAnio(f.getAnio(), lista);
    Feriado* hallado = lista.buscar([&](const Feriado& x) { return x.getFechaDescanso() == f; });
    if (hallado == nullptr) return false;
    encontrado = *hallado;
    return true;
}

bool CalendarioLaboral::esFeriado(const Fecha& f) {
    Feriado aux;
    return buscarFeriado(f, aux);
}

string CalendarioLaboral::nombreFeriado(const Fecha& f) {
    Feriado aux;
    return buscarFeriado(f, aux) ? aux.getNombre() : "";
}

bool CalendarioLaboral::esLaborable(const Fecha& f) {
    return !f.esFinDeSemana() && !esFeriado(f);
}

// Avanza dia por dia (operador ++) hasta encontrar uno laborable
Fecha CalendarioLaboral::siguienteLaborable(const Fecha& f) {
    Fecha d = f;
    ++d;
    while (!esLaborable(d)) ++d;
    return d;
}

// Explica por que un dia no es laborable (el feriado va primero: un feriado en
// sabado se muestra como feriado)
string CalendarioLaboral::motivoNoLaborable(const Fecha& f) {
    Feriado feriado;
    if (buscarFeriado(f, feriado)) return "feriado: " + feriado.getNombre();
    if (f.esFinDeSemana()) return f.nombreDia();
    return "";
}

// ============================================================================
//                              FERIADOS EXTRA
// ============================================================================

// Un extra no puede repetirse ni caer en un dia que ya es feriado
bool CalendarioLaboral::agregarFeriadoExtra(Fecha f, string nombre) {
    if (!Validador::esNombreFeriado(nombre)) return false;
    if (esFeriado(f)) return false;
    feriadosExtra.insertarFinal(Feriado(nombre, f));
    return true;
}

// Cada linea: AAAA-MM-DD;Nombre. Se revisa todo antes de agregarla.
bool CalendarioLaboral::cargarFeriadosExtra(string ruta, int& ignoradas) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;

    string linea;
    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();   // fin de linea de Windows
        if (linea == "") continue;
        size_t pos = linea.find(';');
        bool ok = false;
        if (pos != string::npos && linea.find(';', pos + 1) == string::npos) {
            string fecha = linea.substr(0, pos);
            string nombre = linea.substr(pos + 1);
            ok = Validador::esFecha(fecha) && agregarFeriadoExtra(Fecha(fecha), nombre);
        }
        if (!ok) ignoradas++;
    }
    return true;
}

// Lee las reglas de los feriados nacionales. Lineas que empiezan con # son comentarios.
//   F;1;1;Anio Nuevo    T;24;5;Batalla de Pichincha    S;3;11;...    P;-2;Viernes Santo
bool CalendarioLaboral::cargarFeriadosNacionales(string ruta, int& ignoradas) {
    reglas.vaciar();
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;

    string linea;
    string* campos = new string[5];   // arreglo dinamico con los campos de cada linea
    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();   // fin de linea de Windows
        if (linea == "" || linea.front() == '#') continue;
        int n = 0;   // separa por ';'
        *campos = "";
        for (char c : linea) {
            if (c == ';') {
                n++;
                if (n < 5) *(campos + n) = "";
            } else if (n < 5) {
                *(campos + n) += c;
            }
        }
        n++;
        ReglaFeriado regla;
        if (n == 4 && (*campos == "F" || *campos == "T" || *campos == "S") &&
            Validador::esEnteroEnRango(*(campos + 1), 1, 31) && Validador::esEnteroEnRango(*(campos + 2), 1, 12)) {
            regla = ReglaFeriado((*campos).at(0), stoi(*(campos + 1)), stoi(*(campos + 2)), *(campos + 3));
        } else if (n == 3 && *campos == "P") {
            string dias = *(campos + 1);
            bool negativo = dias != "" && dias.front() == '-';
            if (negativo) dias = dias.substr(1);
            if (Validador::esEnteroEnRango(dias, 0, 100))
                regla = ReglaFeriado(negativo ? -stoi(dias) : stoi(dias), *(campos + 2));
        }
        if (regla.esValida()) reglas.insertarFinal(regla);
        else ignoradas++;
    }
    delete[] campos;
    return true;
}

int CalendarioLaboral::totalFeriadosNacionales() { return reglas.getCantidad(); }

int CalendarioLaboral::totalFeriadosExtra() { return feriadosExtra.getCantidad(); }
void CalendarioLaboral::limpiarFeriadosExtra() { feriadosExtra.vaciar(); }

// ============================================================================
//                           REPORTES EN PANTALLA
// ============================================================================

void CalendarioLaboral::mostrarFeriadosDelAnio(int anio) {
    ListaDoble<Feriado> lista;
    int total = feriadosDelAnio(anio, lista);
    int trasladados = 0;
    cout << "Domingo de Pascua " << anio << ": " << domingoDePascua(anio).textoConDia() << endl;
    cout << "Feriados de " << anio << " (dia en que no se labora):" << endl;
    lista.recorrerAdelante([&](const Feriado& f) {
        cout << "   " << f << endl;
        if (f.fueTrasladado()) trasladados++;
    });
    cout << "Total: " << total << " feriados (" << trasladados << " trasladados)." << endl;
}
