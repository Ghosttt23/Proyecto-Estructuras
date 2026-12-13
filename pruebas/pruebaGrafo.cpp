// ============================================================================
//  pruebaGrafo.cpp
//  Prueba las funciones del grafo del campus y el algoritmo de Dijkstra.
//  Compilar: g++ -Iinclude pruebas/pruebaGrafo.cpp src/algoritmos/Grafo.cpp src/modelo/Camino.cpp
//            src/servicios/Validador.cpp src/servicios/CalendarioLaboral.cpp src/modelo/Hora.cpp
//            src/modelo/Fecha.cpp src/modelo/Feriado.cpp src/modelo/FechaGenerada.cpp -o pruebaGrafo
// ============================================================================
#include "algoritmos/Grafo.h"
#include "Comprobar.h"

// Saca la ruta de la pila y la une en un texto "A>B>C"
static string rutaTexto(Pila<string>& camino) {
    string texto = "", lugar;
    while (camino.desapilar(lugar)) texto += (texto == "" ? "" : ">") + lugar;
    return texto;
}

int main() {
    ListaDoble<string> lugares;
    ListaDoble<Camino> caminos;
    Pila<string> camino;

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
    comprobar(rutaMasCorta(lugares, caminos, "ENTRADA", "P4", camino) == 30, "ENTRADA -> P4 = 30 m");
    comprobar(rutaTexto(camino) == "ENTRADA>P1>P2>P4", "ruta ENTRADA>P1>P2>P4");
    comprobar(rutaMasCorta(lugares, caminos, "ENTRADA", "P3", camino) == 35, "ENTRADA -> P3 = 35 m (por P4, no los 50 directos)");
    comprobar(rutaTexto(camino) == "ENTRADA>P1>P2>P4>P3", "ruta ENTRADA>P1>P2>P4>P3");
    comprobar(rutaMasCorta(lugares, caminos, "ENTRADA", "AISLADO", camino) == -1, "lugar sin conexion -> -1");

    cout << "--- Arbol de rutas mas cortas ---" << endl;
    comprobar(padreEnArbolDeRutas(lugares, caminos, "ENTRADA", "P3") == "P4", "en el arbol, el padre de P3 es P4 (no ENTRADA)");
    comprobar(padreEnArbolDeRutas(lugares, caminos, "ENTRADA", "P1") == "ENTRADA", "el padre de P1 es la raiz ENTRADA");
    comprobar(padreEnArbolDeRutas(lugares, caminos, "ENTRADA", "ENTRADA") == "" &&
              padreEnArbolDeRutas(lugares, caminos, "ENTRADA", "AISLADO") == "",
              "la raiz y los lugares sin camino no tienen padre");

    cout << "--- Mapa por defecto ---" << endl;
    cargarMapaPorDefecto(lugares, caminos);
    comprobar(lugares.getCantidad() == 15 && caminos.getCantidad() == 19 && !existeLugar(lugares, "AISLADO"),
              "15 lugares, 19 pasillos y se borro el mapa anterior");
    int m = rutaMasCorta(lugares, caminos, "ENTRADA", "C-302", camino);
    cout << "     ENTRADA -> C-302: " << m << " m, " << rutaTexto(camino) << endl;
    comprobar(m == 195, "ENTRADA -> C-302 = 195 m");

    return resumen();
}
