// ============================================================================
//  Grafo.cpp
//  Implementacion de las funciones del grafo del campus: matriz de
//  adyacencia y algoritmo de Dijkstra.
// ============================================================================
#include "algoritmos/Grafo.h"
#include "servicios/Validador.h"
#include <iostream>
#include <iomanip>

// ---------------------------- Consultas ----------------------------

bool existeLugar(const ListaDoble<string>& lugares, string nombre) {
    nombre = Validador::aMayusculas(nombre);
    return lugares.buscar([&](const string& l) { return l == nombre; }) != nullptr;
}

bool estanConectados(const ListaDoble<Camino>& caminos, string a, string b) {
    a = Validador::aMayusculas(a);
    b = Validador::aMayusculas(b);
    return caminos.buscar([&](const Camino& c) { return c.une(a, b); }) != nullptr;
}

string primerLugar(const ListaDoble<string>& lugares) {
    string* primero = lugares.buscar([](const string&) { return true; });
    return primero == nullptr ? "" : *primero;
}

// ---------------------------- Matriz ----------------------------

// Copia los lugares de la lista a un arreglo dinamico (hay que liberarlo con delete[])
string* lugaresEnArreglo(const ListaDoble<string>& lugares) {
    string* nombres = new string[lugares.getCantidad()];
    int i = 0;
    lugares.recorrerAdelante([&](const string& l) { *(nombres + i++) = l; });
    return nombres;
}

// Busqueda secuencial del nombre en el arreglo
int posicionLugar(const string* nombres, int n, string nombre) {
    nombre = Validador::aMayusculas(nombre);
    for (int i = 0; i < n; i++)
        if (*(nombres + i) == nombre) return i;
    return -1;
}

// Matriz n x n con new. Como el grafo NO es dirigido, cada pasillo se pone en
// [a][b] y en [b][a].
int** armarMatriz(const string* nombres, int n, const ListaDoble<Camino>& caminos) {
    int** matriz = new int*[n];
    for (int i = 0; i < n; i++) {
        *(matriz + i) = new int[n];
        for (int j = 0; j < n; j++) *(*(matriz + i) + j) = 0;
    }
    caminos.recorrerAdelante([&](const Camino& c) {
        int a = posicionLugar(nombres, n, c.getOrigen());
        int b = posicionLugar(nombres, n, c.getDestino());
        if (a < 0 || b < 0) return;
        *(*(matriz + a) + b) = c.getMetros();
        *(*(matriz + b) + a) = c.getMetros();
    });
    return matriz;
}

void liberarMatriz(int** matriz, int n) {
    for (int i = 0; i < n; i++) delete[] *(matriz + i);
    delete[] matriz;
}

// ---------------------------- Dijkstra ----------------------------

// 1) Todas las distancias empiezan en INFINITO, menos el origen (0).
// 2) Se elige el lugar NO visitado con menor distancia y se marca visitado.
// 3) Se revisa cada vecino: si pasar por ese lugar acorta el camino, se cambia
//    su distancia y se recuerda de donde se vino (previo).
// 4) Se repite hasta visitar todos. Complejidad O(V^2) con la matriz.
void dijkstra(int** matriz, int n, int origen, int* distancia, int* previo) {
    bool* visitado = new bool[n];
    for (int i = 0; i < n; i++) {
        *(distancia + i) = INFINITO;
        *(previo + i) = -1;
        *(visitado + i) = false;
    }
    *(distancia + origen) = 0;

    for (int paso = 0; paso < n; paso++) {
        int actual = -1;
        for (int i = 0; i < n; i++)
            if (!*(visitado + i) && (actual == -1 || *(distancia + i) < *(distancia + actual))) actual = i;
        if (actual == -1 || *(distancia + actual) == INFINITO) break;   // lo que queda no es alcanzable
        *(visitado + actual) = true;

        for (int vecino = 0; vecino < n; vecino++) {
            int metros = *(*(matriz + actual) + vecino);
            if (metros == 0) continue;   // no hay pasillo
            int nueva = *(distancia + actual) + metros;
            if (!*(visitado + vecino) && nueva < *(distancia + vecino)) {
                *(distancia + vecino) = nueva;
                *(previo + vecino) = actual;
            }
        }
    }
    delete[] visitado;
}

