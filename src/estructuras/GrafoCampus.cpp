// ============================================================================
//  GrafoCampus.cpp
//  Implementacion del grafo del campus: agregar lugares y pasillos,
//  algoritmo de Dijkstra y reconstruccion de la ruta con una pila.
// ============================================================================
#include "estructuras/GrafoCampus.h"
#include "servicios/Validador.h"
#include <iomanip>

// ---------------------------- Memoria ----------------------------

GrafoCampus::GrafoCampus() {
    numLugares = 0;
    capacidad = 8;

    nombres = new string[capacidad];
    adyacencia = new Arista*[capacidad];
    for (int i = 0; i < capacidad; i++) *(adyacencia + i) = nullptr;
}

GrafoCampus::~GrafoCampus() {
    vaciar();
    delete[] nombres;
    delete[] adyacencia;
}

// Libera todas las aristas y deja el grafo sin lugares
void GrafoCampus::vaciar() {
    for (int i = 0; i < numLugares; i++) {
        Arista* a = *(adyacencia + i);
        while (a != nullptr) {
            Arista* sig = a->siguiente;
            delete a;
            a = sig;
        }
        *(adyacencia + i) = nullptr;
    }
    numLugares = 0;
    indice.vaciar();
}

// Duplica el tamano de los arreglos de lugares
void GrafoCampus::crecer() {
    int nuevaCap = capacidad * 2;
    string* nuevosNombres = new string[nuevaCap];
    Arista** nuevaAdy = new Arista*[nuevaCap];
    for (int i = 0; i < nuevaCap; i++) *(nuevaAdy + i) = nullptr;
    for (int i = 0; i < numLugares; i++) {
        *(nuevosNombres + i) = *(nombres + i);
        *(nuevaAdy + i) = *(adyacencia + i);   // las listas se reutilizan, solo se mueve el puntero
    }
    delete[] nombres;
    delete[] adyacencia;
    nombres = nuevosNombres;
    adyacencia = nuevaAdy;
    capacidad = nuevaCap;
}

// ---------------------------- Auxiliares ----------------------------

// Gracias a la tabla hash, encontrar un lugar por su nombre es O(1)
int GrafoCampus::posicionDe(const string& nombre) const {
    int* pos = indice.buscar(Validador::aMayusculas(nombre));
    return pos == nullptr ? -1 : *pos;
}

GrafoCampus::Arista* GrafoCampus::buscarArista(int desde, int hasta) const {
    for (Arista* a = *(adyacencia + desde); a != nullptr; a = a->siguiente)
        if (a->destino == hasta) return a;
    return nullptr;
}

// Inserta al inicio de la lista de vecinos (es lo mas rapido)
void GrafoCampus::agregarArista(int desde, int hasta, int metros) {
    Arista* nueva = new Arista;
    nueva->destino = hasta;
    nueva->metros = metros;
    nueva->siguiente = *(adyacencia + desde);
    *(adyacencia + desde) = nueva;
}

// ---------------------------- Construir ----------------------------

bool GrafoCampus::agregarLugar(string nombre) {
    if (!Validador::esLugar(nombre)) return false;
    nombre = Validador::aMayusculas(nombre);
    if (indice.contiene(nombre)) return false;   // no se repiten lugares

    if (numLugares == capacidad) crecer();
    *(nombres + numLugares) = nombre;
    *(adyacencia + numLugares) = nullptr;
    indice.insertar(nombre, numLugares);
    numLugares++;
    return true;
}

// Grafo NO dirigido: el pasillo se guarda en las dos listas (a->b y b->a)
bool GrafoCampus::conectar(string a, string b, int metros) {
    int pa = posicionDe(a), pb = posicionDe(b);
    if (pa < 0 || pb < 0 || pa == pb) return false;
    if (metros < 1 || metros > MAX_METROS) return false;
    if (buscarArista(pa, pb) != nullptr) return false;
    agregarArista(pa, pb, metros);
    agregarArista(pb, pa, metros);
    return true;
}

