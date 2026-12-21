// ============================================================================
//  Nrc.cpp
//  Implementacion de Nrc: datos validados con el Validador.
// ============================================================================
#include "modelo/Nrc.h"
#include "servicios/Validador.h"

Nrc::Nrc() {
    codigo = "";
    descripcion = "";
    codigoAsignatura = "";
    franja = SIN_FRANJA;
    dias = SIN_DIAS;
}

Nrc::Nrc(string cod, string desc, string codAsig, Franja f) {
    codigo = "";
    descripcion = "";
    codigoAsignatura = "";
    franja = SIN_FRANJA;
    dias = LUN_MIE_VIE;

    setCodigo(cod);
    setDescripcion(desc);
    setCodigoAsignatura(codAsig);
    setFranja(f);
}

Nrc::Nrc(string cod, string desc, string codAsig, Franja f, Dias d) {
    codigo = "";
    descripcion = "";
    codigoAsignatura = "";
    franja = SIN_FRANJA;
    dias = SIN_DIAS;

    setCodigo(cod);
    setDescripcion(desc);
    setCodigoAsignatura(codAsig);
    setFranja(f);
    setDias(d);
}

string Nrc::getCodigo() const           { return codigo; }
string Nrc::getDescripcion() const      { return descripcion; }
string Nrc::getCodigoAsignatura() const { return codigoAsignatura; }
Franja Nrc::getFranja() const           { return franja; }
Dias Nrc::getDias() const               { return dias; }

bool Nrc::setCodigo(string cod) {
    if (!Validador::esCodigo(cod, 4)) return false;
    codigo = cod;
    return true;
}

bool Nrc::setDescripcion(string desc) {
    if (!Validador::esDescripcion(desc)) return false;
    descripcion = desc;
    return true;
}

bool Nrc::setCodigoAsignatura(string cod) {
    if (!Validador::esCodigo(cod, 2)) return false;
    codigoAsignatura = cod;
    return true;
}

bool Nrc::setFranja(Franja f) {
    if (!esFranjaValida((int)f)) return false;
    franja = f;
    return true;
}

bool Nrc::setDias(Dias d) {
    if (!esDiasValido((int)d)) return false;
    dias = d;
    return true;
}

bool Nrc::datosCompletos() const {
    return codigo != "" && descripcion != "" && codigoAsignatura != "" && franja != SIN_FRANJA && dias != SIN_DIAS;
}

ostream& operator<<(ostream& os, const Nrc& n) {
    os << "NRC " << n.codigo << " | Asig. " << n.codigoAsignatura << " | " << codigoDias(n.dias) << " | Franja "
       << textoFranja(n.franja) << " | " << n.descripcion;
    return os;
}
