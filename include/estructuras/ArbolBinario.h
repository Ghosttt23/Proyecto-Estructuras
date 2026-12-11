// ============================================================================
//  ArbolBinario.h
//  QUE ES: un ARBOL BINARIO DE BUSQUEDA (ABB) GENERICO (plantilla).
//  Cada nodo tiene un dato y dos hijos:
//     - a la IZQUIERDA van los datos MENORES
//     - a la DERECHA van los datos MAYORES
//  Asi, para buscar no se revisa todo: en cada nodo se decide si bajar por
//  la izquierda o por la derecha (como la busqueda binaria).
//
//  Quien dice que dato es "menor" es el Comparador: una clase con una funcion
//  static vaAntes(a, b). Ejemplo: ArbolBinario<int, MenorEntero>.
//
//  Casi todo es RECURSIVO: insertar, buscar, eliminar, recorridos, altura...
//  (cada funcion se llama a si misma con el subarbol izquierdo o derecho;
//  el caso base es el subarbol vacio, nullptr).
//
//  Los nodos se crean con new y se liberan con delete (memoria dinamica).
//  Al ser una plantilla, todo el codigo vive en este .h.
//
//  DONDE SE USA: GestorAsistencia guarda a los docentes ordenados por
//  apellido (ArbolBinario<Docente*, ...>).
// ============================================================================
#ifndef ESTRUCTURAS_ARBOL_BINARIO_H
#define ESTRUCTURAS_ARBOL_BINARIO_H

#include <iostream>
#include <string>
using namespace std;

template <typename T, typename Comparador>
class ArbolBinario {
private:
    struct Nodo {
        T dato;
        Nodo* izquierdo;   // subarbol con los menores
        Nodo* derecho;     // subarbol con los mayores
        Nodo(const T& d) {
            dato = d;
            izquierdo = nullptr;
            derecho = nullptr;
        }
    };

    Nodo* raiz;               // nullptr cuando el arbol esta vacio
    int cantidad;
    mutable int comparaciones;   // cuantos nodos reviso la ultima busqueda

    // Dos datos son "iguales" si ninguno va antes que el otro
    static bool sonIguales(const T& a, const T& b) {
        return !Comparador::vaAntes(a, b) && !Comparador::vaAntes(b, a);
    }

    // ---------------- Funciones recursivas (reciben un subarbol) ----------------

    // Inserta bajando por la izquierda o la derecha hasta encontrar un lugar vacio.
    // "n" se pasa por referencia al puntero para poder colgar el nodo nuevo ahi.
    bool insertarEn(Nodo*& n, const T& d) {
        if (n == nullptr) {                       // caso base: lugar vacio
            n = new Nodo(d);
            return true;
        }
        if (Comparador::vaAntes(d, n->dato)) return insertarEn(n->izquierdo, d);
        if (Comparador::vaAntes(n->dato, d)) return insertarEn(n->derecho, d);
        return false;                             // ya existe: no se repite
    }

    Nodo* buscarEn(Nodo* n, const T& d) const {
        if (n == nullptr) return nullptr;         // caso base: no esta
        comparaciones++;
        if (Comparador::vaAntes(d, n->dato)) return buscarEn(n->izquierdo, d);
        if (Comparador::vaAntes(n->dato, d)) return buscarEn(n->derecho, d);
        return n;                                 // caso base: encontrado
    }

    // El menor de un subarbol es el que esta mas a la izquierda
    Nodo* menorDe(Nodo* n) const {
        while (n->izquierdo != nullptr) n = n->izquierdo;
        return n;
    }

    // Elimina "d" del subarbol. Hay 3 casos:
    //  1) el nodo es una HOJA (sin hijos): se borra y listo
    //  2) tiene UN hijo: el hijo ocupa su lugar
    //  3) tiene DOS hijos: se copia aqui el SUCESOR (el menor del subarbol
    //     derecho) y luego se elimina ese sucesor del subarbol derecho
    bool eliminarEn(Nodo*& n, const T& d) {
        if (n == nullptr) return false;           // no estaba
        if (Comparador::vaAntes(d, n->dato)) return eliminarEn(n->izquierdo, d);
        if (Comparador::vaAntes(n->dato, d)) return eliminarEn(n->derecho, d);

        if (n->izquierdo != nullptr && n->derecho != nullptr) {   // caso 3
            T sucesor = menorDe(n->derecho)->dato;   // copia: ese nodo se va a borrar
            n->dato = sucesor;
            return eliminarEn(n->derecho, sucesor);
        }
        Nodo* borrar = n;                                          // casos 1 y 2
        n = (n->izquierdo != nullptr) ? n->izquierdo : n->derecho;  // hoja -> nullptr
        delete borrar;
        return true;
    }

    // Inorden: izquierda, nodo, derecha -> sale ORDENADO de menor a mayor
    template <typename Accion>
    void inordenEn(Nodo* n, Accion& accion) const {
        if (n == nullptr) return;
        inordenEn(n->izquierdo, accion);
        accion(n->dato);
        inordenEn(n->derecho, accion);
    }

    // Preorden: nodo, izquierda, derecha -> primero la raiz (sirve para copiar el arbol)
    template <typename Accion>
    void preordenEn(Nodo* n, Accion& accion) const {
        if (n == nullptr) return;
        accion(n->dato);
        preordenEn(n->izquierdo, accion);
        preordenEn(n->derecho, accion);
    }

    // Postorden: izquierda, derecha, nodo -> la raiz al final (sirve para borrar el arbol)
    template <typename Accion>
    void postordenEn(Nodo* n, Accion& accion) const {
        if (n == nullptr) return;
        postordenEn(n->izquierdo, accion);
        postordenEn(n->derecho, accion);
        accion(n->dato);
    }

