// ============================================================================
//  Feriado.cpp
//  Implementacion de la clase Feriado: guardar sus fechas e imprimirlo.
// ============================================================================
#include "modelo/Feriado.h"
#include <iomanip>   // setw para alinear la tabla de feriados

// ---------------------------- Constructores ----------------------------

Feriado::Feriado() {
    nombre = "";
    // fechaOriginal y fechaDescanso usan el constructor vacio de Fecha
}

Feriado::Feriado(string nombre, Fecha fecha) {
    (*this).nombre = nombre;
    fechaOriginal = fecha;
    fechaDescanso = fecha;
}

Feriado::Feriado(string nombre, Fecha original, Fecha descanso) {
    (*this).nombre = nombre;
    fechaOriginal = original;
    fechaDescanso = descanso;
}

// ---------------------------- Getters y setters ----------------------------

string Feriado::getNombre() const        { return nombre; }
Fecha Feriado::getFechaOriginal() const  { return fechaOriginal; }
Fecha Feriado::getFechaDescanso() const  { return fechaDescanso; }
void Feriado::setNombre(string n)        { nombre = n; }
void Feriado::setFechaOriginal(Fecha f)  { fechaOriginal = f; }
void Feriado::setFechaDescanso(Fecha f)  { fechaDescanso = f; }

bool Feriado::fueTrasladado() const { return fechaOriginal != fechaDescanso; }

// ---------------------------- Operador << ----------------------------

ostream& operator<<(ostream& os, const Feriado& f) {
    os << left << setw(10) << f.fechaDescanso.nombreDia() << right << f.fechaDescanso
       << "  " << f.nombre;
    if (f.fueTrasladado())
        os << " (trasladado del " << f.fechaOriginal.textoConDia() << ")";
    return os;
}
