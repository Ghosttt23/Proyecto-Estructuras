// ============================================================================
//  Movimiento.h
//  QUE ES: el registro de UNA asignacion: el profesor tomo un NRC.
//  Guarda:
//   - codigo del profesor y codigo del NRC
//   - los dias (LMV o MJ) y la franja del NRC con su hora de inicio y de fin
//     (salen del NRC, no se escriben a mano)
//   - la fecha del registro (automatica: la del sistema)
//   - la hora del registro (automatica, o escrita para simular)
//
//  En la asignacion solo se asigna y se genera el movimiento: no se edita.
// ============================================================================
#ifndef MODELO_MOVIMIENTO_H
#define MODELO_MOVIMIENTO_H

#include "modelo/Franja.h"
#include "modelo/Fecha.h"

class Movimiento {
private:
    string codigoProfesor;
    string codigoNrc;
    Franja franja;
    Dias dias;            // LMV o MJ
    Fecha fecha;          // dia del registro
    Hora horaRegistro;    // hora del registro
    Hora horaInicio;      // inicio de la franja
    Hora horaFin;         // fin de la franja

public:
    // ---- Constructores sobrecargados ----
    Movimiento();
    Movimiento(string codProf, string codNrc, Franja f, Dias d, Fecha fec, Hora registro);

    // ---- Getters ----
    string getCodigoProfesor() const;
    string getCodigoNrc() const;
    Franja getFranja() const;
    Dias getDias() const;
    Fecha getFecha() const;
    Hora getHoraRegistro() const;
    Hora getHoraInicio() const;
    Hora getHoraFin() const;

    // Claves para las tablas hash: un profesor no puede tener dos NRCs en la
    // misma franja de los MISMOS dias (LMV franja 1 y MJ franja 1 si puede).
    string claveProfesorFranja() const;                        // "0001|LMV|3"
    static string generarClave(string codProf, Dias d, Franja f);

    // Imprime: 2026-12-20 18:30 | Prof. 0001 | NRC 0003 | LMV | Franja 3 (11:00 - 13:00)
    friend ostream& operator<<(ostream& os, const Movimiento& m);
};

#endif
