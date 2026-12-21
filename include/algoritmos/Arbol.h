// ============================================================================
//  Arbol.h
//  QUE ES: FUNCIONES de un ARBOL BINARIO DE BUSQUEDA (no es una clase).
//  Se usa SOLO PARA BUSCAR: los datos ya estan en la lista, asi que no hay
//  insertar ni eliminar. Se pasa la lista a un arreglo, se ordena y se arma
//  el arbol de una vez, se busca y se libera.
//
//  A la izquierda de cada nodo van los menores y a la derecha los mayores,
//  asi que al buscar se baja por un solo lado en cada nodo.
//
//  DONDE SE USA: GestorAsignacion::buscarPorApellido (Consultas -> 5).
// ============================================================================
#ifndef ALGORITMOS_ARBOL_H
#define ALGORITMOS_ARBOL_H

#include <string>
using namespace std;

// Un nodo del arbol: el dato y sus dos hijos
template <typename T>
struct NodoArbol {
    T dato;
    NodoArbol<T>* izquierdo;
    NodoArbol<T>* derecho;
};

// Arma el arbol con el tramo [izq, der] de un arreglo YA ORDENADO (recursivo).
// El del medio es la raiz y cada mitad se arma igual, asi queda balanceado.
template <typename T>
NodoArbol<T>* construirArbol(T* ordenados, int izq, int der) {
    if (izq > der) return nullptr;
    int medio = (izq + der) / 2;
    NodoArbol<T>* n = new NodoArbol<T>;
    (*n).dato = *(ordenados + medio);
    (*n).izquierdo = construirArbol(ordenados, izq, medio - 1);
    (*n).derecho = construirArbol(ordenados, medio + 1, der);
    return n;
}

// Busqueda recursiva. clave(dato) devuelve < 0 si lo buscado esta a la
// izquierda, > 0 si esta a la derecha y 0 si es este nodo.
template <typename T, typename Clave>
NodoArbol<T>* buscarEnArbol(NodoArbol<T>* n, Clave clave) {
    if (n == nullptr) return nullptr;     // no esta
    int c = clave((*n).dato);
    if (c < 0) return buscarEnArbol((*n).izquierdo, clave);
    if (c > 0) return buscarEnArbol((*n).derecho, clave);
    return n;                             // encontrado
}

// Libera todos los nodos (primero los hijos y luego el nodo)
template <typename T>
void liberarArbol(NodoArbol<T>* n) {
    if (n == nullptr) return;
    liberarArbol((*n).izquierdo);
    liberarArbol((*n).derecho);
    delete n;
}

#endif