string padreEnArbolDeRutas(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos,
                           string origen, string lugar) {
    int n = lugares.getCantidad();
    string* nombres = lugaresEnArreglo(lugares);
    int po = posicionLugar(nombres, n, origen), pl = posicionLugar(nombres, n, lugar);
    string padre = "";
    if (po >= 0 && pl >= 0) {
        int** matriz = armarMatriz(nombres, n, caminos);
        int* distancia = new int[n];
        int* previo = new int[n];
        dijkstra(matriz, n, po, distancia, previo);
        if (*(previo + pl) != -1) padre = *(nombres + *(previo + pl));
        delete[] distancia;
        delete[] previo;
        liberarMatriz(matriz, n);
    }
    delete[] nombres;
    return padre;
}

// ---------------------------- Mostrar ----------------------------

void mostrarMapaCampus(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos) {
    cout << "Mapa del campus: " << lugares.getCantidad() << " lugares, "
         << caminos.getCantidad() << " pasillos" << endl;
    lugares.recorrerAdelante([&](const string& l) {
        cout << "   " << left << setw(12) << l << right << ":";
        bool tieneVecinos = false;
        caminos.recorrerAdelante([&](const Camino& c) {
            if (c.getOrigen() == l) cout << " " << c.getDestino() << "(" << c.getMetros() << "m)";
            else if (c.getDestino() == l) cout << " " << c.getOrigen() << "(" << c.getMetros() << "m)";
            else return;
            tieneVecinos = true;
        });
        if (!tieneVecinos) cout << " (sin conexiones)";
        cout << endl;
    });
}

void mostrarDistancias(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos, string origen) {
    int n = lugares.getCantidad();
    string* nombres = lugaresEnArreglo(lugares);
    int po = posicionLugar(nombres, n, origen);
    if (po < 0) {
        cout << "El lugar " << origen << " no existe en el mapa." << endl;
        delete[] nombres;
        return;
    }
    int** matriz = armarMatriz(nombres, n, caminos);
    int* distancia = new int[n];
    int* previo = new int[n];
    dijkstra(matriz, n, po, distancia, previo);

    cout << "Distancias mas cortas desde " << *(nombres + po) << " (Dijkstra):" << endl;
    for (int i = 0; i < n; i++) {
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
    liberarMatriz(matriz, n);
    delete[] nombres;
}

// Imprime el lugar v y luego, con RECURSIVIDAD, a sus hijos: los lugares cuyo
// previo es v. Cada nivel del arbol se corre 4 espacios.
static void dibujarRama(const string* nombres, int n, int v, int nivel, const int* distancia, const int* previo) {
    cout << "   " << string(nivel * 4, ' ') << (nivel == 0 ? "" : "+-- ") << *(nombres + v)
         << " (" << *(distancia + v) << " m)" << endl;
    for (int hijo = 0; hijo < n; hijo++)
        if (*(previo + hijo) == v) dibujarRama(nombres, n, hijo, nivel + 1, distancia, previo);
}

void dibujarArbolDeRutas(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos, string origen) {
    int n = lugares.getCantidad();
    string* nombres = lugaresEnArreglo(lugares);
    int po = posicionLugar(nombres, n, origen);
    if (po < 0) {
        cout << "El lugar " << origen << " no existe en el mapa." << endl;
        delete[] nombres;
        return;
    }
    int** matriz = armarMatriz(nombres, n, caminos);
    int* distancia = new int[n];
    int* previo = new int[n];
    dijkstra(matriz, n, po, distancia, previo);

    cout << "Arbol de rutas mas cortas desde " << *(nombres + po) << " (Dijkstra):" << endl;
    cout << "Para llegar a un lugar se baja desde la raiz por sus ramas." << endl << endl;
    dibujarRama(nombres, n, po, 0, distancia, previo);

    int sinCamino = 0;
    for (int i = 0; i < n; i++)
        if (*(distancia + i) == INFINITO) sinCamino++;
    if (sinCamino > 0) cout << "(" << sinCamino << " lugar(es) sin camino no aparecen en el arbol)" << endl;
    delete[] distancia;
    delete[] previo;
    liberarMatriz(matriz, n);
    delete[] nombres;
}
