// ============================================================================
//  CalendarioLaboral.cpp
//  Implementacion del calendario laborable de Ecuador: Domingo de Pascua,
//  feriados con traslado, feriados extra y dias laborables.
// ============================================================================
#include "servicios/CalendarioLaboral.h"
#include "servicios/Validador.h"
#include "algoritmos/Ordenamiento.h"
#include <fstream>
#include <iomanip>   // setw para alinear la lista

// La tabla hash static se crea una sola vez para todo el programa
TablaHash<string> CalendarioLaboral::feriadosExtra;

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

// 1) Se arma un arreglo dinamico con los 11 feriados nacionales y los extra del anio
// 2) Se ordena por fecha de descanso con QuickSort
// 3) Se pasan a la lista doble
int CalendarioLaboral::feriadosDelAnio(int anio, ListaDoble<Feriado>& lista) {
    lista.vaciar();
    Feriado* arreglo = new Feriado[FERIADOS_NACIONALES + feriadosExtra.getCantidad()];
    int n = 0;

    // ---- No se trasladan ----
    Fecha pascua = domingoDePascua(anio);
    *(arreglo + n++) = Feriado("Anio Nuevo", Fecha(1, 1, anio));
    *(arreglo + n++) = Feriado("Carnaval (lunes)", pascua - 48);
    *(arreglo + n++) = Feriado("Carnaval (martes)", pascua - 47);
    *(arreglo + n++) = Feriado("Viernes Santo", pascua - 2);
    *(arreglo + n++) = Feriado("Navidad", Fecha(25, 12, anio));

    // ---- Se trasladan con la regla ----
    Fecha original = Fecha(1, 5, anio);
    *(arreglo + n++) = Feriado("Dia del Trabajo", original, trasladar(original));
    original = Fecha(24, 5, anio);
    *(arreglo + n++) = Feriado("Batalla de Pichincha", original, trasladar(original));
    original = Fecha(10, 8, anio);
    *(arreglo + n++) = Feriado("Primer Grito de Independencia", original, trasladar(original));
    original = Fecha(9, 10, anio);
    *(arreglo + n++) = Feriado("Independencia de Guayaquil", original, trasladar(original));

    // ---- Caso especial: Difuntos y Cuenca van juntos ----
    Fecha difuntos = Fecha(2, 11, anio);
    Fecha descansoDifuntos = trasladar(difuntos);
    *(arreglo + n++) = Feriado("Dia de los Difuntos", difuntos, descansoDifuntos);
    *(arreglo + n++) = Feriado("Independencia de Cuenca", Fecha(3, 11, anio), descansoDifuntos + 1);

    // ---- Extra (del archivo) que caen en ese anio ----
    feriadosExtra.recorrer([&](const string& fecha, const string& nombre) {
        Fecha f(fecha);
        if (f.getAnio() == anio) *(arreglo + n++) = Feriado(nombre, f);
    });

    Ordenamiento::quickSort(arreglo, n, [](const Feriado& a, const Feriado& b) {
        return a.getFechaDescanso() < b.getFechaDescanso();
    });
    for (int i = 0; i < n; i++) lista.insertarFinal(*(arreglo + i));
    delete[] arreglo;
    return n;
}

// ============================================================================
//                                CONSULTAS
// ============================================================================

// Primero mira la tabla hash de los extra (O(1)); si no esta, calcula los
// feriados de ese anio y los recorre con busqueda secuencial en la lista.
bool CalendarioLaboral::buscarFeriado(const Fecha& f, Feriado& encontrado) {
    string* extra = feriadosExtra.buscar(f.texto());
    if (extra != nullptr) {
        encontrado = Feriado(*extra, f);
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

// ============================================================================
//                              FERIADOS EXTRA
// ============================================================================

// Un extra no puede repetirse ni caer en un dia que ya es feriado
bool CalendarioLaboral::agregarFeriadoExtra(Fecha f, string nombre) {
    if (!Validador::esNombreFeriado(nombre)) return false;
    if (esFeriado(f)) return false;
    feriadosExtra.insertar(f.texto(), nombre);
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

// Recorre el rango con el operador ++ y separa laborables, fines de semana y feriados
void CalendarioLaboral::mostrarDiasLaborables(Fecha inicio, Fecha fin) {
    int laborables = 0, finesDeSemana = 0, feriados = 0;
    cout << "Dias laborables del " << inicio << " al " << fin << ":" << endl;
    for (Fecha d = inicio; d <= fin; ++d) {
        if (d.esFinDeSemana()) {
            finesDeSemana++;
            continue;
        }
        Feriado f;
        if (buscarFeriado(d, f)) {
            cout << "    --  " << d.nombreDia() << " " << d << "  feriado: " << f.getNombre() << endl;
            feriados++;
        } else {
            cout << "   " << setw(3) << laborables + 1 << ") " << d.nombreDia() << " " << d << endl;
            laborables++;
        }
    }
    cout << "Laborables: " << laborables << " | fines de semana: " << finesDeSemana
         << " | feriados entre semana: " << feriados << endl;
}