// Mapa de ejemplo: entrada, servicios, bloques A, B, C y laboratorios
void GrafoCampus::cargarPorDefecto() {
    vaciar();
    agregarLugar("ENTRADA");  agregarLugar("BIBLIOTECA"); agregarLugar("CAFETERIA");
    agregarLugar("A-101");    agregarLugar("A-102");      agregarLugar("A-201"); agregarLugar("A-204");
    agregarLugar("B-101");    agregarLugar("B-102");      agregarLugar("B-201");
    agregarLugar("C-301");    agregarLugar("C-302");
    agregarLugar("LAB1");     agregarLugar("LAB2");       agregarLugar("LAB3");

    conectar("ENTRADA", "BIBLIOTECA", 80);
    conectar("ENTRADA", "CAFETERIA", 120);
    conectar("ENTRADA", "A-101", 60);
    conectar("A-101", "A-102", 15);
    conectar("A-101", "A-201", 25);
    conectar("A-201", "A-204", 20);
    conectar("A-102", "B-101", 90);
    conectar("A-204", "B-201", 85);
    conectar("BIBLIOTECA", "B-101", 50);
    conectar("BIBLIOTECA", "LAB1", 110);
    conectar("B-101", "B-102", 15);
    conectar("B-101", "B-201", 25);
    conectar("B-201", "C-301", 70);
    conectar("CAFETERIA", "C-301", 60);
    conectar("CAFETERIA", "LAB1", 40);
    conectar("C-301", "C-302", 15);
    conectar("LAB1", "LAB2", 20);
    conectar("LAB2", "LAB3", 20);
    conectar("LAB3", "C-302", 45);
}

// ---------------------------- Consultas ----------------------------

bool GrafoCampus::existeLugar(string nombre) const { return posicionDe(nombre) >= 0; }

bool GrafoCampus::estanConectados(string a, string b) const {
    int pa = posicionDe(a), pb = posicionDe(b);
    return pa >= 0 && pb >= 0 && buscarArista(pa, pb) != nullptr;
}

int GrafoCampus::getNumLugares() const { return numLugares; }

int GrafoCampus::getNumConexiones() const {
    int total = 0;
    for (int i = 0; i < numLugares; i++)
        for (Arista* a = *(adyacencia + i); a != nullptr; a = a->siguiente) total++;
    return total / 2;   // cada pasillo esta guardado dos veces
}

string GrafoCampus::getNombre(int posicion) const {
    if (posicion < 0 || posicion >= numLugares) return "";
    return *(nombres + posicion);
}

// ---------------------------- Dijkstra ----------------------------

// 1) Todas las distancias empiezan en INFINITO, menos el origen (0).
// 2) Se elige el lugar NO visitado con menor distancia y se marca visitado.
// 3) Se "relaja" cada vecino: si pasar por ese lugar acorta el camino, se actualiza
//    su distancia y se recuerda de donde se vino (previo).
// 4) Se repite hasta visitar todos. Complejidad O(V^2) con arreglos.
void GrafoCampus::dijkstra(int origen, int* distancia, int* previo) const {
    bool* visitado = new bool[numLugares];
    for (int i = 0; i < numLugares; i++) {
        *(distancia + i) = INFINITO;
        *(previo + i) = -1;
        *(visitado + i) = false;
    }
    *(distancia + origen) = 0;

    for (int paso = 0; paso < numLugares; paso++) {
        int actual = -1;
        for (int i = 0; i < numLugares; i++)
            if (!*(visitado + i) && (actual == -1 || *(distancia + i) < *(distancia + actual))) actual = i;
        if (actual == -1 || *(distancia + actual) == INFINITO) break;   // lo que queda no es alcanzable
        *(visitado + actual) = true;

        for (Arista* a = *(adyacencia + actual); a != nullptr; a = a->siguiente) {
            int nueva = *(distancia + actual) + a->metros;
            if (!*(visitado + a->destino) && nueva < *(distancia + a->destino)) {
                *(distancia + a->destino) = nueva;
                *(previo + a->destino) = actual;
            }
        }
    }
    delete[] visitado;
}

