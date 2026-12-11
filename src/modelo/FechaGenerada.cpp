// ============================================================================
//  FechaGenerada.cpp
//  Implementacion de FechaGenerada: guardar la fecha programada, la real,
//  los dias que se corrio y el motivo, e imprimirla como una fila de tabla.
// ============================================================================
#include "modelo/FechaGenerada.h"
#include <iomanip>   // setw para alinear las columnas

// ---------------------------- Constructores ----------------------------

FechaGenerada::FechaGenerada() {
    numero = 0;
    diaFijo = 1;
    mesProgramado = 1;
    anioProgramado = 2000;
    diasCorridos = 0;
    motivo = "";
    // fechaReal usa el constructor vacio de Fecha
}

FechaGenerada::FechaGenerada(int numero, int diaFijo, int mes, int anio, Fecha real, int corridos, string motivo) {
    this->numero = numero;
    this->diaFijo = diaFijo;
    mesProgramado = mes;
    anioProgramado = anio;
    fechaReal = real;
    diasCorridos = corridos;
    this->motivo = motivo;
}

// ---------------------------- Getters y setters ----------------------------

int FechaGenerada::getNumero() const         { return numero; }
int FechaGenerada::getDiaFijo() const        { return diaFijo; }
int FechaGenerada::getMesProgramado() const  { return mesProgramado; }
int FechaGenerada::getAnioProgramado() const { return anioProgramado; }
Fecha FechaGenerada::getFechaReal() const    { return fechaReal; }
int FechaGenerada::getDiasCorridos() const   { return diasCorridos; }
string FechaGenerada::getMotivo() const      { return motivo; }
void FechaGenerada::setNumero(int n)         { numero = n; }
void FechaGenerada::setFechaReal(Fecha f)    { fechaReal = f; }

bool FechaGenerada::existeDiaProgramado() const {
    return Fecha::esValida(diaFijo, mesProgramado, anioProgramado);
}

bool FechaGenerada::fueCorrida() const { return diasCorridos > 0; }

// Se arma el texto a mano porque la clase Fecha no acepta dias que no existen
string FechaGenerada::textoProgramado() const {
    return to_string(anioProgramado) + "-" + (mesProgramado < 10 ? "0" : "") + to_string(mesProgramado) +
           "-" + (diaFijo < 10 ? "0" : "") + to_string(diaFijo);
}

// ---------------------------- Operador << ----------------------------

ostream& operator<<(ostream& os, const FechaGenerada& f) {
    os << setw(4) << f.numero << ") " << f.textoProgramado() << " -> "
       << left << setw(21) << f.fechaReal.textoConDia() << right;
    if (f.fueCorrida()) os << " +" << f.diasCorridos << " dia(s)  " << f.motivo;
    else os << " sin cambio";
    return os;
}
