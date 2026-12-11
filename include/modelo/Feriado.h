// ============================================================================
//  Feriado.h
//  QUE ES: un feriado nacional (o extra) de Ecuador.
//  Guarda DOS fechas porque algunos feriados se trasladan por ley:
//   - fechaOriginal: el dia que se conmemora (domingo 24 de mayo de 2026)
//   - fechaDescanso: el dia que realmente no se trabaja (lunes 25 de mayo)
//  Si las dos son iguales, el feriado no se traslado.
// ============================================================================
#ifndef MODELO_FERIADO_H
#define MODELO_FERIADO_H

#include "modelo/Fecha.h"

class Feriado {
private:
    string nombre;         // "Batalla de Pichincha"
    Fecha fechaOriginal;   // dia de la conmemoracion
    Fecha fechaDescanso;   // dia en que no se labora

public:
    // ---- Constructores sobrecargados ----
    Feriado();
    Feriado(string nombre, Fecha fecha);                     // no se traslada
    Feriado(string nombre, Fecha original, Fecha descanso);  // trasladado

    // ---- Getters y setters ----
    string getNombre() const;
    Fecha getFechaOriginal() const;
    Fecha getFechaDescanso() const;
    void setNombre(string n);
    void setFechaOriginal(Fecha f);
    void setFechaDescanso(Fecha f);

    bool fueTrasladado() const;   // true si se descansa otro dia

    // cout << feriado -> "Lunes 2026-05-25  Batalla de Pichincha (trasladado del Domingo 2026-05-24)"
    friend ostream& operator<<(ostream& os, const Feriado& f);
};

#endif
