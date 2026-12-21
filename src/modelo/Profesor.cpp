// ============================================================================
//  Profesor.cpp
//  Implementacion de Profesor: codigo y arreglo dinamico de NRCs
//  (recorrido con aritmetica de punteros).
// ============================================================================
#include "modelo/Profesor.h"
#include "servicios/Validador.h"

// ---------------------------- Constructores ----------------------------

// La parte de Persona se llena con sus setters (sin lista de inicializacion)
Profesor::Profesor() {
    codigo = "";
    numNrcs = 0;
    nrcs = new string[MAX_NRCS];
}

Profesor::Profesor(string cod, string ced, string nom, string ape) {
    codigo = "";
    numNrcs = 0;
    nrcs = new string[MAX_NRCS];
    setCodigo(cod);
    setCedula(ced);
    setNombre(nom);
    setApellido(ape);
}

// ---------------------------- Regla de tres ----------------------------

// Copia profunda: reserva un arreglo NUEVO y copia NRC por NRC
void Profesor::copiarDe(const Profesor& otro) {
    cedula = otro.cedula;
    nombre = otro.nombre;
    apellido = otro.apellido;
    codigo = otro.codigo;
    numNrcs = otro.numNrcs;
    nrcs = new string[MAX_NRCS];
    for (int i = 0; i < numNrcs; i++)
        *(nrcs + i) = *(otro.nrcs + i);
}

Profesor::Profesor(const Profesor& otro) {
    copiarDe(otro);
}

Profesor& Profesor::operator=(const Profesor& otro) {
    if (this != &otro) {
        delete[] nrcs;
        copiarDe(otro);
    }
    return *this;
}

Profesor::~Profesor() {
    delete[] nrcs;
}

// ---------------------------- Getters / setters ----------------------------

string Profesor::getCodigo() const { return codigo; }
int Profesor::getNumNrcs() const   { return numNrcs; }

string Profesor::getNrc(int indice) const {
    if (indice < 0 || indice >= numNrcs) return "";
    return *(nrcs + indice);
}

bool Profesor::setCodigo(string cod) {
    if (!Validador::esCodigo(cod, 4)) return false;
    codigo = cod;
    return true;
}

bool Profesor::datosCompletos() const {
    return codigo != "" && Persona::datosCompletos();
}

// ---------------------------- NRCs ----------------------------

bool Profesor::tieneNrc(string codNrc) const {
    for (int i = 0; i < numNrcs; i++)
        if (*(nrcs + i) == codNrc) return true;
    return false;
}

bool Profesor::tieneCupo() const {
    return numNrcs < MAX_NRCS;
}

// Inserta manteniendo el arreglo ordenado por codigo (insercion ordenada)
bool Profesor::agregarNrc(string codNrc) {
    if (!tieneCupo() || tieneNrc(codNrc)) return false;
    int pos = numNrcs;
    while (pos > 0 && codNrc < *(nrcs + pos - 1)) {   // corre a la derecha los mayores
        *(nrcs + pos) = *(nrcs + pos - 1);
        pos--;
    }
    *(nrcs + pos) = codNrc;
    numNrcs++;
    return true;
}

// Quita el NRC y corre los siguientes una posicion a la izquierda
bool Profesor::quitarNrc(string codNrc) {
    for (int i = 0; i < numNrcs; i++) {
        if (*(nrcs + i) == codNrc) {
            for (int j = i; j < numNrcs - 1; j++)
                *(nrcs + j) = *(nrcs + j + 1);
            numNrcs--;
            return true;
        }
    }
    return false;
}

// ---------------------------- Operadores ----------------------------

bool Profesor::operator==(const Profesor& otro) const { return codigo == otro.codigo; }

bool Profesor::operator<(const Profesor& otro) const {
    if (apellido != otro.apellido) return apellido < otro.apellido;
    return nombre < otro.nombre;
}

// Imprime: 0001 | Paz Martin | Cedula 1710034065 | NRCs: 0001, 0004
void Profesor::mostrar(ostream& os) const {
    os << codigo << " | ";
    Persona::mostrar(os);
    os << " | NRCs: ";
    if (numNrcs == 0) os << "(ninguno)";
    for (int i = 0; i < numNrcs; i++)
        os << (i == 0 ? "" : ", ") << *(nrcs + i);
}
