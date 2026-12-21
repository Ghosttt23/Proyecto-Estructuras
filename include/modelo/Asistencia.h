// ============================================================================
//  Asistencia.h
//  QUE ES: la asistencia de UN profesor a UN NRC en UNA fecha.
//  Guarda la hora de entrada y, cuando la marca, la hora de salida.
//  La franja se copia del NRC (sirve para revisar la tolerancia de 10 min).
//
//  Su "clave" (profesor|fecha|nrc) identifica la asistencia de forma unica;
//  con ella la busqueda con hash detecta si ya se marco.
// ============================================================================
#ifndef MODELO_ASISTENCIA_H
#define MODELO_ASISTENCIA_H

#include "modelo/Franja.h"

class Asistencia {
private:
    string codigoProfesor;
    string codigoNrc;
    string fecha;        // AAAA-MM-DD
    Franja franja;
    Hora entrada;
    Hora salida;
    bool conEntrada;     // true cuando ya marco la entrada
    bool conSalida;      // true cuando ya marco la salida

public:
    // ---- Constructores sobrecargados ----
    Asistencia();
    Asistencia(string codProf, string codNrc, string fecha, Franja f);

    // ---- Getters ----
    string getCodigoProfesor() const;
    string getCodigoNrc() const;
    string getFecha() const;
    Franja getFranja() const;
    Hora getEntrada() const;
    Hora getSalida() const;
    bool tieneEntrada() const;
    bool tieneSalida() const;

    // Guardan la hora y marcan que ya se registro
    void marcarEntrada(Hora h);
    void marcarSalida(Hora h);

    string clave() const;                                                // "0001|2026-12-21|0003"
    static string generarClave(string codProf, string fecha, string codNrc);

    // Imprime: 2026-12-21 | NRC 0003 | Franja 3 | Entrada 11:05 | Salida 12:55
    friend ostream& operator<<(ostream& os, const Asistencia& a);
};

#endif
