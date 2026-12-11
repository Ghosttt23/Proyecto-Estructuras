// ============================================================================
//  pruebaCalendario.cpp
//  Prueba la clase Fecha (operadores), el Domingo de Pascua, los feriados
//  de Ecuador con sus traslados, el calculo del siguiente dia laborable y
//  la generacion de fechas de un dia fijo del mes.
//  Compilar: g++ -Iinclude pruebas/pruebaCalendario.cpp src/servicios/CalendarioLaboral.cpp
//            src/servicios/Validador.cpp src/modelo/Fecha.cpp src/modelo/Feriado.cpp
//            src/modelo/FechaGenerada.cpp src/modelo/Hora.cpp -o pruebaCalendario
// ============================================================================
#include "servicios/CalendarioLaboral.h"
#include "servicios/Validador.h"
#include "Comprobar.h"

// true si en la fecha "texto" no se labora por el feriado "nombre"
static bool esFeriadoLlamado(string texto, string nombre) {
    return CalendarioLaboral::nombreFeriado(Fecha(texto)) == nombre;
}

// Cuantas fechas reales de la lista caen en ese mes y anio
static int fechasEnMes(const ListaDoble<FechaGenerada>& lista, int mes, int anio) {
    int total = 0;
    lista.recorrerAdelante([&](const FechaGenerada& g) {
        if (g.getFechaReal().getMes() == mes && g.getFechaReal().getAnio() == anio) total++;
    });
    return total;
}

// Devuelve un puntero a la fecha generada numero n (busqueda secuencial en la lista)
static FechaGenerada* generadaNumero(ListaDoble<FechaGenerada>& lista, int n) {
    return lista.buscar([&](const FechaGenerada& g) { return g.getNumero() == n; });
}