// Se camina hacia atras con previo[] desde el destino y se apila cada lugar;
// al desapilar sale en orden: origen ... destino
int GrafoCampus::rutaMasCorta(string origen, string destino, Pila<string>& camino) const {
    camino.vaciar();
    int po = posicionDe(origen), pd = posicionDe(destino);
    if (po < 0 || pd < 0) return -1;

    int* distancia = new int[numLugares];
    int* previo = new int[numLugares];
    dijkstra(po, distancia, previo);

    int metros = *(distancia + pd);
    if (metros != INFINITO) {
        for (int v = pd; v != -1; v = *(previo + v)) camino.apilar(*(nombres + v));
    } else {
        metros = -1;
    }
    delete[] distancia;
    delete[] previo;
    return metros;
}

// ---------------------------- Mostrar ----------------------------

void GrafoCampus::mostrarMapa() const {
    cout << "Mapa del campus: " << numLugares << " lugares, "
         << getNumConexiones() << " pasillos" << endl;
    for (int i = 0; i < numLugares; i++) {
        cout << "   " << left << setw(12) << *(nombres + i) << right << ":";
        if (*(adyacencia + i) == nullptr) cout << " (sin conexiones)";
        for (Arista* a = *(adyacencia + i); a != nullptr; a = a->siguiente)
            cout << " " << *(nombres + a->destino) << "(" << a->metros << "m)";
        cout << endl;
    }
}

// ---------------------------- Arbol de rutas ----------------------------

// Imprime el lugar v y luego, con RECURSIVIDAD, a sus hijos: los lugares cuyo
// previo es v. Cada nivel del arbol se corre 4 espacios.
void GrafoCampus::dibujarRama(int v, int nivel, const int* distancia, const int* previo) const {
    cout << "   " << string(nivel * 4, ' ') << (nivel == 0 ? "" : "+-- ") << *(nombres + v)
         << " (" << *(distancia + v) << " m)" << endl;
    for (int hijo = 0; hijo < numLugares; hijo++)
        if (*(previo + hijo) == v) dibujarRama(hijo, nivel + 1, distancia, previo);
}

void GrafoCampus::mostrarArbolDeRutas(string origen) const {
    int po = posicionDe(origen);
    if (po < 0) {
        cout << "El lugar " << origen << " no existe en el mapa." << endl;
        return;
    }
    int* distancia = new int[numLugares];
    int* previo = new int[numLugares];
    dijkstra(po, distancia, previo);

    cout << "Arbol de rutas mas cortas desde " << *(nombres + po) << " (Dijkstra):" << endl;
    cout << "Para llegar a un lugar se baja desde la raiz por sus ramas." << endl << endl;
    dibujarRama(po, 0, distancia, previo);

    int sinCamino = 0;
    for (int i = 0; i < numLugares; i++)
        if (*(distancia + i) == INFINITO) sinCamino++;
    if (sinCamino > 0) cout << "(" << sinCamino << " lugar(es) sin camino no aparecen en el arbol)" << endl;
    delete[] distancia;
    delete[] previo;
}

string GrafoCampus::padreEnArbolDeRutas(string origen, string lugar) const {
    int po = posicionDe(origen), pl = posicionDe(lugar);
    if (po < 0 || pl < 0) return "";
    int* distancia = new int[numLugares];
    int* previo = new int[numLugares];
    dijkstra(po, distancia, previo);
    string padre = *(previo + pl) == -1 ? "" : *(nombres + *(previo + pl));
    delete[] distancia;
    delete[] previo;
    return padre;
}

void GrafoCampus::mostrarDistanciasDesde(string origen) const {
    int po = posicionDe(origen);
    if (po < 0) {
        cout << "El lugar " << origen << " no existe en el mapa." << endl;
        return;
    }
    int* distancia = new int[numLugares];
    int* previo = new int[numLugares];
    dijkstra(po, distancia, previo);

    cout << "Distancias mas cortas desde " << *(nombres + po) << " (Dijkstra):" << endl;
    for (int i = 0; i < numLugares; i++) {
        if (i == po) continue;
        cout << "   " << left << setw(12) << *(nombres + i) << right;
        if (*(distancia + i) == INFINITO) {
            cout << " sin camino" << endl;
            continue;
        }
        cout << setw(6) << *(distancia + i) << " m  | llega desde " << *(nombres + *(previo + i)) << endl;
    }
    delete[] distancia;
    delete[] previo;
}
