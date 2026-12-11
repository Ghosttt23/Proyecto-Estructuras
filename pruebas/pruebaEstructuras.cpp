// ============================================================================
//  pruebaEstructuras.cpp
//  Prueba las plantillas: ListaDoble, Pila, TablaHash, ArbolBinario,
//  QuickSort, ShellSort y la busqueda binaria.
//  Compilar: g++ -Iinclude pruebas/pruebaEstructuras.cpp -o pruebaEstructuras
// ============================================================================
#include "estructuras/ListaDoble.h"
#include "estructuras/Pila.h"
#include "estructuras/TablaHash.h"
#include "estructuras/ArbolBinario.h"
#include "algoritmos/Ordenamiento.h"
#include "algoritmos/Busqueda.h"
#include "Comprobar.h"

// Comparador para el arbol de enteros: a va antes que b si es menor
struct MenorEntero {
    static bool vaAntes(const int& a, const int& b) { return a < b; }
};

// Recorre el arbol y devuelve los datos separados por espacios
static string inordenTexto(const ArbolBinario<int, MenorEntero>& arbol) {
    string texto = "";
    arbol.inorden([&](const int& x) { texto += to_string(x) + " "; });
    return texto;
}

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
    cout << "--- ArbolBinario (ABB) ---" << endl;
    //            50
    //        30      70
    //      20  40  60  80
    //                    90
    ArbolBinario<int, MenorEntero> arbol;
    comprobar(arbol.estaVacio() && arbol.altura() == 0, "arbol vacio: altura 0");
    int valores = 0;
    int* enOrden = new int[8];   // orden en que se insertan
    *(enOrden + 0) = 50; *(enOrden + 1) = 30; *(enOrden + 2) = 70; *(enOrden + 3) = 20;
    *(enOrden + 4) = 40; *(enOrden + 5) = 60; *(enOrden + 6) = 80; *(enOrden + 7) = 90;
    for (int i = 0; i < 8; i++) if (arbol.insertar(*(enOrden + i))) valores++;
    delete[] enOrden;
    comprobar(valores == 8 && arbol.getCantidad() == 8 && arbol.contarNodosRecursivo() == 8, "inserta 8 y cuenta 8 recursivamente");
    comprobar(!arbol.insertar(40), "no inserta repetidos");
    comprobar(inordenTexto(arbol) == "20 30 40 50 60 70 80 90 ", "inorden sale ordenado");
    string pre = "", post = "", niveles = "";
    arbol.preorden([&](const int& x) { pre += to_string(x) + " "; });
    arbol.postorden([&](const int& x) { post += to_string(x) + " "; });
    arbol.porNiveles([&](const int& x, int nivel) { niveles += to_string(x) + "/" + to_string(nivel) + " "; });
    comprobar(pre == "50 30 20 40 70 60 80 90 ", "preorden: raiz primero");
    comprobar(post == "20 40 30 60 90 80 70 50 ", "postorden: raiz al final");
    comprobar(niveles == "50/0 30/1 70/1 20/2 40/2 60/2 80/2 90/3 ", "por niveles (con cola en arreglo dinamico)");
    comprobar(arbol.altura() == 4 && arbol.contarHojas() == 4, "altura 4 y 4 hojas (20, 40, 60, 90)");
    comprobar(*arbol.buscar(60) == 60 && arbol.getComparaciones() == 3, "busca 60 revisando 3 nodos (50, 70, 60)");
    comprobar(arbol.buscar(65) == nullptr, "65 no esta");

    comprobar(arbol.eliminar(20) && inordenTexto(arbol) == "30 40 50 60 70 80 90 ", "elimina una hoja (20)");
    comprobar(arbol.eliminar(80) && inordenTexto(arbol) == "30 40 50 60 70 90 ", "elimina un nodo con un hijo (80)");
    comprobar(arbol.eliminar(50) && *arbol.getRaiz() == 60, "elimina la raiz con dos hijos: sube el sucesor 60");
    comprobar(inordenTexto(arbol) == "30 40 60 70 90 " && arbol.getCantidad() == 5, "sigue ordenado con 5 nodos");
    comprobar(!arbol.eliminar(50), "no elimina lo que no esta");
    int coinciden = 0;
    arbol.buscarTodos([](const int& x) { return 35 < x ? -1 : (35 > x ? 1 : 0); }, [&](const int&) { coinciden++; });
    comprobar(coinciden == 0, "buscarTodos(35) no encuentra nada");
    arbol.vaciar();
    comprobar(arbol.estaVacio() && arbol.getCantidad() == 0, "vaciar libera todo");

    return resumen();
}
