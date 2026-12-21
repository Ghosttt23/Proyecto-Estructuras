// ============================================================================
//  Profesor.h
//  QUE ES: un profesor. HEREDA de Persona (cedula, nombre, apellido) y agrega:
//   - su codigo de 4 digitos (0001, 0002...), que es su "usuario" para entrar
//   - los codigos de los NRCs que tiene asignados (maximo 3)
//
//  Al profesor se le asigna el NRC (no la asignatura): la materia y la franja
//  se conocen por el NRC.
//
//  Los NRCs se guardan en un ARREGLO DINAMICO de 3 casillas (new / delete[]).
//  Por usar memoria dinamica tiene constructor copia, operator= y destructor
//  (la "regla de tres"), para no compartir ni liberar dos veces el arreglo.
// ============================================================================
#ifndef MODELO_PROFESOR_H
#define MODELO_PROFESOR_H

#include "modelo/Persona.h"

class Profesor : public Persona {
public:
    static const int MAX_NRCS = 3;

private:
    string codigo;    // "0001"
    string* nrcs;     // arreglo dinamico con los codigos de sus NRCs
    int numNrcs;      // casillas usadas

    void copiarDe(const Profesor& otro);   // copia profunda (usada por copia y operator=)

public:
    // ---- Constructores sobrecargados ----
    Profesor();
    Profesor(string cod, string ced, string nom, string ape);

    // ---- Regla de tres (memoria dinamica) ----
    Profesor(const Profesor& otro);
    Profesor& operator=(const Profesor& otro);
    ~Profesor();

    // ---- Getters ----
    string getCodigo() const;
    int getNumNrcs() const;
    string getNrc(int indice) const;     // "" si el indice no existe

    bool setCodigo(string cod);          // 4 digitos
    bool datosCompletos() const;         // codigo y datos personales validos

    // ---- NRCs ----
    bool tieneNrc(string codNrc) const;
    bool tieneCupo() const;              // menos de 3 NRCs
    bool agregarNrc(string codNrc);      // false si ya lo tiene o si ya tiene 3
    bool quitarNrc(string codNrc);

    // ---- Operadores ----
    bool operator==(const Profesor& otro) const;   // mismo codigo
    bool operator<(const Profesor& otro) const;    // orden alfabetico por apellido y nombre

    void mostrar(ostream& os) const;     // redefine la de Persona
};

#endif
