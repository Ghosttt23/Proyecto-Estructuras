// ============================================================================
//  Franja.cpp
//  Calcula las horas de cada franja a partir de su numero.
// ============================================================================
#include "modelo/Franja.h"

bool esFranjaValida(int numero) {
    return numero >= 1 && numero <= TOTAL_FRANJAS;
}

Franja franjaDesdeNumero(int numero) {
    if (!esFranjaValida(numero)) return SIN_FRANJA;
    return (Franja)numero;
}

// Franja 1 -> 07:00, cada franja siguiente empieza 2 horas despues
Hora inicioDeFranja(Franja f) {
    if (f == SIN_FRANJA) return Hora(0, 0);
    return Hora(PRIMERA_HORA + ((int)f - 1) * 2, 0);
}

Hora finDeFranja(Franja f) {
    if (f == SIN_FRANJA) return Hora(0, 0);
    return inicioDeFranja(f) + DURACION_FRANJA;
}

string textoFranja(Franja f) {
    if (f == SIN_FRANJA) return "sin franja";
    return to_string((int)f) + " (" + inicioDeFranja(f).texto() + " - " + finDeFranja(f).texto() + ")";
}

// 07:00 y 08:59 -> franja 1 ; 09:00 -> franja 2. Antes de 07:00 o desde 21:00 no hay franja.
Franja franjaQueContiene(Hora h) {
    int desdeInicio = h.enMinutos() - PRIMERA_HORA * 60;
    if (desdeInicio < 0) return SIN_FRANJA;
    return franjaDesdeNumero(desdeInicio / DURACION_FRANJA + 1);
}

bool permiteEntrada(Franja f, Hora h) {
    if (f == SIN_FRANJA) return false;
    Hora inicio = inicioDeFranja(f);
    return h >= inicio && h <= inicio + TOLERANCIA;
}

bool permiteSalida(Franja f, Hora h) {
    if (f == SIN_FRANJA) return false;
    Hora fin = finDeFranja(f);
    return h >= fin - TOLERANCIA && h <= fin;
}

// ---------------------------- Dias ----------------------------

bool esDiasValido(int numero) {
    return numero >= 1 && numero <= TOTAL_DIAS;
}

Dias diasDesdeNumero(int numero) {
    if (!esDiasValido(numero)) return SIN_DIAS;
    return (Dias)numero;
}

Dias diasDesdeTexto(string texto) {
    for (size_t i = 0; i < texto.length(); i++) texto[i] = (char)toupper((unsigned char)texto[i]);
    if (texto == "LMV") return LUN_MIE_VIE;
    if (texto == "MJ") return MAR_JUE;
    return SIN_DIAS;
}

string codigoDias(Dias d) {
    if (d == LUN_MIE_VIE) return "LMV";
    if (d == MAR_JUE) return "MJ";
    return "-";
}

string textoDias(Dias d) {
    if (d == LUN_MIE_VIE) return "Lunes, Miercoles y Viernes";
    if (d == MAR_JUE) return "Martes y Jueves";
    return "sin dias";
}

// Lunes (1), miercoles (3) y viernes (5) son impares; martes (2) y jueves (4) pares.
Dias diasDelDia(int diaSemana) {
    if (diaSemana < 1 || diaSemana > DIAS_SEMANA_CLASE) return SIN_DIAS;
    return diaSemana % 2 == 1 ? LUN_MIE_VIE : MAR_JUE;
}

bool seDictaEl(Dias d, int diaSemana) {
    return d != SIN_DIAS && diasDelDia(diaSemana) == d;
}

string nombreDiaSemana(int diaSemana) {
    switch (diaSemana) {
        case 1: return "Lunes";
        case 2: return "Martes";
        case 3: return "Miercoles";
        case 4: return "Jueves";
        case 5: return "Viernes";
        case 6: return "Sabado";
        case 7: return "Domingo";
    }
    return "";
}
