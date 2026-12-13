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
//                       FECHAS DE UN DIA FIJO DEL MES
// ============================================================================

// Ejemplo con dia fijo 30, del 2027-01-30 al 2027-04-30:
//   2027-01-30 es sabado          -> se corre al lunes 2027-02-01 (enero queda sin fecha)
//   2027-02-30 no existe          -> pasa al 1 de marzo: lunes 2027-03-01
//   2027-03-30 martes laborable   -> 2027-03-30 (marzo queda con dos fechas)
//   2027-04-30 feriado (Dia del Trabajo trasladado del sabado 1 de mayo) -> lunes 2027-05-03
// Cada mes se vuelve a empezar desde el dia fijo, no desde el dia corrido.
int CalendarioLaboral::generarFechasDiaFijo(Fecha inicio, Fecha fin, ListaDoble<FechaGenerada>& lista) {
    lista.vaciar();
    int diaFijo = inicio.getDia();
    int mes = inicio.getMes();
    int anio = inicio.getAnio();
    int limite = fin.getAnio() * 10000 + fin.getMes() * 100 + fin.getDia();   // fin como AAAAMMDD
    int n = 0;

    // Se compara la fecha programada como numero AAAAMMDD porque puede no existir (2027-02-30)
    while (anio * 10000 + mes * 100 + diaFijo <= limite) {
        Fecha real;          // dia que se va a usar
        Fecha base;          // desde donde se cuentan los dias corridos
        string motivo = "";
        int corridos = 0;

        if (Fecha::esValida(diaFijo, mes, anio)) {
            base = Fecha(diaFijo, mes, anio);
            real = base;
        } else {
            // El mes no tiene ese dia: se cuenta desde el ultimo dia del mes y se pasa al 1 del siguiente
            base = Fecha(Fecha::diasDelMes(mes, anio), mes, anio);
            real = base + 1;
            corridos = 1;
            motivo = "el mes no tiene dia " + to_string(diaFijo);
        }
        // Siempre hacia adelante: mientras no sea laborable se anota el motivo y se avanza un dia
        while (!esLaborable(real)) {
            motivo += (motivo == "" ? "" : ", ") + motivoNoLaborable(real);
            ++real;
            corridos++;
        }
        n++;
        lista.insertarFinal(FechaGenerada(n, diaFijo, mes, anio, real, corridos, motivo));

        // El mes siguiente vuelve a empezar desde el dia fijo
        mes++;
        if (mes > 12) {
            mes = 1;
            anio++;
        }
    }
    return n;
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

// Muestra la tabla de fechas generadas y, con un hash "AAAA-MM" -> cantidad,
// cuenta cuantas fechas reales cayeron en cada mes para avisar los meses con 0 o 2.
void CalendarioLaboral::mostrarFechasDiaFijo(Fecha inicio, Fecha fin) {
    ListaDoble<FechaGenerada> lista;
    int total = generarFechasDiaFijo(inicio, fin, lista);
    cout << "Dia fijo " << inicio.getDia() << ", del " << inicio << " al " << fin
         << " (si no es laborable se corre hacia adelante):" << endl;
    cout << "   #   Programada    Fecha real             Corrido y motivo" << endl;

    int tam = tamanioHash(total);
    string* claves;
    int* fechasPorMes;
    crearHash(claves, fechasPorMes, tam);
    Fecha ultima = inicio;
    int corridas = 0;
    lista.recorrerAdelante([&](const FechaGenerada& g) {
        cout << g << endl;
        Fecha real = g.getFechaReal();
        string clave = real.texto().substr(0, 7);   // "2027-03"
        int* cantidad = buscarHash(claves, fechasPorMes, tam, clave);
        if (cantidad == nullptr) insertarHash(claves, fechasPorMes, tam, clave, 1);
        else (*cantidad)++;
        if (real > ultima) ultima = real;
        if (g.fueCorrida()) corridas++;
    });
    cout << "Total: " << total << " fechas (" << corridas << " corridas)." << endl;

    // Se revisa mes por mes, desde el mes inicial hasta el mes de la ultima fecha
    // (o el de la fecha final, el que sea mas tarde)
    Fecha hasta = ultima > fin ? ultima : fin;
    int mes = inicio.getMes(), anio = inicio.getAnio();
    int especiales = 0;
    cout << endl << "Meses con 0 o con 2 fechas:" << endl;
    while (anio < hasta.getAnio() || (anio == hasta.getAnio() && mes <= hasta.getMes())) {
        string clave = to_string(anio) + "-" + (mes < 10 ? "0" : "") + to_string(mes);
        int* cantidad = buscarHash(claves, fechasPorMes, tam, clave);
        int c = cantidad == nullptr ? 0 : *cantidad;
        if (c != 1) {
            cout << "   " << Fecha::nombreMes(mes) << " " << anio << ": " << c
                 << (c == 1 ? " fecha" : " fechas") << endl;
            especiales++;
        }
        mes++;
        if (mes > 12) {
            mes = 1;
            anio++;
        }
    }
    liberarHash(claves, fechasPorMes);
    if (especiales == 0) cout << "   (ninguno: todos los meses tienen una fecha)" << endl;
    if (ultima > fin)
        cout << "Nota: la ultima fecha real (" << ultima << ") cae despues de la fecha final porque se corrio hacia adelante." << endl;
}
