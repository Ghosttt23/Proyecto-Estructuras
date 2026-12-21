// ============================================================================
//  Asignatura.cpp
//  Implementacion de Asignatura: datos validados con el Validador.
// ============================================================================
#include "modelo/Asignatura.h"
#include "servicios/Validador.h"

Asignatura::Asignatura() {
    codigo = "";
    nombre = "";
    referencia = "";
    dias = LUN_MIE_VIE;
}

Asignatura::Asignatura(string cod, string nom) {
    codigo = "";
    nombre = "";
    referencia = "";
    dias = LUN_MIE_VIE;

    setCodigo(cod);
    setNombre(nom);
}

Asignatura::Asignatura(string cod, string nom, string ref) {
    codigo = "";
    nombre = "";
    referencia = "";
    dias = LUN_MIE_VIE;

    setCodigo(cod);
    setNombre(nom);
    setReferencia(ref);
}

Asignatura::Asignatura(string cod, string nom, string ref, Dias d) {
    codigo = "";
    nombre = "";
    referencia = "";
    dias = SIN_DIAS;

    setCodigo(cod);
    setNombre(nom);
    setReferencia(ref);
    setDias(d);
}

string Asignatura::getCodigo() const     { return codigo; }
string Asignatura::getNombre() const     { return nombre; }
string Asignatura::getReferencia() const { return referencia; }
Dias Asignatura::getDias() const         { return dias; }

bool Asignatura::setCodigo(string cod) {
    if (!Validador::esCodigo(cod, 2)) return false;
    codigo = cod;
    return true;
}

bool Asignatura::setNombre(string nom) {
    if (!Validador::esMateria(nom)) return false;
    nombre = nom;
    return true;
}

bool Asignatura::setReferencia(string ref) {
    if (ref != "" && !Validador::esEntero(ref)) return false;
    referencia = ref;
    return true;
}

bool Asignatura::setDias(Dias d) {
    if (!esDiasValido((int)d)) return false;
    dias = d;
    return true;
}

bool Asignatura::datosCompletos() const {
    return codigo != "" && nombre != "" && dias != SIN_DIAS;
}

ostream& operator<<(ostream& os, const Asignatura& a) {
    os << a.codigo << " | " << a.nombre;
    if (a.referencia != "") os << " (Ref. " << a.referencia << ")";
    os << " | " << codigoDias(a.dias) << " (" << textoDias(a.dias) << ")";
    return os;
}
