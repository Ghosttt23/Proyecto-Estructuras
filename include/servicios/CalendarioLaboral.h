// ============================================================================
//  CalendarioLaboral.h
//  QUE ES: el calendario de dias laborables de Ecuador.
//  Un dia NO es laborable si es sabado, domingo o feriado nacional.
//  Todos sus metodos son static (como Validador): CalendarioLaboral::esLaborable(f)
//
//  FERIADOS NACIONALES (fecha original):
//   - 1 enero Anio Nuevo, Carnaval (lunes y martes), Viernes Santo y
//     25 diciembre Navidad: NO se trasladan.
//   - 1 mayo, 24 mayo, 10 agosto, 9 octubre, 2 y 3 noviembre: se trasladan
//     segun la Ley reformatoria de 2016:
//        sabado -> viernes anterior      domingo -> lunes siguiente
//        martes -> lunes anterior        miercoles o jueves -> viernes de esa semana
//        lunes o viernes -> no se mueve
//     Caso especial: Difuntos (2 nov) se traslada con la regla y la
//     Independencia de Cuenca es el dia siguiente al Difuntos ya trasladado.
//   - Carnaval y Viernes Santo dependen del Domingo de Pascua, que se
//     calcula con el algoritmo de Gauss / Meeus (computus).
//
//  FERIADOS EXTRA: los que decreta el gobierno o los locales se leen del
//  archivo opcional feriados_extra.txt (AAAA-MM-DD;Nombre) y se guardan en
//  una lista. Para saber si una fecha es feriado extra se busca con hash
//  (fecha -> nombre), armando la tabla desde esa lista.
// ============================================================================
#ifndef SERVICIOS_CALENDARIO_LABORAL_H
#define SERVICIOS_CALENDARIO_LABORAL_H

#include "modelo/Feriado.h"
#include "modelo/FechaGenerada.h"
#include "estructuras/ListaDoble.h"

class CalendarioLaboral {
private:
    static ListaDoble<Feriado> feriadosExtra;   // los leidos de feriados_extra.txt

    static string buscarFeriadoExtra(const Fecha& f);   // con hash: nombre o "" si no es extra

    static Fecha trasladar(Fecha original);   // aplica la regla de traslado de 2016

public:
    static const int FERIADOS_NACIONALES = 11;   // feriados que se calculan cada anio
    static const int MAX_DIAS_RANGO = 366;       // maximo de dias al listar un rango
    static const int MAX_ANIOS_DIA_FIJO = 10;    // maximo de anios al generar fechas de un dia fijo

    // ---- Calculo de los feriados ----
    static Fecha domingoDePascua(int anio);
    // Llena la lista (la vacia antes) con los feriados del anio ordenados por fecha
    // de descanso (QuickSort). Incluye los extra de ese anio. Devuelve cuantos son.
    static int feriadosDelAnio(int anio, ListaDoble<Feriado>& lista);

    // ---- Consultas ----
    static bool buscarFeriado(const Fecha& f, Feriado& encontrado);   // true si f es dia de descanso
    static bool esFeriado(const Fecha& f);
    static string nombreFeriado(const Fecha& f);    // "" si no es feriado
    static bool esLaborable(const Fecha& f);        // ni fin de semana ni feriado
    static Fecha siguienteLaborable(const Fecha& f);   // el primer laborable DESPUES de f
    static string motivoNoLaborable(const Fecha& f);   // "Sabado", "feriado: Navidad" o "" si es laborable

    // ---- Fechas de un dia fijo del mes ----
    // El dia fijo es el dia de "inicio" (ej. 30). Cada mes hasta "fin" se toma ese dia;
    // si no es laborable se corre HACIA ADELANTE al siguiente laborable, y si el mes
    // no tiene ese dia (30 de febrero) pasa al dia 1 del mes siguiente (y de ahi al
    // siguiente laborable). Llena la lista (la vacia antes) y devuelve cuantas genero.
    static int generarFechasDiaFijo(Fecha inicio, Fecha fin, ListaDoble<FechaGenerada>& lista);

    // ---- Feriados extra (archivo feriados_extra.txt) ----
    // Devuelve false si el archivo no existe. Las lineas invalidas, repetidas o que
    // ya son feriado nacional se ignoran y se suman a "ignoradas".
    static bool cargarFeriadosExtra(string ruta, int& ignoradas);
    static bool agregarFeriadoExtra(Fecha f, string nombre);
    static int totalFeriadosExtra();
    static void limpiarFeriadosExtra();

    // ---- Reportes en pantalla ----
    static void mostrarFeriadosDelAnio(int anio);
    static void mostrarDiasLaborables(Fecha inicio, Fecha fin);   // fin no anterior a inicio
    static void mostrarFechasDiaFijo(Fecha inicio, Fecha fin);    // tabla + resumen de meses con 0 o 2 fechas
};

#endif
