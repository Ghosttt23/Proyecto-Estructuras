// ============================================================================
//  Movimiento.cpp
//  Implementacion de Movimiento: las horas de la clase salen de la franja.
// ============================================================================
#include "modelo/Movimiento.h"

Movimiento::Movimiento() {
    codigoProfesor = "";
    codigoNrc = "";
    franja = SIN_FRANJA;
    dias = SIN_DIAS;
}

Movimiento::Movimiento(string codProf, string codNrc, Franja f, Dias d, Fecha fec, Hora registro) {
    codigoProfesor = codProf;
    codigoNrc = codNrc;
    franja = f;
    dias = d;
    fecha = fec;
    horaRegistro = registro;
    horaInicio = inicioDeFranja(f);
    horaFin = finDeFranja(f);
}

string Movimiento::getCodigoProfesor() const { return codigoProfesor; }
string Movimiento::getCodigoNrc() const      { return codigoNrc; }
Franja Movimiento::getFranja() const         { return franja; }
Dias Movimiento::getDias() const             { return dias; }
Fecha Movimiento::getFecha() const           { return fecha; }
Hora Movimiento::getHoraRegistro() const     { return horaRegistro; }
Hora Movimiento::getHoraInicio() const       { return horaInicio; }
Hora Movimiento::getHoraFin() const          { return horaFin; }

string Movimiento::generarClave(string codProf, Dias d, Franja f) {
    return codProf + "|" + codigoDias(d) + "|" + to_string((int)f);
}

string Movimiento::claveProfesorFranja() const {
    return generarClave(codigoProfesor, dias, franja);
}

ostream& operator<<(ostream& os, const Movimiento& m) {
    os << m.fecha << " " << m.horaRegistro << " | Prof. " << m.codigoProfesor << " | NRC " << m.codigoNrc
       << " | " << codigoDias(m.dias) << " | Franja " << (int)m.franja << " (" << m.horaInicio << " - " << m.horaFin
       << ")";
    return os;
}
