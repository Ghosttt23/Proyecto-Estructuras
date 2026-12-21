// ============================================================================
//  Asignatura.h
//  QUE ES: una materia de la carrera. Se lee de asignaturas.txt (no esta
//  escrita en el codigo): si se agrega una linea al archivo, aparece al
//  volver a correr el programa.
//   - codigo: 2 digitos (01, 02...)
//   - nombre: "Estructura de Datos"
//   - referencia: el NRC real de la materia (ej. 36865), solo informativo;
//     se copia en la descripcion de los NRCs que se generan.
//   - dias: LMV (lunes, miercoles y viernes) o MJ (martes y jueves).
//     Todos los NRCs de la materia se dictan esos dias.
// ============================================================================
#ifndef MODELO_ASIGNATURA_H
#define MODELO_ASIGNATURA_H

#include <iostream>
#include <string>
#include "modelo/Franja.h"
using namespace std;

class Asignatura {
private:
    string codigo;
    string nombre;
    string referencia;   // "" si el archivo no la trae
    Dias dias;           // LMV si el archivo no los trae

public:
    // ---- Constructores sobrecargados ----
    Asignatura();
    Asignatura(string cod, string nom);
    Asignatura(string cod, string nom, string ref);
    Asignatura(string cod, string nom, string ref, Dias d);

    // ---- Getters ----
    string getCodigo() const;
    string getNombre() const;
    string getReferencia() const;
    Dias getDias() const;

    // ---- Setters (validan) ----
    bool setCodigo(string cod);      // 2 digitos
    bool setNombre(string nom);      // letras, numeros y espacios
    bool setReferencia(string ref);  // solo digitos (o "")
    bool setDias(Dias d);            // LMV o MJ

    bool datosCompletos() const;     // codigo, nombre y dias validos

    // Imprime: 06 | Estructura de Datos (Ref. 36865) | LMV
    friend ostream& operator<<(ostream& os, const Asignatura& a);
};

#endif
