// ============================================================================
//  Docente.h
//  QUE ES: un docente con su cedula, nombre, apellido y sus clases.
//
//  Un docente puede tener varias clases, pero cada una en un bloque distinto
//  (no puede dictar dos clases a la misma hora). Maximo 7 (hay 7 bloques).
//
//  Las clases se guardan en un ARREGLO DINAMICO (new / delete[]):
//  empieza con espacio para 2 y, si se llena, crece al doble.
//  Por usar memoria dinamica tiene constructor copia, operator= y destructor
//  (la "regla de tres"), para no compartir ni liberar dos veces el arreglo.
// ============================================================================
#ifndef MODELO_DOCENTE_H
#define MODELO_DOCENTE_H

#include "modelo/BloqueHorario.h"

class Docente {
private:
    static const int MAX_CLASES = BloqueHorario::TOTAL_BLOQUES;
    static const int CAPACIDAD_INICIAL = 2;

    string cedula;
    string nombre;
    string apellido;
    BloqueHorario* clases;   // arreglo dinamico, ordenado por numero de bloque
    int numClases;           // clases usadas
    int capacidad;           // espacio reservado

    void crecer();                            // agranda el arreglo al doble (max 7)
    void copiarDe(const Docente& otro);       // copia profunda (usada por copia y operator=)

public:
    // ---- Constructores sobrecargados ----
    Docente();
    Docente(string ced, string nom, string ape);   // si un dato es invalido ese campo queda ""

    // ---- Regla de tres (memoria dinamica) ----
    Docente(const Docente& otro);
    Docente& operator=(const Docente& otro);
    ~Docente();

    // ---- Getters ----
    string getCedula() const;
    string getNombre() const;
    string getApellido() const;
    string nombreCompleto() const;             // "Apellido Nombre"
    int getNumClases() const;
    int getCapacidad() const;
    BloqueHorario getClase(int indice) const;  // clase en la posicion indice
    const BloqueHorario* claseEnBloque(int numBloque) const;   // nullptr si no tiene

    // ---- Setters (validan con Validador) ----
    bool setCedula(string ced);
    bool setNombre(string nom);
    bool setApellido(string ape);
    bool datosCompletos() const;               // cedula, nombre y apellido validos

    // ---- Manejo de clases ----
    // Sobrecargada: por objeto o por sus datos. false si es invalida o el bloque ya esta ocupado.
    bool asignarClase(const BloqueHorario& clase);
    bool asignarClase(int numBloque, string materia, string aula);
    bool retirarClase(int numBloque);
    bool tieneClaseEn(int numBloque) const;

    // Bloque cuya ventana de entrada / salida acepta esa hora (0 si ninguno)
    int bloqueParaEntrada(Hora h) const;
    int bloqueParaSalida(Hora h) const;

    // ---- Operadores ----
    bool operator==(const Docente& otro) const;   // misma cedula
    bool operator<(const Docente& otro) const;    // orden alfabetico por apellido y nombre
    friend ostream& operator<<(ostream& os, const Docente& d);
};

#endif
