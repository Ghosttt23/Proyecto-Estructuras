// ============================================================================
//  Franja.h
//  QUE ES: las 7 franjas horarias fijas de 2 horas en las que se dicta un NRC.
//      1) 07-09  2) 09-11  3) 11-13  4) 13-15  5) 15-17  6) 17-19  7) 19-21
//  Es un ENUM: el usuario elige del 1 al 7 en un menu; las horas NUNCA se
//  escriben a mano, se calculan con el numero de la franja.
//
//  Tambien aplica la regla de los 10 minutos de tolerancia de la asistencia:
//      entrada: desde el inicio hasta 10 min despues   (07:00 a 07:10)
//      salida : desde 10 min antes del fin hasta el fin (08:50 a 09:00)
// ============================================================================
#ifndef MODELO_FRANJA_H
#define MODELO_FRANJA_H

#include "modelo/Hora.h"

enum Franja {
    SIN_FRANJA = 0,
    FRANJA_07_09 = 1,
    FRANJA_09_11 = 2,
    FRANJA_11_13 = 3,
    FRANJA_13_15 = 4,
    FRANJA_15_17 = 5,
    FRANJA_17_19 = 6,
    FRANJA_19_21 = 7
};

const int TOTAL_FRANJAS = 7;
const int PRIMERA_HORA = 7;        // la franja 1 empieza a las 07:00
const int DURACION_FRANJA = 120;   // minutos de cada franja
const int TOLERANCIA = 10;         // minutos para marcar entrada / salida

bool esFranjaValida(int numero);          // 1 a 7
Franja franjaDesdeNumero(int numero);     // 3 -> FRANJA_11_13 ; 9 -> SIN_FRANJA
Hora inicioDeFranja(Franja f);            // FRANJA_11_13 -> 11:00
Hora finDeFranja(Franja f);               // FRANJA_11_13 -> 13:00
string textoFranja(Franja f);             // "3 (11:00 - 13:00)"
Franja franjaQueContiene(Hora h);         // 07:30 -> FRANJA_07_09 ; 21:00 -> SIN_FRANJA
bool permiteEntrada(Franja f, Hora h);    // h esta en la ventana de entrada
bool permiteSalida(Franja f, Hora h);     // h esta en la ventana de salida

// ----------------------------------------------------------------------------
//  DIAS: cada asignatura se dicta en uno de dos grupos de dias.
//      LMV) lunes, miercoles y viernes      MJ) martes y jueves
//  En asignaturas.txt va como 4to campo: 04;Estadistica;36142;LMV
//  Un profesor puede tener la MISMA franja en LMV y en MJ: no chocan.
// ----------------------------------------------------------------------------
enum Dias {
    SIN_DIAS = 0,
    LUN_MIE_VIE = 1,
    MAR_JUE = 2
};

const int TOTAL_DIAS = 2;           // grupos de dias (LMV y MJ)
const int DIAS_SEMANA_CLASE = 5;    // lunes a viernes

bool esDiasValido(int numero);            // 1 o 2
Dias diasDesdeNumero(int numero);         // 1 -> LUN_MIE_VIE ; 3 -> SIN_DIAS
Dias diasDesdeTexto(string texto);        // "LMV" -> LUN_MIE_VIE ; "MJ" -> MAR_JUE ; otro -> SIN_DIAS
string codigoDias(Dias d);                // "LMV" o "MJ"
string textoDias(Dias d);                 // "Lunes, Miercoles y Viernes"
Dias diasDelDia(int diaSemana);           // 1 = lunes ... 7 = domingo -> grupo que se dicta ese dia
bool seDictaEl(Dias d, int diaSemana);    // LUN_MIE_VIE y 3 (miercoles) -> true
string nombreDiaSemana(int diaSemana);    // 1 -> "Lunes"

#endif
