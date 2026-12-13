// ============================================================================
//  ArbolBinario.h
//  QUE ES: un ARBOL BINARIO DE BUSQUEDA (ABB) generico (plantilla) que se
//  usa SOLO PARA BUSCAR. A la izquierda de cada nodo van los menores y a la
//  derecha los mayores, asi que para buscar no se revisa todo: en cada nodo
//  se baja por un solo lado.
//
//  No tiene insertar ni eliminar porque los datos ya estan en la lista.
//  El arbol se arma de una vez con construir(): se ordena el arreglo
//  (ShellSort), el del medio es la raiz y cada mitad se arma igual
//  (recursividad). Asi queda balanceado.
//
//  El Comparador es una clase con una funcion static vaAntes(a, b) que dice
//  cual va primero.
//
//  DONDE SE USA: GestorAsistencia::buscarPorApellido (menu 3 -> 4).
// ============================================================================
#ifndef ESTRUCTURAS_ARBOL_BINARIO_H
#define ESTRUCTURAS_ARBOL_BINARIO_H

#include "algoritmos/Ordenamiento.h"

template <typename T, typename Comparador>
class ArbolBinario {
private:
    struct Nodo {
        T dato;
        Nodo* izquierdo;
        Nodo* derecho;
        Nodo(const T& d) {
            dato = d;
            izquierdo = nullptr;
            derecho = nullptr;
        }
    };

    Nodo* raiz;
    int cantidad;

    // Arma el subarbol con el tramo [izq, der] del arreglo ordenado (recursivo)
    Nodo* construirEn(T* ordenados, int izq, int der) {
        if (izq > der) return nullptr;
        int medio = (izq + der) / 2;
        Nodo* n = new Nodo(*(ordenados + medio));
        n->izquierdo = construirEn(ordenados, izq, medio - 1);
        n->derecho = construirEn(ordenados, medio + 1, der);
        return n;
    }

    // Busqueda recursiva. clave(dato) devuelve < 0 si lo buscado esta a la
    // izquierda, > 0 si esta a la derecha y 0 si es este nodo.
    template <typename Clave>
    Nodo* buscarEn(Nodo* n, Clave& clave) const {
        if (n == nullptr) return nullptr;      // no esta
        int c = clave(n->dato);
        if (c < 0) return buscarEn(n->izquierdo, clave);
        if (c > 0) return buscarEn(n->derecho, clave);
        return n;                              // encontrado
    }

    // Borra los nodos (primero los hijos y luego el nodo)
    void liberar(Nodo* n) {
        if (n == nullptr) return;
        liberar(n->izquierdo);
        liberar(n->derecho);
        delete n;
    }

public:
    ArbolBinario() {
        raiz = nullptr;
        cantidad = 0;
    }
    ~ArbolBinario() { vaciar(); }

    ArbolBinario(const ArbolBinario&) = delete;
    ArbolBinario& operator=(const ArbolBinario&) = delete;

    // Arma el arbol con los datos de la lista copiados en un arreglo (lo ordena)
    void construir(T* datos, int n) {
        vaciar();
        Ordenamiento::shellSort(datos, n, [](const T& a, const T& b) { return Comparador::vaAntes(a, b); });
        raiz = construirEn(datos, 0, n - 1);
        cantidad = n;
    }

    void vaciar() {
        liberar(raiz);
        raiz = nullptr;
        cantidad = 0;
    }

    // Devuelve el dato encontrado o nullptr si no esta
    template <typename Clave>
    T* buscar(Clave clave) const {
        Nodo* n = buscarEn(raiz, clave);
        return n == nullptr ? nullptr : &n->dato;
    }

    int getCantidad() const { return cantidad; }
    bool estaVacio() const { return raiz == nullptr; }
};

#endif
