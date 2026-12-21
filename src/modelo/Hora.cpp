// ============================================================================
//  Hora.cpp
//  Implementacion de la clase Hora: construir, validar, comparar e imprimir horas.
// ============================================================================
#include "modelo/Hora.h"
#include <ctime>     // time y localtime: leer el reloj de la computadora
#include <iomanip>   // setw y setfill: imprimir 07:05 en vez de 7:5

// ---------------------------- Constructores ----------------------------

Hora::Hora() {
    horas = 0;
    minutos = 0;
}

Hora::Hora(int h, int m) {
    horas = 0;
    minutos = 0;

    setHoras(h);       // los setters validan el rango
    setMinutos(m);
}

// Separa "HH:MM" en horas y minutos. Restar '0' convierte un caracter en su numero.
Hora::Hora(string texto) {
    horas = 0;
    minutos = 0;

    if (esValida(texto)) {
        horas   = (texto.at(0) - '0') * 10 + (texto.at(1) - '0');
        minutos = (texto.at(3) - '0') * 10 + (texto.at(4) - '0');
    }
}

// ---------------------------- Funciones static ----------------------------

// Valida exactamente 5 caracteres "HH:MM" con horas 00-23 y minutos 00-59
bool Hora::esValida(string texto) {
    if (texto.length() != 5 || texto.at(2) != ':') return false;
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (texto.at(i) < '0' || texto.at(i) > '9') return false;
    }
    int h = (texto.at(0) - '0') * 10 + (texto.at(1) - '0');
    int m = (texto.at(3) - '0') * 10 + (texto.at(4) - '0');
    return h <= 23 && m <= 59;
}

// time(nullptr) = segundos desde 1970; localtime los pasa a la hora local
Hora Hora::horaActual() {
    time_t ahora = time(nullptr);
    tm* t = localtime(&ahora);
    return Hora((*t).tm_hour, (*t).tm_min);
}

// Convierte minutos totales a hora; se ajusta al rango de un dia (0 a 1439)
Hora Hora::desdeMinutos(int totales) {
    const int DIA = 24 * 60;
    totales = ((totales % DIA) + DIA) % DIA;   // tambien corrige valores negativos
    return Hora(totales / 60, totales % 60);
}

// ---------------------------- Getters y setters ----------------------------

int Hora::getHoras() const   { return horas; }
int Hora::getMinutos() const { return minutos; }

void Hora::setHoras(int h)   { horas = (h >= 0 && h <= 23) ? h : 0; }
void Hora::setMinutos(int m) { minutos = (m >= 0 && m <= 59) ? m : 0; }

int Hora::enMinutos() const { return horas * 60 + minutos; }

string Hora::texto() const {
    string hh = (horas < 10 ? "0" : "") + to_string(horas);
    string mm = (minutos < 10 ? "0" : "") + to_string(minutos);
    return hh + ":" + mm;
}

// ---------------------------- Operadores ----------------------------

Hora Hora::operator+(int mins) const { return desdeMinutos(enMinutos() + mins); }
Hora Hora::operator-(int mins) const { return desdeMinutos(enMinutos() - mins); }

bool Hora::operator<(const Hora& o) const  { return enMinutos() <  o.enMinutos(); }
bool Hora::operator>(const Hora& o) const  { return enMinutos() >  o.enMinutos(); }
bool Hora::operator<=(const Hora& o) const { return enMinutos() <= o.enMinutos(); }
bool Hora::operator>=(const Hora& o) const { return enMinutos() >= o.enMinutos(); }
bool Hora::operator==(const Hora& o) const { return enMinutos() == o.enMinutos(); }
bool Hora::operator!=(const Hora& o) const { return enMinutos() != o.enMinutos(); }

ostream& operator<<(ostream& os, const Hora& h) {
    os << setw(2) << setfill('0') << h.horas << ":"
       << setw(2) << setfill('0') << h.minutos << setfill(' ');
    return os;
}
