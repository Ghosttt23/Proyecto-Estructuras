// ============================================================================
//  CalendarioLaboral.h
//  QUE ES: el calendario de dias laborables de Ecuador.
//  Un dia NO es laborable si es sabado, domingo o feriado nacional.
//  Todos sus metodos son static (como Validador): CalendarioLaboral::esLaborable(f)
//
//  FERIADOS NACIONALES: sus nombres y fechas se leen de feriados.txt (no
//  estan escritos en el codigo); aqui solo se programan las REGLAS de calculo.
//  Con el archivo que trae el proyecto (fecha original):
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
#include "modelo/ReglaFeriado.h"
#include "estructuras/ListaDoble.h"

class CalendarioLaboral {
private:
    static ListaDoble<Feriado> feriadosExtra;   // los leidos de feriados_extra.txt
    static ListaDoble<ReglaFeriado> reglas;     // feriados nacionales leidos de feriados.txt

    static string buscarFeriadoExtra(const Fecha& f);   // con hash: nombre o "" si no es extra

    static Fecha trasladar(Fecha original);   // aplica la regla de traslado de 2016

public:
    static const int MAX_DIAS_RANGO = 366;       // hasta cuantos dias adelante se busca el proximo feriado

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

    // ---- Feriados nacionales (archivo feriados.txt) ----
    // Devuelve false si el archivo no existe. Las lineas invalidas se suman a "ignoradas".
    static bool cargarFeriadosNacionales(string ruta, int& ignoradas);
    static int totalFeriadosNacionales();
    // ---- Feriados extra (archivo feriados_extra.txt) ----
    // Devuelve false si el archivo no existe. Las lineas invalidas, repetidas o que
    // ya son feriado nacional se ignoran y se suman a "ignoradas".
    static bool cargarFeriadosExtra(string ruta, int& ignoradas);
    static bool agregarFeriadoExtra(Fecha f, string nombre);
    static int totalFeriadosExtra();
    static void limpiarFeriadosExtra();

    // ---- Reportes en pantalla ----
    static void mostrarFeriadosDelAnio(int anio);
};

#endif
