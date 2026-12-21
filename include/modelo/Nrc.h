// ============================================================================
//  Nrc.h
//  QUE ES: un NRC de una asignatura en una franja y unos dias.
//  La misma materia puede tener varios NRCs, cada uno en una franja distinta:
//      Estructura de Datos -> NRC 0001 franja 1, NRC 0002 franja 2...
//   - codigo: 4 digitos SECUENCIALES generados por el sistema (0001, 0002...),
//     nunca aleatorios
//   - descripcion: "Ref. 36865 - LMV 07:00 a 09:00"
//   - codigoAsignatura: la relacion con la materia es POR CODIGO ("06")
//   - franja: se elige al generar el NRC (1 a 7)
//   - dias: LMV o MJ, se copian de la asignatura (no se escriben a mano)
// ============================================================================
#ifndef MODELO_NRC_H
#define MODELO_NRC_H

#include "modelo/Franja.h"

class Nrc {
private:
    string codigo;
    string descripcion;
    string codigoAsignatura;
    Franja franja;
    Dias dias;

public:
    // ---- Constructores sobrecargados ----
    Nrc();
    Nrc(string cod, string desc, string codAsig, Franja f);           // dias = LMV
    Nrc(string cod, string desc, string codAsig, Franja f, Dias d);

    // ---- Getters ----
    string getCodigo() const;
    string getDescripcion() const;
    string getCodigoAsignatura() const;
    Franja getFranja() const;
    Dias getDias() const;

    // ---- Setters (validan) ----
    bool setCodigo(string cod);            // 4 digitos
    bool setDescripcion(string desc);      // 2 a 60 caracteres, sin ';'
    bool setCodigoAsignatura(string cod);  // 2 digitos
    bool setFranja(Franja f);              // 1 a 7
    bool setDias(Dias d);                  // LMV o MJ

    bool datosCompletos() const;

    // Imprime: NRC 0001 | Asig. 06 | LMV | Franja 1 (07:00 - 09:00) | Ref. 36865 - LMV 07:00 a 09:00
    friend ostream& operator<<(ostream& os, const Nrc& n);
};

#endif
