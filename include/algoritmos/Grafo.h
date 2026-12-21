// ============================================================================
//  Grafo.h
//  QUE ES: FUNCIONES de grafo (no es una clase). Se usan para DOS grafos:
//    - el mapa del campus (lugares y pasillos con metros)
//    - el grafo de NRCs: asignatura -- NRC -- profesor (aristas de peso 1)
//  Cada grafo se guarda en dos listas:
//    - ListaDoble<string> lugares  -> los VERTICES (ENTRADA, BLOQUE-A... o NRC 0001, PROF 0001)
//    - ListaDoble<Camino> caminos  -> las ARISTAS con su distancia en metros
//
//  Cuando se necesitan distancias, estas funciones pasan las listas a una
//  MATRIZ DE ADYACENCIA (int** con new): matriz[i][j] = metros entre el lugar
//  i y el j, o 0 si no hay pasillo. Sobre la matriz corre DIJKSTRA, que
//  calcula la distancia mas corta desde el punto de partida (ENTRADA) a cada lugar.
//
//  ARBOL DE RUTAS MAS CORTAS: Dijkstra guarda en previo[] de donde se llego
//  a cada lugar. Si se une cada lugar con su previo sale un arbol cuya raiz
//  es el punto referencial.
// ============================================================================
#ifndef ALGORITMOS_GRAFO_H
#define ALGORITMOS_GRAFO_H

#include <string>
#include "estructuras/ListaDoble.h"
#include "modelo/Camino.h"
using namespace std;

const int INFINITO = 1000000000;   // "no hay camino"
const int MAX_METROS = 5000;       // distancia maxima de un pasillo

// ---- Consultas sobre las listas ----
bool existeLugar(const ListaDoble<string>& lugares, string nombre);
bool estanConectados(const ListaDoble<Camino>& caminos, string a, string b);
string primerLugar(const ListaDoble<string>& lugares);   // "" si no hay lugares

// ---- Matriz y Dijkstra ----
string* lugaresEnArreglo(const ListaDoble<string>& lugares);   // posicion i = lugar i
int posicionLugar(const string* nombres, int n, string nombre); // -1 si no esta
int** armarMatriz(const string* nombres, int n, const ListaDoble<Camino>& caminos);
void liberarMatriz(int** matriz, int n);
// Llena distancia[] y previo[] desde el origen
void dijkstra(int** matriz, int n, int origen, int* distancia, int* previo);

// Padre de "lugar" en el arbol de rutas desde "origen" ("" si es la raiz o no hay camino)
string padreEnArbolDeRutas(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos,
                           string origen, string lugar);

// ---- Mostrar ----
void mostrarMapaCampus(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos);
void mostrarDistancias(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos, string origen);
void dibujarArbolDeRutas(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos, string origen);

#endif
