// ============================================================================
//  pruebaGrafo.cpp
//  Prueba el grafo del campus y el algoritmo de Dijkstra.
//  Compilar: g++ -Iinclude pruebas/pruebaGrafo.cpp src/estructuras/GrafoCampus.cpp src/servicios/Validador.cpp
//            src/servicios/CalendarioLaboral.cpp src/modelo/Hora.cpp src/modelo/Fecha.cpp src/modelo/Feriado.cpp src/modelo/FechaGenerada.cpp -o pruebaGrafo
// ============================================================================
#include "estructuras/GrafoCampus.h"
#include "Comprobar.h"

// Saca la ruta de la pila y la une en un texto "A>B>C"
static string rutaTexto(Pila<string>& camino) {
    string texto = "", lugar;
    while (camino.desapilar(lugar)) texto += (texto == "" ? "" : ">") + lugar;
    return texto;
}

int main() {
    GrafoCampus g;
    Pila<string> camino;

    cout << "--- Construccion ---" << endl;
    comprobar(g.agregarLugar("entrada") && g.existeLugar("ENTRADA"), "agrega lugar (en mayusculas)");
    comprobar(!g.agregarLugar("ENTRADA"), "no repite lugares");
    comprobar(!g.agregarLugar("X"), "nombre invalido no");
    g.agregarLugar("P1"); g.agregarLugar("P2"); g.agregarLugar("P3"); g.agregarLugar("P4");
    g.agregarLugar("AISLADO");
    comprobar(g.conectar("ENTRADA", "P1", 10), "conecta ENTRADA-P1");
    comprobar(!g.conectar("P1", "ENTRADA", 5), "no conecta dos veces (no dirigido)");
    comprobar(!g.conectar("P1", "P1", 5), "no conecta un lugar consigo mismo");
    comprobar(!g.conectar("P1", "NOEXISTE", 5), "no conecta con un lugar inexistente");
    comprobar(!g.conectar("P1", "P2", 0), "distancia 0 no");

    //  ENTRADA --10-- P1 --10-- P2 --10-- P4
    //      \_______50_______ P3 ___5___/
    g.conectar("P1", "P2", 10);
    g.conectar("P2", "P4", 10);
    g.conectar("ENTRADA", "P3", 50);
    g.conectar("P3", "P4", 5);
    comprobar(g.getNumConexiones() == 5, "5 pasillos");

    cout << "--- Dijkstra ---" << endl;
    comprobar(g.rutaMasCorta("ENTRADA", "P4", camino) == 30, "ENTRADA -> P4 = 30 m");
    comprobar(rutaTexto(camino) == "ENTRADA>P1>P2>P4", "ruta ENTRADA>P1>P2>P4");
    comprobar(g.rutaMasCorta("ENTRADA", "P3", camino) == 35, "ENTRADA -> P3 = 35 m (por P4, no los 50 directos)");
    comprobar(rutaTexto(camino) == "ENTRADA>P1>P2>P4>P3", "ruta ENTRADA>P1>P2>P4>P3");
    comprobar(g.rutaMasCorta("ENTRADA", "AISLADO", camino) == -1, "lugar sin conexion -> -1");

    cout << "--- Arbol de rutas mas cortas ---" << endl;
    comprobar(g.padreEnArbolDeRutas("ENTRADA", "P3") == "P4", "en el arbol, el padre de P3 es P4 (no ENTRADA)");
    comprobar(g.padreEnArbolDeRutas("ENTRADA", "P1") == "ENTRADA", "el padre de P1 es la raiz ENTRADA");
    comprobar(g.padreEnArbolDeRutas("ENTRADA", "ENTRADA") == "" && g.padreEnArbolDeRutas("ENTRADA", "AISLADO") == "",
              "la raiz y los lugares sin camino no tienen padre");

    cout << "--- Mapa por defecto ---" << endl;
    g.cargarPorDefecto();
    comprobar(g.getNumLugares() == 15 && !g.existeLugar("AISLADO"), "15 lugares y se borro el mapa anterior");
    int m = g.rutaMasCorta("ENTRADA", "C-302", camino);
    cout << "     ENTRADA -> C-302: " << m << " m, " << rutaTexto(camino) << endl;
    comprobar(m == 195, "ENTRADA -> C-302 = 195 m");

    return resumen();
}
