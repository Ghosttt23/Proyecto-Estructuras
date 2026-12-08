// ============================================================================
//  Asistencia.h
//  QUE ES: la asistencia de UN docente en UNA clase (bloque) de UNA fecha.
//  Guarda la hora de entrada y, cuando la marca, la hora de salida.
//
//  Su "clave" (cedula|fecha|bloque) identifica la asistencia de forma unica;
//  con ella la tabla hash detecta al instante si ya se marco.
// ============================================================================
#ifndef MODELO_ASISTENCIA_H
#define MODELO_ASISTENCIA_H

#include "modelo/Hora.h"

class Asistencia {
private:
    string cedula;
    string fecha;        // AAAA-MM-DD
    int bloque;          // 1 a 7
    Hora entrada;
    Hora salida;
    bool conEntrada;     // true cuando ya marco la entrada
    bool conSalida;      // true cuando ya marco la salida

public:
    // ---- Constructores sobrecargados ----
    Asistencia();
    Asistencia(string cedula, string fecha, int bloque);

    // ---- Getters ----
    string getCedula() const;
    string getFecha() const;
    int getBloque() const;
    Hora getEntrada() const;
    Hora getSalida() const;
    bool tieneEntrada() const;
    bool tieneSalida() const;

    // Guardan la hora y marcan que ya se registro
    void marcarEntrada(Hora h);
    void marcarSalida(Hora h);

    string clave() const;                                            // "cedula|fecha|bloque"
    static string generarClave(string ced, string fecha, int bloque);

    // Imprime: 2026-12-07 | Bloque 1 | Entrada 07:05 | Salida 08:55
    friend ostream& operator<<(ostream& os, const Asistencia& a);
};

#endif
