// ============================================================================
//  Hash.h
//  QUE ES: FUNCIONES de busqueda por HASH (no es una clase).
//  Los datos siguen guardados en las listas; cuando se necesita buscar algo
//  por su clave (ej. un codigo) se arma una tabla hash desde la lista, se
//  busca y se libera.
//
//  COMO FUNCIONA:
//   1) funcionHash convierte la clave en un numero de casilla.
//   2) La tabla son dos arreglos dinamicos del mismo tamano: claves y valores.
//      Una casilla con clave "" esta libre.
//   3) Si la casilla ya esta ocupada por otra clave (colision) se prueba la
//      siguiente (sondeo lineal) hasta encontrar una libre.
//   4) La tabla se crea con 2n+1 casillas, asi nunca pasa de la mitad llena.
//
//  DONDE SE USA:
//   - codigo            -> profesor    (buscar profesores)
//   - NRC               -> movimiento  (NRC ya ocupado por otro profesor)
//   - "profesor|dias|franja" -> movimiento  (el profesor ya tiene esa franja)
//   - "asignatura|franja" -> cuantos NRCs tiene la materia en esa franja
//   - "prof|fecha|nrc"  -> asistencia  (evitar asistencias repetidas)
//   - fecha             -> feriado extra
//   - contar asistencias por profesor
// ============================================================================
#ifndef ALGORITMOS_HASH_H
#define ALGORITMOS_HASH_H

#include <iostream>
#include <string>
using namespace std;

// Funcion hash "djb2": h = h * 33 + letra, para cada letra de la clave.
// El modulo (%) la deja dentro del tamano de la tabla.
// (inline permite escribirla en el .h aunque no sea plantilla)
inline int funcionHash(const string& clave, int tam) {
    unsigned long h = 5381;
    for (size_t i = 0; i < clave.length(); i++) h = h * 33 + (unsigned char)clave.at(i);
    return (int)(h % (unsigned long)tam);
}

// Tamano de la tabla para n datos (queda a lo mucho medio llena)
inline int tamanioHash(int n) { return 2 * n + 1; }

// Crea los dos arreglos de la tabla (todas las claves empiezan en "")
template <typename V>
void crearHash(string*& claves, V*& valores, int tam) {
    claves = new string[tam];
    valores = new V[tam];
}

template <typename V>
void liberarHash(string* claves, V* valores) {
    delete[] claves;
    delete[] valores;
}

// Guarda (clave, valor). Si la clave ya estaba, cambia su valor.
template <typename V>
void insertarHash(string* claves, V* valores, int tam, const string& clave, const V& valor) {
    int pos = funcionHash(clave, tam);
    for (int intentos = 0; intentos < tam; intentos++) {
        if (*(claves + pos) == "" || *(claves + pos) == clave) {
            *(claves + pos) = clave;
            *(valores + pos) = valor;
            return;
        }
        pos = (pos + 1) % tam;   // colision: se prueba la siguiente casilla
    }
}

// Devuelve un puntero al valor de esa clave, o nullptr si no esta
template <typename V>
V* buscarHash(string* claves, V* valores, int tam, const string& clave) {
    int pos = funcionHash(clave, tam);
    for (int intentos = 0; intentos < tam; intentos++) {
        if (*(claves + pos) == "") return nullptr;          // casilla libre: no esta
        if (*(claves + pos) == clave) return valores + pos;   // encontrada
        pos = (pos + 1) % tam;
    }
    return nullptr;
}

#endif