int main() {
    cout << "--- Fecha: constructores y validacion ---" << endl;
    comprobar(Fecha(14, 12, 2026).texto() == "2026-12-14", "Fecha(14,12,2026) -> 2026-12-14");
    comprobar(Fecha("2026-12-14") == Fecha(14, 12, 2026), "constructor con texto igual al de enteros");
    comprobar(Fecha(30, 2, 2026) == Fecha(), "30 de febrero no existe -> fecha por defecto");
    comprobar(!Fecha::esValida("2027-02-29") && Fecha::esValida("2028-02-29"), "29 feb solo en bisiesto");
    Fecha f(31, 1, 2026);
    comprobar(!f.setMes(2) && f.getMes() == 1, "setMes no deja 31 de febrero");
    comprobar(f.setDia(15) && f.getDia() == 15, "setDia valido");
    comprobar(Fecha(14, 12, 2026).nombreDia() == "Lunes", "2026-12-14 es lunes (Zeller)");
    comprobar(Fecha(12, 12, 2026).esFinDeSemana(), "2026-12-12 es fin de semana");

    cout << "--- Fecha: operadores ---" << endl;
    Fecha finDeAnio(31, 12, 2026);
    comprobar(finDeAnio + 1 == Fecha(1, 1, 2027), "31 dic 2026 + 1 = 1 ene 2027");
    Fecha bisiesto(28, 2, 2028);
    ++bisiesto;
    comprobar(bisiesto == Fecha(29, 2, 2028), "++(28 feb 2028) = 29 feb 2028 (bisiesto)");
    comprobar(Fecha(28, 2, 2027) + 1 == Fecha(1, 3, 2027), "28 feb 2027 + 1 = 1 mar 2027");
    Fecha enero(1, 1, 2027);
    Fecha antes = enero--;
    comprobar(antes == Fecha(1, 1, 2027) && enero == Fecha(31, 12, 2026), "post-decremento: devuelve la fecha vieja y retrocede");
    comprobar(Fecha(1, 3, 2028) - 1 == Fecha(29, 2, 2028), "1 mar 2028 - 1 = 29 feb 2028");
    comprobar(Fecha(10, 12, 2026) + (-3) == Fecha(7, 12, 2026), "sumar dias negativos retrocede");
    comprobar(Fecha(1, 1, 2026) < Fecha(2, 1, 2026) && Fecha(1, 2, 2026) > Fecha(31, 1, 2026), "< y > entre meses");
    comprobar(Fecha(5, 5, 2026) <= Fecha(5, 5, 2026) && Fecha(5, 5, 2026) >= Fecha(5, 5, 2026), "<= y >= con fechas iguales");
    comprobar(Fecha(5, 5, 2026) != Fecha(6, 5, 2026), "!=");

    cout << "--- Domingo de Pascua (Gauss / Meeus) ---" << endl;
    comprobar(CalendarioLaboral::domingoDePascua(2025) == Fecha(20, 4, 2025), "Pascua 2025: 20 de abril");
    comprobar(CalendarioLaboral::domingoDePascua(2026) == Fecha(5, 4, 2026), "Pascua 2026: 5 de abril");
    comprobar(CalendarioLaboral::domingoDePascua(2027) == Fecha(28, 3, 2027), "Pascua 2027: 28 de marzo");
    comprobar(CalendarioLaboral::domingoDePascua(2024) == Fecha(31, 3, 2024), "Pascua 2024: 31 de marzo");
    comprobar(CalendarioLaboral::domingoDePascua(2000) == Fecha(23, 4, 2000), "Pascua 2000: 23 de abril");

    cout << "--- Feriados 2026 ---" << endl;
    comprobar(esFeriadoLlamado("2026-01-01", "Anio Nuevo"), "1 ene 2026 (jueves) Anio Nuevo");
    comprobar(esFeriadoLlamado("2026-02-16", "Carnaval (lunes)") && esFeriadoLlamado("2026-02-17", "Carnaval (martes)"), "Carnaval 16 y 17 feb");
    comprobar(esFeriadoLlamado("2026-04-03", "Viernes Santo"), "Viernes Santo 3 abr");
    comprobar(esFeriadoLlamado("2026-05-01", "Dia del Trabajo"), "1 may (viernes) sin traslado");
    comprobar(esFeriadoLlamado("2026-05-25", "Batalla de Pichincha"), "Pichincha lunes 25 may (del domingo 24)");
    comprobar(!CalendarioLaboral::esFeriado(Fecha(24, 5, 2026)), "el domingo 24 may ya no es el dia de descanso");
    comprobar(esFeriadoLlamado("2026-08-10", "Primer Grito de Independencia"), "10 ago (lunes)");
    comprobar(esFeriadoLlamado("2026-10-09", "Independencia de Guayaquil"), "9 oct (viernes)");
    comprobar(esFeriadoLlamado("2026-11-02", "Dia de los Difuntos") && esFeriadoLlamado("2026-11-03", "Independencia de Cuenca"), "2 y 3 nov");
    comprobar(esFeriadoLlamado("2026-12-25", "Navidad"), "25 dic (viernes)");

    ListaDoble<Feriado> lista;
    comprobar(CalendarioLaboral::feriadosDelAnio(2026, lista) == 11 && lista.getCantidad() == 11, "2026 tiene 11 feriados");
    bool enOrden = true;
    Fecha anterior(1, 1, 2000);
    lista.recorrerAdelante([&](const Feriado& x) {
        if (x.getFechaDescanso() < anterior) enOrden = false;
        anterior = x.getFechaDescanso();
    });
    comprobar(enOrden, "la lista sale ordenada por fecha (QuickSort)");
    Feriado pichincha;
    comprobar(CalendarioLaboral::buscarFeriado(Fecha(25, 5, 2026), pichincha) && pichincha.fueTrasladado() &&
              pichincha.getFechaOriginal() == Fecha(24, 5, 2026), "Pichincha 2026 fue trasladado desde el 24 may");

    cout << "--- Feriados 2027 (traslados) ---" << endl;
    comprobar(esFeriadoLlamado("2027-08-09", "Primer Grito de Independencia") && !CalendarioLaboral::esFeriado(Fecha(10, 8, 2027)),
              "10 ago 2027 (martes) -> lunes 9 ago");
    comprobar(esFeriadoLlamado("2027-10-08", "Independencia de Guayaquil"), "9 oct 2027 (sabado) -> viernes 8 oct");
    comprobar(esFeriadoLlamado("2027-05-24", "Batalla de Pichincha"), "Pichincha 2027 lunes 24 may sin traslado");
    comprobar(esFeriadoLlamado("2027-11-01", "Dia de los Difuntos") && esFeriadoLlamado("2027-11-02", "Independencia de Cuenca"),
              "Difuntos lunes 1 nov y Cuenca martes 2 nov 2027");

    cout << "--- Dias laborables ---" << endl;
    comprobar(CalendarioLaboral::esLaborable(Fecha(14, 12, 2026)), "lunes 14 dic 2026 es laborable");
    comprobar(!CalendarioLaboral::esLaborable(Fecha(12, 12, 2026)), "sabado 12 dic 2026 no es laborable");
    comprobar(!CalendarioLaboral::esLaborable(Fecha(25, 5, 2026)), "lunes 25 may 2026 (feriado) no es laborable");
    comprobar(CalendarioLaboral::siguienteLaborable(Fecha(12, 12, 2026)) == Fecha(14, 12, 2026), "sabado 12 dic 2026 -> lunes 14 dic");
    comprobar(CalendarioLaboral::siguienteLaborable(Fecha(23, 5, 2026)) == Fecha(26, 5, 2026), "sabado 23 may 2026 -> martes 26 (salta Pichincha)");
    comprobar(CalendarioLaboral::siguienteLaborable(Fecha(31, 12, 2026)) == Fecha(4, 1, 2027), "31 dic 2026 -> lunes 4 ene 2027 (salta Anio Nuevo)");
    comprobar(!Validador::esDiaLaborable("2026-05-25") && Validador::esDiaLaborable("2026-12-14"), "Validador::esDiaLaborable usa el calendario");

    cout << "--- Fechas de un dia fijo del mes ---" << endl;
    ListaDoble<FechaGenerada> generadas;
    // Dia 30, del 2027-01-30 al 2027-04-30:
    //   ene 30 sabado -> lun 1 feb | feb 30 no existe -> lun 1 mar | mar 30 martes -> igual
    //   abr 30 viernes ES FERIADO: Dia del Trabajo (sabado 1 de mayo trasladado al viernes
    //   anterior), por eso se corre al lunes 2027-05-03 y no queda en 2027-04-30.
    int cuantas = CalendarioLaboral::generarFechasDiaFijo(Fecha(30, 1, 2027), Fecha(30, 4, 2027), generadas);
    comprobar(cuantas == 4 && generadas.getCantidad() == 4, "dia 30 de enero a abril 2027: 4 fechas");
    comprobar(generadaNumero(generadas, 1)->getFechaReal() == Fecha(1, 2, 2027), "1) sab 2027-01-30 -> lun 2027-02-01");
    comprobar(generadaNumero(generadas, 1)->getDiasCorridos() == 2 && generadaNumero(generadas, 1)->getMotivo() == "Sabado, Domingo",
              "   se corrio 2 dias: Sabado, Domingo");
    comprobar(generadaNumero(generadas, 2)->getFechaReal() == Fecha(1, 3, 2027) && !generadaNumero(generadas, 2)->existeDiaProgramado(),
              "2) 2027-02-30 no existe -> 2027-03-01");
    comprobar(generadaNumero(generadas, 2)->getMotivo() == "el mes no tiene dia 30" && generadaNumero(generadas, 2)->textoProgramado() == "2027-02-30",
              "   motivo: el mes no tiene dia 30");
    comprobar(generadaNumero(generadas, 3)->getFechaReal() == Fecha(30, 3, 2027) && !generadaNumero(generadas, 3)->fueCorrida(),
              "3) 2027-03-30 sin cambio (vuelve al dia fijo, no al dia corrido)");
    comprobar(generadaNumero(generadas, 4)->getFechaReal() == Fecha(3, 5, 2027) &&
              generadaNumero(generadas, 4)->getMotivo() == "feriado: Dia del Trabajo, Sabado, Domingo",
              "4) 2027-04-30 feriado (Dia del Trabajo) -> lun 2027-05-03");
    comprobar(fechasEnMes(generadas, 1, 2027) == 0 && fechasEnMes(generadas, 3, 2027) == 2, "enero queda con 0 fechas y marzo con 2");
    CalendarioLaboral::generarFechasDiaFijo(Fecha(15, 1, 2026), Fecha(14, 3, 2026), generadas);
    comprobar(generadas.getCantidad() == 2, "dia 15 hasta el 14 de marzo: solo enero y febrero");
    comprobar(generadaNumero(generadas, 2)->getFechaReal() == Fecha(18, 2, 2026) &&
              generadaNumero(generadas, 2)->getMotivo() == "Domingo, feriado: Carnaval (lunes), feriado: Carnaval (martes)",
              "dom 15 feb 2026 -> mie 18 feb (salta Carnaval)");
    comprobar(Fecha(29, 2, 2028).sumarAnios(10) == Fecha(28, 2, 2038), "29 feb 2028 + 10 anios = 28 feb 2038");

    cout << "--- Feriados extra ---" << endl;
    comprobar(CalendarioLaboral::agregarFeriadoExtra(Fecha(6, 12, 2027), "Fundacion de Quito"), "se agrega un feriado extra");
    comprobar(!CalendarioLaboral::esLaborable(Fecha(6, 12, 2027)), "el lunes 6 dic 2027 ya no es laborable");
    comprobar(!CalendarioLaboral::agregarFeriadoExtra(Fecha(6, 12, 2027), "Otro"), "no se repite la misma fecha");
    comprobar(!CalendarioLaboral::agregarFeriadoExtra(Fecha(25, 12, 2027), "Navidad bis"), "no se agrega sobre un feriado nacional");
    comprobar(!CalendarioLaboral::agregarFeriadoExtra(Fecha(7, 12, 2027), "X;Y"), "nombre invalido no");
    comprobar(CalendarioLaboral::feriadosDelAnio(2027, lista) == 12, "2027 queda con 11 + 1 extra");
    CalendarioLaboral::limpiarFeriadosExtra();
    comprobar(CalendarioLaboral::esLaborable(Fecha(6, 12, 2027)), "al limpiar los extra vuelve a ser laborable");

    return resumen();
}
