// ============================================================================
//  ListaDoble.h
//  QUE ES: una lista doblemente enlazada GENERICA (plantilla / template).
//  Sirve para guardar cualquier tipo de dato: ListaDoble<Docente>,
//  ListaDoble<Asistencia>, etc.
//
//  Cada nodo conoce al nodo siguiente y al anterior, por eso la lista se
//  puede recorrer de inicio a fin y de fin a inicio.
//  Los nodos se crean con new y se liberan con delete (memoria dinamica).
//
//  Al ser una plantilla, todo el codigo vive en este .h (el compilador
//  necesita verlo completo para crear la version de cada tipo).
// ============================================================================
#ifndef ESTRUCTURAS_LISTA_DOBLE_H
#define ESTRUCTURAS_LISTA_DOBLE_H

template <typename T>
class ListaDoble {
private:
    // Nodo interno: el dato y los dos enlaces
    struct Nodo {
        T dato;
        Nodo* siguiente;
        Nodo* anterior;
        Nodo(const T& d) {
            dato = d;
            siguiente = nullptr;
            anterior = nullptr;
        }
    };

    Nodo* primero;   // nullptr cuando la lista esta vacia
    Nodo* ultimo;
    int cantidad;

    // Cuenta los nodos de forma RECURSIVA: 1 + lo que queda desde el siguiente
    int contarDesde(Nodo* n) const {
        if (n == nullptr) return 0;            // caso base: fin de la lista
        return 1 + contarDesde(n->siguiente);  // caso recursivo
    }

    // Quita un nodo de la lista uniendo a sus vecinos, y lo libera
    void desenlazar(Nodo* n) {
        if (n->anterior != nullptr) n->anterior->siguiente = n->siguiente;
        else primero = n->siguiente;
        if (n->siguiente != nullptr) n->siguiente->anterior = n->anterior;
        else ultimo = n->anterior;
        delete n;
        cantidad--;
    }

public:
    ListaDoble() {
        primero = nullptr;
        ultimo = nullptr;
        cantidad = 0;
    }
    ~ListaDoble() { vaciar(); }

    // Se bloquea la copia: dos listas compartirian los mismos nodos
    // y al destruirse se liberaria dos veces la misma memoria.
    ListaDoble(const ListaDoble&) = delete;
    ListaDoble& operator=(const ListaDoble&) = delete;

    // Agrega al final y devuelve un puntero al dato ya guardado en la lista
    // (ese puntero no cambia mientras el nodo exista; la tabla hash lo usa).
    T* insertarFinal(const T& d) {
        Nodo* nuevo = new Nodo(d);
        if (primero == nullptr) {
            primero = ultimo = nuevo;
        } else {
            ultimo->siguiente = nuevo;
            nuevo->anterior = ultimo;
            ultimo = nuevo;
        }
        cantidad++;
        return &nuevo->dato;
    }

    // Busqueda SECUENCIAL: revisa nodo por nodo hasta que "cumple" sea true.
    // Si se pasa "comparaciones", cuenta cuantos nodos reviso (para compararla con hash).
    template <typename Condicion>
    T* buscar(Condicion cumple, int* comparaciones = nullptr) const {
        int revisados = 0;
        for (Nodo* n = primero; n != nullptr; n = n->siguiente) {
            revisados++;
            if (cumple(n->dato)) {
                if (comparaciones) *comparaciones = revisados;
                return &n->dato;
            }
        }
        if (comparaciones) *comparaciones = revisados;
        return nullptr;
    }

    // Elimina TODOS los nodos que cumplan la condicion. Devuelve cuantos borro.
    template <typename Condicion>
    int eliminarSi(Condicion cumple) {
        int borrados = 0;
        Nodo* n = primero;
        while (n != nullptr) {
            Nodo* sig = n->siguiente;   // se guarda antes de borrar
            if (cumple(n->dato)) {
                desenlazar(n);
                borrados++;
            }
            n = sig;
        }
        return borrados;
    }

    // Recorre de inicio a fin y aplica "accion" a cada dato
    template <typename Accion>
    void recorrerAdelante(Accion accion) const {
        for (Nodo* n = primero; n != nullptr; n = n->siguiente) accion(n->dato);
    }

    // Recorre de fin a inicio (gracias al puntero "anterior")
    template <typename Accion>
    void recorrerAtras(Accion accion) const {
        for (Nodo* n = ultimo; n != nullptr; n = n->anterior) accion(n->dato);
    }

    // Libera todos los nodos
    void vaciar() {
        while (primero != nullptr) {
            Nodo* sig = primero->siguiente;
            delete primero;
            primero = sig;
        }
        ultimo = nullptr;
        cantidad = 0;
    }

    int getCantidad() const { return cantidad; }
    int contarRecursivo() const { return contarDesde(primero); }
    bool estaVacia() const { return cantidad == 0; }
};

#endif
