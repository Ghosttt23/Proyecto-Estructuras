// ============================================================================
//  pruebaEstructuras.cpp
//  Prueba las plantillas: ListaDoble, Pila, TablaHash, QuickSort, ShellSort
//  y la busqueda binaria.
//  Compilar: g++ -Iinclude pruebas/pruebaEstructuras.cpp -o pruebaEstructuras
// ============================================================================
#include "estructuras/ListaDoble.h"
#include "estructuras/Pila.h"
#include "estructuras/TablaHash.h"
#include "algoritmos/Ordenamiento.h"
#include "algoritmos/Busqueda.h"
#include "Comprobar.h"

int main() {
    cout << "--- ListaDoble ---" << endl;
    ListaDoble<int> lista;
    for (int i = 1; i <= 5; i++) lista.insertarFinal(i * 10);
    comprobar(lista.getCantidad() == 5 && lista.contarRecursivo() == 5, "inserta 5 y cuenta recursivamente 5");
    string adelante = "", atras = "";
    lista.recorrerAdelante([&](int x) { adelante += to_string(x) + " "; });
    lista.recorrerAtras([&](int x) { atras += to_string(x) + " "; });
    comprobar(adelante == "10 20 30 40 50 " && atras == "50 40 30 20 10 ", "recorre en los dos sentidos");
    int comps = 0;
    comprobar(*lista.buscar([](int x) { return x == 40; }, &comps) == 40 && comps == 4, "busqueda secuencial (4 comparaciones)");
    comprobar(lista.eliminarSi([](int x) { return x > 30; }) == 2 && lista.getCantidad() == 3, "elimina los mayores a 30");

    cout << "--- Pila ---" << endl;
    Pila<string> pila;
    pila.apilar("A"); pila.apilar("B"); pila.apilar("C");
    string s, orden = "";
    while (pila.desapilar(s)) orden += s;
    comprobar(orden == "CBA", "el ultimo en entrar es el primero en salir (LIFO)");
    comprobar(!pila.desapilar(s), "desapilar una pila vacia devuelve false");

    cout << "--- TablaHash ---" << endl;
    TablaHash<int> tabla(3);
    for (int i = 0; i < 50; i++) tabla.insertar("clave" + to_string(i), i);
    comprobar(tabla.getCantidad() == 50, "guarda 50 claves");
    comprobar(tabla.getCapacidad() > 3, "se agrando sola (rehash)");
    comprobar(tabla.factorCarga() <= 0.75, "factor de carga <= 0.75");
    comprobar(tabla.buscar("clave37") != nullptr && *tabla.buscar("clave37") == 37, "encuentra clave37");
    comprobar(tabla.buscar("no-existe") == nullptr, "clave inexistente -> nullptr");
    comprobar(!tabla.insertar("clave5", 500) && *tabla.buscar("clave5") == 500, "insertar clave repetida reemplaza el valor");
    comprobar(tabla.eliminar("clave5") && !tabla.contiene("clave5") && tabla.getCantidad() == 49, "elimina una clave");

    cout << "--- Ordenamiento ---" << endl;
    int* a = new int[8]{9, 3, 7, 1, 8, 2, 7, 5};
    int* b = new int[8]{9, 3, 7, 1, 8, 2, 7, 5};
    auto menor = [](int x, int y) { return x < y; };
    Ordenamiento::quickSort(a, 8, menor);
    Ordenamiento::shellSort(b, 8, menor);
    bool ordenadoA = true, ordenadoB = true;
    for (int i = 1; i < 8; i++) { ordenadoA &= *(a + i - 1) <= *(a + i); ordenadoB &= *(b + i - 1) <= *(b + i); }
    comprobar(ordenadoA, "QuickSort ordena");
    comprobar(ordenadoB, "ShellSort ordena");
    delete[] a;
    delete[] b;

    cout << "--- Busqueda binaria ---" << endl;
    int* datos = new int[7]{420, 420, 420, 540, 660, 660, 1140};   // horas de inicio en minutos
    auto clave = [](int x) { return x; };
    int c = 0;
    int desde = Busqueda::primeraPosicion(datos, 7, 420, clave, c);
    int hasta = Busqueda::posicionDespues(datos, 7, 420, clave, c);
    comprobar(desde == 0 && hasta == 3, "encuentra las 3 clases de las 07:00 (420 min)");
    desde = Busqueda::primeraPosicion(datos, 7, 660, clave, c);
    hasta = Busqueda::posicionDespues(datos, 7, 660, clave, c);
    comprobar(desde == 4 && hasta == 6, "encuentra las 2 clases de las 11:00");
    desde = Busqueda::primeraPosicion(datos, 7, 780, clave, c);
    hasta = Busqueda::posicionDespues(datos, 7, 780, clave, c);
    comprobar(desde == hasta, "a las 13:00 no hay ninguna (rango vacio)");
    comprobar(Busqueda::binariaRecursiva(datos, 0, 6, 1140, clave) == 6, "binaria recursiva encuentra 1140");
    comprobar(Busqueda::binariaRecursiva(datos, 0, 6, 900, clave) == -1, "binaria recursiva no encuentra 900");

    delete[] datos;
    return resumen();
}
