// ============================================================================
//  TablaHash.h
//  QUE ES: una tabla hash GENERICA (plantilla) con claves de texto.
//  Permite encontrar un dato por su clave casi de inmediato, O(1) en promedio,
//  sin recorrer toda una lista (que seria O(n)).
//
//  COMO FUNCIONA:
//   1) La "funcion hash" convierte la clave (ej. una cedula) en un numero.
//   2) Ese numero indica la casilla del arreglo donde se guarda el dato.
//   3) Si dos claves caen en la misma casilla (colision), se encadenan en una
//      pequena lista enlazada dentro de esa casilla ("encadenamiento").
//   4) Si la tabla se llena demasiado (factor de carga > 0.75) se agranda al
//      doble y se reubican los datos ("rehash"), para seguir siendo rapida.
//
//  DONDE SE USA:
//   - cedula            -> docente     (buscar docentes)
//   - "bloque|AULA"     -> cedula      (saber si un aula esta ocupada)
//   - "cedula|fecha|bl" -> asistencia  (evitar asistencias repetidas)
//   - nombre de lugar   -> posicion en el grafo del campus
// ============================================================================
#ifndef ESTRUCTURAS_TABLA_HASH_H
#define ESTRUCTURAS_TABLA_HASH_H

#include <iostream>
#include <string>
using namespace std;

template <typename V>
class TablaHash {
private:
    struct Nodo {
        string clave;
        V valor;
        Nodo* siguiente;   // siguiente nodo de la MISMA casilla
        Nodo(const string& c, const V& v, Nodo* sig) {
            clave = c;
            valor = v;
            siguiente = sig;
        }
    };

    Nodo** casillas;            // arreglo dinamico de listas enlazadas
    int capacidad;              // numero de casillas
    int cantidad;               // numero de datos guardados
    mutable int comparaciones;  // claves revisadas en la ultima busqueda

    // Funcion hash "djb2": h = h * 33 + caracter, para cada letra de la clave.
    // El resultado se ajusta al tamano de la tabla con el modulo (%).
    int funcionHash(const string& clave, int cap) const {
        unsigned long h = 5381;
        for (char c : clave) h = h * 33 + (unsigned char)c;
        return (int)(h % (unsigned long)cap);
    }

    // Busca el nodo de una clave (nullptr si no existe) y cuenta comparaciones
    Nodo* buscarNodo(const string& clave) const {
        comparaciones = 0;
        Nodo* n = *(casillas + funcionHash(clave, capacidad));
        while (n != nullptr) {
            comparaciones++;
            if (n->clave == clave) return n;
            n = n->siguiente;
        }
        return nullptr;
    }

    // Rehash: crea un arreglo mas grande y mueve cada nodo a su nueva casilla
    void agrandar() {
        int nuevaCap = capacidad * 2 + 1;   // impar: reparte mejor las claves
        Nodo** nuevas = new Nodo*[nuevaCap];
        for (int i = 0; i < nuevaCap; i++) *(nuevas + i) = nullptr;

        for (int i = 0; i < capacidad; i++) {
            Nodo* n = *(casillas + i);
            while (n != nullptr) {
                Nodo* sig = n->siguiente;
                int pos = funcionHash(n->clave, nuevaCap);
                n->siguiente = *(nuevas + pos);   // se inserta al inicio de su nueva casilla
                *(nuevas + pos) = n;
                n = sig;
            }
        }
        delete[] casillas;
        casillas = nuevas;
        capacidad = nuevaCap;
    }

public:
    TablaHash(int capacidadInicial = 11) {
        capacidad = capacidadInicial < 3 ? 3 : capacidadInicial;
        cantidad = 0;
        comparaciones = 0;
        casillas = new Nodo*[capacidad];
        for (int i = 0; i < capacidad; i++) *(casillas + i) = nullptr;
    }

    ~TablaHash() {
        vaciar();
        delete[] casillas;
    }

    // Copia bloqueada: compartiria los mismos nodos
    TablaHash(const TablaHash&) = delete;
    TablaHash& operator=(const TablaHash&) = delete;

    // Guarda (clave, valor). Si la clave ya existia, reemplaza el valor y devuelve false.
    bool insertar(const string& clave, const V& valor) {
        Nodo* existente = buscarNodo(clave);
        if (existente != nullptr) {
            existente->valor = valor;
            return false;
        }
        if ((cantidad + 1) > capacidad * 3 / 4) agrandar();   // factor de carga > 0.75
        int pos = funcionHash(clave, capacidad);
        *(casillas + pos) = new Nodo(clave, valor, *(casillas + pos));
        cantidad++;
        return true;
    }

    // Devuelve un puntero al valor guardado, o nullptr si la clave no existe
    V* buscar(const string& clave) const {
        Nodo* n = buscarNodo(clave);
        return n == nullptr ? nullptr : &n->valor;
    }

    bool contiene(const string& clave) const { return buscarNodo(clave) != nullptr; }

    // Quita una clave. false si no existia.
    bool eliminar(const string& clave) {
        int pos = funcionHash(clave, capacidad);
        Nodo* anterior = nullptr;
        Nodo* n = *(casillas + pos);
        while (n != nullptr) {
            if (n->clave == clave) {
                if (anterior == nullptr) *(casillas + pos) = n->siguiente;
                else anterior->siguiente = n->siguiente;
                delete n;
                cantidad--;
                return true;
            }
            anterior = n;
            n = n->siguiente;
        }
        return false;
    }

    // Borra todos los datos (la tabla queda vacia pero usable)
    void vaciar() {
        for (int i = 0; i < capacidad; i++) {
            Nodo* n = *(casillas + i);
            while (n != nullptr) {
                Nodo* sig = n->siguiente;
                delete n;
                n = sig;
            }
            *(casillas + i) = nullptr;
        }
        cantidad = 0;
    }

    // Aplica accion(clave, valor) a cada dato guardado
    template <typename Accion>
    void recorrer(Accion accion) const {
        for (int i = 0; i < capacidad; i++)
            for (Nodo* n = *(casillas + i); n != nullptr; n = n->siguiente)
                accion(n->clave, n->valor);
    }

    // Muestra como quedaron repartidas las claves en las casillas
    void mostrarDistribucion() const {
        int ocupadas = 0, colisiones = 0;
        for (int i = 0; i < capacidad; i++) {
            if (*(casillas + i) == nullptr) continue;
            ocupadas++;
            cout << "   [" << i << "]";
            int enCasilla = 0;
            for (Nodo* n = *(casillas + i); n != nullptr; n = n->siguiente) {
                cout << " -> " << n->clave;
                enCasilla++;
            }
            if (enCasilla > 1) colisiones += enCasilla - 1;
            cout << endl;
        }
        cout << "   Casillas: " << capacidad << " | ocupadas: " << ocupadas
             << " | datos: " << cantidad << " | colisiones: " << colisiones
             << " | factor de carga: " << factorCarga() << endl;
    }

    int getCantidad() const { return cantidad; }
    int getCapacidad() const { return capacidad; }
    int getComparaciones() const { return comparaciones; }
    double factorCarga() const { return (double)cantidad / capacidad; }
};

#endif
