// ============================================================================
//  Camino.h
//  QUE ES: un pasillo del campus que une dos lugares, con su distancia en
//  metros. Es una ARISTA del grafo del campus (no tiene direccion: sirve
//  para ir de origen a destino y de destino a origen).
//  Los caminos se guardan en una ListaDoble<Camino> y las funciones de
//  algoritmos/Grafo.h los usan para armar la matriz y correr Dijkstra.
// ============================================================================
#ifndef MODELO_CAMINO_H
#define MODELO_CAMINO_H

#include <string>
using namespace std;

class Camino {
private:
    string origen;
    string destino;
    int metros;

public:
    Camino();
    Camino(string origen, string destino, int metros);

    string getOrigen() const;
    string getDestino() const;
    int getMetros() const;

    // true si este pasillo une a y b (en cualquier orden)
    bool une(const string& a, const string& b) const;
};

#endif
