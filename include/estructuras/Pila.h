// ============================================================================
//  Pila.h
//  QUE ES: una pila GENERICA (plantilla) hecha con nodos enlazados.
//  Funciona como una pila de platos: el ultimo que entra es el primero
//  que sale (LIFO).
//
//  DONDE SE USA: al reconstruir la ruta mas corta del grafo (Dijkstra).
//  La ruta se descubre al reves (del destino hacia el origen); al meterla
//  en la pila y sacarla, queda en el orden correcto: origen -> destino.
// ============================================================================
#ifndef ESTRUCTURAS_PILA_H
#define ESTRUCTURAS_PILA_H

template <typename T>
class Pila {
private:
    struct Nodo {
        T dato;
        Nodo* debajo;   // nodo que quedo debajo de este
        Nodo(const T& d, Nodo* abajo) {
            dato = d;
            debajo = abajo;
        }
    };

    Nodo* cima;      // elemento de arriba (nullptr si esta vacia)
    int cantidad;

public:
    Pila() {
        cima = nullptr;
        cantidad = 0;
    }
    ~Pila() { vaciar(); }

    // Copia bloqueada (mismo motivo que en ListaDoble)
    Pila(const Pila&) = delete;
    Pila& operator=(const Pila&) = delete;

    // Pone un elemento arriba
    void apilar(const T& d) {
        cima = new Nodo(d, cima);
        cantidad++;
    }

    // Saca el elemento de arriba y lo deja en "salida". false si estaba vacia.
    bool desapilar(T& salida) {
        if (cima == nullptr) return false;
        Nodo* viejo = cima;
        salida = viejo->dato;
        cima = viejo->debajo;
        delete viejo;
        cantidad--;
        return true;
    }

    void vaciar() {
        T basura;
        while (desapilar(basura)) {}
    }

    bool estaVacia() const { return cima == nullptr; }
    int getCantidad() const { return cantidad; }
};

#endif
