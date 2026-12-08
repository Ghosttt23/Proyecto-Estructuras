// ============================================================================
//  Docente.cpp
//  Implementacion de Docente: datos personales validados y manejo del
//  arreglo dinamico de clases (recorrido con aritmetica de punteros).
// ============================================================================
#include "modelo/Docente.h"
#include "servicios/Validador.h"

// ---------------------------- Constructores ----------------------------

Docente::Docente() {
    cedula = "";
    nombre = "";
    apellido = "";
    numClases = 0;
    capacidad = CAPACIDAD_INICIAL;

    clases = new BloqueHorario[capacidad];
}

Docente::Docente(string ced, string nom, string ape) {
    cedula = "";
    nombre = "";
    apellido = "";
    numClases = 0;
    capacidad = CAPACIDAD_INICIAL;

    clases = new BloqueHorario[capacidad];
    setCedula(ced);
    setNombre(nom);
    setApellido(ape);
}

// ---------------------------- Regla de tres ----------------------------

// Copia profunda: reserva un arreglo NUEVO y copia clase por clase.
// Si solo se copiara el puntero, dos docentes compartirian el mismo arreglo.
void Docente::copiarDe(const Docente& otro) {
    cedula = otro.cedula;
    nombre = otro.nombre;
    apellido = otro.apellido;
    numClases = otro.numClases;
    capacidad = otro.capacidad;
    clases = new BloqueHorario[capacidad];
    for (int i = 0; i < numClases; i++)
        *(clases + i) = *(otro.clases + i);
}

Docente::Docente(const Docente& otro) {
    copiarDe(otro);
}

// d1 = d2: primero se libera el arreglo propio y luego se copia el otro
Docente& Docente::operator=(const Docente& otro) {
    if (this != &otro) {
        delete[] clases;
        copiarDe(otro);
    }
    return *this;
}

Docente::~Docente() {
    delete[] clases;
}

// Reserva un arreglo mas grande, copia las clases y libera el viejo
void Docente::crecer() {
    int nuevaCapacidad = capacidad * 2;
    if (nuevaCapacidad > MAX_CLASES) nuevaCapacidad = MAX_CLASES;
    BloqueHorario* nuevo = new BloqueHorario[nuevaCapacidad];
    for (int i = 0; i < numClases; i++)
        *(nuevo + i) = *(clases + i);
    delete[] clases;
    clases = nuevo;
    capacidad = nuevaCapacidad;
}

// ---------------------------- Getters ----------------------------

string Docente::getCedula() const   { return cedula; }
string Docente::getNombre() const   { return nombre; }
string Docente::getApellido() const { return apellido; }
string Docente::nombreCompleto() const { return apellido + " " + nombre; }
int Docente::getNumClases() const   { return numClases; }
int Docente::getCapacidad() const   { return capacidad; }

BloqueHorario Docente::getClase(int indice) const {
    if (indice < 0 || indice >= numClases) return BloqueHorario();
    return *(clases + indice);
}

const BloqueHorario* Docente::claseEnBloque(int numBloque) const {
    for (int i = 0; i < numClases; i++)
        if ((clases + i)->getNumero() == numBloque) return clases + i;
    return nullptr;
}

// ---------------------------- Setters ----------------------------

bool Docente::setCedula(string ced) {
    if (!Validador::esCedula(ced)) return false;
    cedula = ced;
    return true;
}

bool Docente::setNombre(string nom) {
    if (!Validador::esNombre(nom)) return false;
    nombre = nom;
    return true;
}

bool Docente::setApellido(string ape) {
    if (!Validador::esNombre(ape)) return false;
    apellido = ape;
    return true;
}

bool Docente::datosCompletos() const {
    return cedula != "" && nombre != "" && apellido != "";
}

// ---------------------------- Clases ----------------------------

bool Docente::tieneClaseEn(int numBloque) const {
    return claseEnBloque(numBloque) != nullptr;
}

// Inserta la clase manteniendo el arreglo ordenado por bloque (insercion ordenada)
bool Docente::asignarClase(const BloqueHorario& clase) {
    if (!clase.estaCompleto()) return false;            // bloque, materia o aula invalidos
    if (numClases >= MAX_CLASES) return false;          // ya tiene los 7 bloques
    if (tieneClaseEn(clase.getNumero())) return false;  // ya dicta a esa hora

    if (numClases == capacidad) crecer();

    int pos = numClases;
    while (pos > 0 && clase < *(clases + pos - 1)) {    // corre a la derecha los de bloque mayor
        *(clases + pos) = *(clases + pos - 1);
        pos--;
    }
    *(clases + pos) = clase;
    numClases++;
    return true;
}

bool Docente::asignarClase(int numBloque, string materia, string aula) {
    return asignarClase(BloqueHorario(numBloque, materia, aula));
}

// Quita la clase y corre las siguientes una posicion a la izquierda
bool Docente::retirarClase(int numBloque) {
    for (int i = 0; i < numClases; i++) {
        if ((clases + i)->getNumero() == numBloque) {
            for (int j = i; j < numClases - 1; j++)
                *(clases + j) = *(clases + j + 1);
            numClases--;
            return true;
        }
    }
    return false;
}

int Docente::bloqueParaEntrada(Hora h) const {
    for (int i = 0; i < numClases; i++)
        if ((clases + i)->permiteEntrada(h)) return (clases + i)->getNumero();
    return 0;
}

int Docente::bloqueParaSalida(Hora h) const {
    for (int i = 0; i < numClases; i++)
        if ((clases + i)->permiteSalida(h)) return (clases + i)->getNumero();
    return 0;
}

// ---------------------------- Operadores ----------------------------

bool Docente::operator==(const Docente& otro) const { return cedula == otro.cedula; }

bool Docente::operator<(const Docente& otro) const {
    if (apellido != otro.apellido) return apellido < otro.apellido;
    return nombre < otro.nombre;
}

ostream& operator<<(ostream& os, const Docente& d) {
    os << d.cedula << " | " << d.apellido << " " << d.nombre;
    if (d.numClases == 0) os << endl << "     (sin clases asignadas)";
    for (int i = 0; i < d.numClases; i++)
        os << endl << "     " << *(d.clases + i);
    return os;
}
