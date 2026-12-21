// ============================================================================
//  Persona.cpp
//  Implementacion de Persona: datos personales validados.
// ============================================================================
#include "modelo/Persona.h"
#include "servicios/Validador.h"

Persona::Persona() {
    cedula = "";
    nombre = "";
    apellido = "";
}

Persona::Persona(string ced, string nom, string ape) {
    cedula = "";
    nombre = "";
    apellido = "";

    setCedula(ced);
    setNombre(nom);
    setApellido(ape);
}

Persona::~Persona() {
}

string Persona::getCedula() const   { return cedula; }
string Persona::getNombre() const   { return nombre; }
string Persona::getApellido() const { return apellido; }
string Persona::nombreCompleto() const { return apellido + " " + nombre; }

bool Persona::setCedula(string ced) {
    if (!Validador::esCedula(ced)) return false;
    cedula = ced;
    return true;
}

bool Persona::setNombre(string nom) {
    if (!Validador::esNombre(nom)) return false;
    nombre = nom;
    return true;
}

bool Persona::setApellido(string ape) {
    if (!Validador::esNombre(ape)) return false;
    apellido = ape;
    return true;
}

bool Persona::datosCompletos() const {
    return cedula != "" && nombre != "" && apellido != "";
}

void Persona::mostrar(ostream& os) const {
    os << apellido << " " << nombre << " | Cedula " << cedula;
}

ostream& operator<<(ostream& os, const Persona& p) {
    p.mostrar(os);   // virtual: si p es un Profesor se usa Profesor::mostrar
    return os;
}
