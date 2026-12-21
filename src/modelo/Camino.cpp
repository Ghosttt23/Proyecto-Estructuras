// ============================================================================
//  Camino.cpp
//  Implementacion de la clase Camino (pasillo entre dos lugares).
// ============================================================================
#include "modelo/Camino.h"

Camino::Camino() {
    origen = "";
    destino = "";
    metros = 0;
}

Camino::Camino(string origen, string destino, int metros) {
    (*this).origen = origen;
    (*this).destino = destino;
    (*this).metros = metros;
}

string Camino::getOrigen() const { return origen; }
string Camino::getDestino() const { return destino; }
int Camino::getMetros() const { return metros; }

bool Camino::une(const string& a, const string& b) const {
    return (origen == a && destino == b) || (origen == b && destino == a);
}