    // Altura = niveles del camino mas largo. Vacio = 0, solo la raiz = 1.
    int alturaDe(Nodo* n) const {
        if (n == nullptr) return 0;
        int izq = alturaDe(n->izquierdo);
        int der = alturaDe(n->derecho);
        return 1 + (izq > der ? izq : der);
    }

    int contarNodosEn(Nodo* n) const {
        if (n == nullptr) return 0;
        return 1 + contarNodosEn(n->izquierdo) + contarNodosEn(n->derecho);
    }

    int contarHojasEn(Nodo* n) const {
        if (n == nullptr) return 0;
        if (n->izquierdo == nullptr && n->derecho == nullptr) return 1;
        return contarHojasEn(n->izquierdo) + contarHojasEn(n->derecho);
    }

    // Busca TODOS los datos que "coinciden" con una clave. clave(dato) devuelve:
    //   < 0 si lo buscado es menor que el dato (seguir solo por la izquierda)
    //   > 0 si es mayor (seguir solo por la derecha)
    //   = 0 si coincide (se reporta y se sigue por ambos lados, pueden haber mas)
    template <typename Clave, typename Accion>
    void buscarTodosEn(Nodo* n, Clave& clave, Accion& accion) const {
        if (n == nullptr) return;
        comparaciones++;
        int c = clave(n->dato);
        if (c <= 0) buscarTodosEn(n->izquierdo, clave, accion);
        if (c == 0) accion(n->dato);
        if (c >= 0) buscarTodosEn(n->derecho, clave, accion);
    }

    // Dibuja el arbol "acostado": la raiz a la izquierda, el subarbol derecho
    // arriba y el izquierdo abajo. Cada nivel se corre 6 espacios.
    template <typename ATexto>
    void dibujarEn(Nodo* n, int nivel, ATexto& aTexto) const {
        if (n == nullptr) return;
        dibujarEn(n->derecho, nivel + 1, aTexto);
        cout << "   " << string(nivel * 6, ' ') << (nivel == 0 ? "" : "--") << aTexto(n->dato) << endl;
        dibujarEn(n->izquierdo, nivel + 1, aTexto);
    }

    // Libera el subarbol en postorden (primero los hijos y luego el nodo)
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
        comparaciones = 0;
    }
    ~ArbolBinario() { vaciar(); }

    // Se bloquea la copia (dos arboles compartirian los mismos nodos)
    ArbolBinario(const ArbolBinario&) = delete;
    ArbolBinario& operator=(const ArbolBinario&) = delete;

    // ---- Operaciones basicas ----
    bool insertar(const T& d) {                 // false si ya estaba
        if (!insertarEn(raiz, d)) return false;
        cantidad++;
        return true;
    }

    T* buscar(const T& d) const {               // nullptr si no esta
        comparaciones = 0;
        Nodo* n = buscarEn(raiz, d);
        return n == nullptr ? nullptr : &n->dato;
    }

    bool contiene(const T& d) const { return buscar(d) != nullptr; }

    bool eliminar(const T& d) {                 // false si no estaba
        if (!eliminarEn(raiz, d)) return false;
        cantidad--;
        return true;
    }

    void vaciar() {
        liberar(raiz);
        raiz = nullptr;
        cantidad = 0;
    }

    // ---- Recorridos (aplican "accion" a cada dato) ----
    template <typename Accion>
    void inorden(Accion accion) const { inordenEn(raiz, accion); }

    template <typename Accion>
    void preorden(Accion accion) const { preordenEn(raiz, accion); }

    template <typename Accion>
    void postorden(Accion accion) const { postordenEn(raiz, accion); }

    // Recorrido por NIVELES (anchura): la raiz, luego sus hijos, luego los nietos...
    // Usa un arreglo dinamico como COLA: se saca por "frente" y se mete por "fin".
    // accion(dato, nivel) con nivel 0 = raiz.
    template <typename Accion>
    void porNiveles(Accion accion) const {
        if (raiz == nullptr) return;
        Nodo** cola = new Nodo*[cantidad];
        int* niveles = new int[cantidad];
        int frente = 0, fin = 0;
        *(cola + fin) = raiz;
        *(niveles + fin) = 0;
        fin++;
        while (frente < fin) {
            Nodo* n = *(cola + frente);
            int nivel = *(niveles + frente);
            frente++;
            accion(n->dato, nivel);
            if (n->izquierdo != nullptr) { *(cola + fin) = n->izquierdo; *(niveles + fin) = nivel + 1; fin++; }
            if (n->derecho != nullptr)   { *(cola + fin) = n->derecho;   *(niveles + fin) = nivel + 1; fin++; }
        }
        delete[] cola;
        delete[] niveles;
    }

    template <typename Clave, typename Accion>
    void buscarTodos(Clave clave, Accion accion) const {
        comparaciones = 0;
        buscarTodosEn(raiz, clave, accion);
    }

    // aTexto(dato) devuelve el texto que se muestra en cada nodo
    template <typename ATexto>
    void dibujar(ATexto aTexto) const { dibujarEn(raiz, 0, aTexto); }

    // ---- Datos del arbol ----
    int altura() const { return alturaDe(raiz); }
    int contarNodosRecursivo() const { return contarNodosEn(raiz); }
    int contarHojas() const { return contarHojasEn(raiz); }
    int getCantidad() const { return cantidad; }
    bool estaVacio() const { return raiz == nullptr; }
    int getComparaciones() const { return comparaciones; }
    T* getRaiz() const { return raiz == nullptr ? nullptr : &raiz->dato; }
};

#endif
