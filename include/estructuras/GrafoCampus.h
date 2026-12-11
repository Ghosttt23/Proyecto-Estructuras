// ============================================================================
//  GrafoCampus.h
//  QUE ES: un GRAFO no dirigido y con pesos que representa el mapa del campus.
//    - Vertices (lugares): aulas, laboratorios, la entrada, la biblioteca...
//    - Aristas (pasillos): unen dos lugares; el peso es la distancia en metros.
//
//  REPRESENTACION: lista de adyacencia. Cada lugar tiene una lista enlazada
//  con sus vecinos y la distancia a cada uno. Para saber en que posicion
//  esta un lugar por su nombre se usa una TablaHash (nombre -> posicion).
//
//  ALGORITMO DE DIJKSTRA: calcula la ruta mas corta desde un punto
//  referencial (ej. ENTRADA) hasta cualquier aula. La ruta se reconstruye
//  con una Pila para mostrarla en orden.
//
//  ARBOL DE RUTAS MAS CORTAS: Dijkstra guarda en previo[] de donde se llego
//  a cada lugar. Si se une cada lugar con su previo sale un ARBOL cuya raiz
//  es el punto referencial (cada lugar tiene un solo "padre").
// ============================================================================
#ifndef ESTRUCTURAS_GRAFO_CAMPUS_H
#define ESTRUCTURAS_GRAFO_CAMPUS_H

#include <string>
#include "estructuras/TablaHash.h"
#include "estructuras/Pila.h"
using namespace std;

class GrafoCampus {
public:
    static const int INFINITO = 1000000000;   // "no hay camino"
    static const int MAX_METROS = 5000;       // distancia maxima de un pasillo

private:
    // Una conexion hacia un vecino (nodo de la lista de adyacencia)
    struct Arista {
        int destino;        // posicion del lugar vecino
        int metros;         // distancia
        Arista* siguiente;  // siguiente vecino del mismo lugar
    };

    string* nombres;         // arreglo dinamico con el nombre de cada lugar
    Arista** adyacencia;     // *(adyacencia + i) = lista de vecinos del lugar i
    int numLugares;
    int capacidad;
    TablaHash<int> indice;   // nombre -> posicion en los arreglos

    void crecer();
    int posicionDe(const string& nombre) const;   // -1 si no existe
    Arista* buscarArista(int desde, int hasta) const;
    void agregarArista(int desde, int hasta, int metros);
    // Dijkstra: llena distancia[] y previo[] desde el origen
    void dijkstra(int origen, int* distancia, int* previo) const;
    // Dibuja recursivamente la rama del arbol de rutas que cuelga del lugar v
    void dibujarRama(int v, int nivel, const int* distancia, const int* previo) const;

public:
    GrafoCampus();
    ~GrafoCampus();
    GrafoCampus(const GrafoCampus&) = delete;
    GrafoCampus& operator=(const GrafoCampus&) = delete;

    // ---- Construir el mapa ----
    bool agregarLugar(string nombre);                     // false si es invalido o ya existe
    bool conectar(string a, string b, int metros);        // false si no existen, a==b o ya estan conectados
    void vaciar();
    void cargarPorDefecto();                              // mapa de ejemplo del campus

    // ---- Consultas ----
    bool existeLugar(string nombre) const;
    bool estanConectados(string a, string b) const;
    int getNumLugares() const;
    int getNumConexiones() const;
    string getNombre(int posicion) const;

    // Ruta mas corta: devuelve los metros (o -1 si no hay camino) y deja el camino en la pila
    int rutaMasCorta(string origen, string destino, Pila<string>& camino) const;

    // ---- Mostrar ----
    void mostrarMapa() const;                             // lista de adyacencia
    void mostrarDistanciasDesde(string origen) const;     // Dijkstra hacia todos los lugares
    void mostrarArbolDeRutas(string origen) const;        // arbol de rutas mas cortas (raiz = origen)
    // Padre de "lugar" en el arbol de rutas desde "origen" ("" si es la raiz o no hay camino)
    string padreEnArbolDeRutas(string origen, string lugar) const;

    // Recorre cada pasillo UNA sola vez: accion(lugarA, lugarB, metros). Se usa para guardar.
    template <typename Accion>
    void recorrerConexiones(Accion accion) const {
        for (int i = 0; i < numLugares; i++)
            for (Arista* a = *(adyacencia + i); a != nullptr; a = a->siguiente)
                if (i < a->destino) accion(*(nombres + i), *(nombres + a->destino), a->metros);
    }
};

#endif
