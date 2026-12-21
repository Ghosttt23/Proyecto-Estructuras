// ============================================================================
//  Persona.h
//  QUE ES: la clase BASE con los datos de cualquier persona del sistema:
//  cedula, nombre y apellido (validados con el Validador).
//  Profesor HEREDA de Persona y le agrega su codigo y sus NRCs.
//
//  mostrar() es VIRTUAL: cada clase hija la redefine para imprimir sus
//  propios datos, y el operador << siempre llama a la version correcta.
// ============================================================================
#ifndef MODELO_PERSONA_H
#define MODELO_PERSONA_H

#include <iostream>
#include <string>
using namespace std;

class Persona {
protected:
    string cedula;
    string nombre;
    string apellido;

public:
    // ---- Constructores sobrecargados ----
    Persona();
    Persona(string ced, string nom, string ape);   // si un dato es invalido ese campo queda ""
    virtual ~Persona();

    // ---- Getters ----
    string getCedula() const;
    string getNombre() const;
    string getApellido() const;
    string nombreCompleto() const;    // "Apellido Nombre"

    // ---- Setters (validan; si el dato es invalido no cambian y devuelven false) ----
    bool setCedula(string ced);
    bool setNombre(string nom);
    bool setApellido(string ape);

    bool datosCompletos() const;      // cedula, nombre y apellido validos

    // Imprime los datos personales; las clases hijas la redefinen
    virtual void mostrar(ostream& os) const;
    friend ostream& operator<<(ostream& os, const Persona& p);
};

#endif
