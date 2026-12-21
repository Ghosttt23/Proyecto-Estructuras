// ============================================================================
//  pruebaGrafo.cpp
//  Prueba las funciones del grafo (campus y NRCs) y el algoritmo de Dijkstra.
//  Compilar: g++ -Iinclude pruebas/pruebaGrafo.cpp src/algoritmos/Grafo.cpp src/modelo/Camino.cpp
//            src/servicios/Validador.cpp src/servicios/CalendarioLaboral.cpp src/modelo/Hora.cpp
//            src/modelo/Fecha.cpp src/modelo/Feriado.cpp -o pruebaGrafo
// ============================================================================
#include "algoritmos/Grafo.h"
#include "Comprobar.h"

int main() {
    ListaDoble<string> lugares;
    ListaDoble<Camino> caminos;

    cout << "--- Listas del mapa ---" << endl;
    lugares.insertarFinal("ENTRADA"); lugares.insertarFinal("P1"); lugares.insertarFinal("P2");
    lugares.insertarFinal("P3");      lugares.insertarFinal("P4"); lugares.insertarFinal("AISLADO");
    comprobar(existeLugar(lugares, "entrada") && !existeLugar(lugares, "NOEXISTE"), "existeLugar (sin importar mayusculas)");
    comprobar(primerLugar(lugares) == "ENTRADA", "primer lugar de la lista");

    //  ENTRADA --10-- P1 --10-- P2 --10-- P4
    //      \_______50_______ P3 ___5___/
    caminos.insertarFinal(Camino("ENTRADA", "P1", 10));
    caminos.insertarFinal(Camino("P1", "P2", 10));
    caminos.insertarFinal(Camino("P2", "P4", 10));
    caminos.insertarFinal(Camino("ENTRADA", "P3", 50));
    caminos.insertarFinal(Camino("P3", "P4", 5));
    comprobar(estanConectados(caminos, "P1", "ENTRADA") && estanConectados(caminos, "entrada", "p1"),
              "un pasillo sirve en los dos sentidos");
    comprobar(!estanConectados(caminos, "P1", "P4"), "P1 y P4 no tienen pasillo directo");

    cout << "--- Matriz de adyacencia ---" << endl;
    int n = lugares.getCantidad();
    string* nombres = lugaresEnArreglo(lugares);
    comprobar(posicionLugar(nombres, n, "P3") == 3 && posicionLugar(nombres, n, "X") == -1, "posicion de cada lugar");
    int** matriz = armarMatriz(nombres, n, caminos);
    comprobar(*(*(matriz + 0) + 1) == 10 && *(*(matriz + 1) + 0) == 10, "matriz[ENTRADA][P1] = matriz[P1][ENTRADA] = 10");
    comprobar(*(*(matriz + 1) + 4) == 0, "sin pasillo -> 0");
    liberarMatriz(matriz, n);
    delete[] nombres;

    cout << "--- Dijkstra ---" << endl;
    n = lugares.getCantidad();
    nombres = lugaresEnArreglo(lugares);
    matriz = armarMatriz(nombres, n, caminos);
    int* distancia = new int[n];
    int* previo = new int[n];
    dijkstra(matriz, n, 0, distancia, previo);
    comprobar(*(distancia + 4) == 30, "ENTRADA -> P4 = 30 m");
    comprobar(*(distancia + 3) == 35, "ENTRADA -> P3 = 35 m (por P4, no los 50 directos)");
    comprobar(*(distancia + 5) == INFINITO, "lugar sin conexion -> INFINITO");
    delete[] distancia;
    delete[] previo;
    liberarMatriz(matriz, n);
    delete[] nombres;

    cout << "--- Arbol de rutas mas cortas ---" << endl;
    comprobar(padreEnArbolDeRutas(lugares, caminos, "ENTRADA", "P3") == "P4", "en el arbol, el padre de P3 es P4 (no ENTRADA)");
    comprobar(padreEnArbolDeRutas(lugares, caminos, "ENTRADA", "P1") == "ENTRADA", "el padre de P1 es la raiz ENTRADA");
    comprobar(padreEnArbolDeRutas(lugares, caminos, "ENTRADA", "ENTRADA") == "" &&
              padreEnArbolDeRutas(lugares, caminos, "ENTRADA", "AISLADO") == "",
              "la raiz y los lugares sin camino no tienen padre");

    cout << "--- Grafo de NRCs (asignatura - NRC - profesor) ---" << endl;
    ListaDoble<string> vertices;
    ListaDoble<Camino> aristas;
    vertices.insertarFinal("ESTADISTICA"); vertices.insertarFinal("NRC 0004"); vertices.insertarFinal("PROF 0002");
    aristas.insertarFinal(Camino("ESTADISTICA", "NRC 0004", 1));
    aristas.insertarFinal(Camino("NRC 0004", "PROF 0002", 1));
    n = vertices.getCantidad();
    nombres = lugaresEnArreglo(vertices);
    matriz = armarMatriz(nombres, n, aristas);
    comprobar(*(*(matriz + 0) + 1) == 1 && *(*(matriz + 1) + 2) == 1, "materia-NRC y NRC-profesor relacionados (1)");
    comprobar(*(*(matriz + 0) + 2) == 0, "la materia no se une directo al profesor (0)");
    liberarMatriz(matriz, n);
    delete[] nombres;

    return resumen();
}
