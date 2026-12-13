// ============================================================================
//  pruebaEstructuras.cpp
//  Prueba las plantillas ListaDoble y Pila, y las funciones de hash, arbol,
//  QuickSort, ShellSort y busqueda binaria.
//  Compilar: g++ -Iinclude pruebas/pruebaEstructuras.cpp -o pruebaEstructuras
// ============================================================================
#include "estructuras/ListaDoble.h"
#include "estructuras/Pila.h"
#include "algoritmos/Hash.h"
#include "algoritmos/Arbol.h"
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
    comprobar(*lista.buscar([](int x) { return x == 40; }) == 40, "busqueda secuencial encuentra 40");
    comprobar(lista.buscar([](int x) { return x == 45; }) == nullptr, "busqueda secuencial no encuentra 45");
    comprobar(lista.eliminarSi([](int x) { return x > 30; }) == 2 && lista.getCantidad() == 3, "elimina los mayores a 30");

    cout << "--- Pila ---" << endl;
    Pila<string> pila;
    pila.apilar("A"); pila.apilar("B"); pila.apilar("C");
    string s, orden = "";
    while (pila.desapilar(s)) orden += s;
    comprobar(orden == "CBA", "el ultimo en entrar es el primero en salir (LIFO)");
    comprobar(!pila.desapilar(s), "desapilar una pila vacia devuelve false");

    cout << "--- Hash (funciones) ---" << endl;
    int tam = tamanioHash(50);
    string* claves;
    int* valores;
    crearHash(claves, valores, tam);
    for (int i = 0; i < 50; i++) insertarHash(claves, valores, tam, "clave" + to_string(i), i);
    comprobar(tam == 101, "50 datos -> tabla de 101 casillas");
    comprobar(funcionHash("clave7", tam) >= 0 && funcionHash("clave7", tam) < tam, "la funcion hash da una casilla valida");
    comprobar(buscarHash(claves, valores, tam, "clave37") != nullptr && *buscarHash(claves, valores, tam, "clave37") == 37, "encuentra clave37");
    comprobar(buscarHash(claves, valores, tam, "no-existe") == nullptr, "clave inexistente -> nullptr");
    insertarHash(claves, valores, tam, "clave5", 500);
    comprobar(*buscarHash(claves, valores, tam, "clave5") == 500, "insertar clave repetida cambia el valor");
    int guardadas = 0;
    for (int i = 0; i < tam; i++) if (*(claves + i) != "") guardadas++;
    comprobar(guardadas == 50, "siguen 50 claves (no se repitio)");
    liberarHash(claves, valores);

    // Tabla pequena para forzar colisiones: 3 claves en 3 casillas
    crearHash(claves, valores, 3);
    insertarHash(claves, valores, 3, "a", 1);
    insertarHash(claves, valores, 3, "b", 2);
    insertarHash(claves, valores, 3, "c", 3);
    comprobar(*buscarHash(claves, valores, 3, "a") == 1 && *buscarHash(claves, valores, 3, "b") == 2 &&
              *buscarHash(claves, valores, 3, "c") == 3, "con colisiones encuentra todas (sondeo lineal)");
    comprobar(buscarHash(claves, valores, 3, "d") == nullptr, "tabla llena: una clave que no esta -> nullptr");
    liberarHash(claves, valores);

    cout << "--- Ordenamiento ---" << endl;
    int* a = new int[8]{9, 3, 7, 1, 8, 2, 7, 5};
    int* b = new int[8]{9, 3, 7, 1, 8, 2, 7, 5};
    auto menor = [](int x, int y) { return x < y; };
    quickSort(a, 8, menor);
    shellSort(b, 8, menor);
    bool ordenadoA = true, ordenadoB = true;
    for (int i = 1; i < 8; i++) { ordenadoA &= *(a + i - 1) <= *(a + i); ordenadoB &= *(b + i - 1) <= *(b + i); }
    comprobar(ordenadoA, "QuickSort ordena");
    comprobar(ordenadoB, "ShellSort ordena");
    delete[] a;
    delete[] b;

    cout << "--- Busqueda binaria ---" << endl;
    int* datos = new int[7]{420, 420, 420, 540, 660, 660, 1140};   // horas de inicio en minutos
    auto clave = [](int x) { return x; };
    int desde = primeraPosicion(datos, 7, 420, clave);
    int hasta = posicionDespues(datos, 7, 420, clave);
    comprobar(desde == 0 && hasta == 3, "encuentra las 3 clases de las 07:00 (420 min)");
    desde = primeraPosicion(datos, 7, 660, clave);
    hasta = posicionDespues(datos, 7, 660, clave);
    comprobar(desde == 4 && hasta == 6, "encuentra las 2 clases de las 11:00");
    desde = primeraPosicion(datos, 7, 780, clave);
    hasta = posicionDespues(datos, 7, 780, clave);
    comprobar(desde == hasta, "a las 13:00 no hay ninguna (rango vacio)");
    comprobar(binariaRecursiva(datos, 0, 6, 1140, clave) == 6, "binaria recursiva encuentra 1140");
    comprobar(binariaRecursiva(datos, 0, 6, 900, clave) == -1, "binaria recursiva no encuentra 900");

    delete[] datos;
    cout << "--- Arbol binario de busqueda (funciones) ---" << endl;
    // Los datos vienen desordenados (como en la lista); se ordenan y el del
    // medio queda como raiz:
    //            40
    //        20      60
    //      10  30  50  70
    int* desdeLista = new int[7];
    *(desdeLista + 0) = 40; *(desdeLista + 1) = 10; *(desdeLista + 2) = 70; *(desdeLista + 3) = 20;
    *(desdeLista + 4) = 60; *(desdeLista + 5) = 30; *(desdeLista + 6) = 50;
    shellSort(desdeLista, 7, menor);
    NodoArbol<int>* raiz = construirArbol(desdeLista, 0, 6);
    delete[] desdeLista;
    comprobar(raiz != nullptr && raiz->dato == 40, "la raiz es el del medio (40)");
    comprobar(raiz->izquierdo->dato == 20 && raiz->derecho->dato == 60, "menores a la izquierda, mayores a la derecha");
    int buscado = 70;
    auto claveArbol = [&](int x) { return buscado < x ? -1 : (buscado > x ? 1 : 0); };
    comprobar(buscarEnArbol(raiz, claveArbol) != nullptr && buscarEnArbol(raiz, claveArbol)->dato == 70, "encuentra 70");
    buscado = 10;
    comprobar(buscarEnArbol(raiz, claveArbol) != nullptr && buscarEnArbol(raiz, claveArbol)->dato == 10, "encuentra 10");
    buscado = 35;
    comprobar(buscarEnArbol(raiz, claveArbol) == nullptr, "35 no esta");
    liberarArbol(raiz);

    return resumen();
}
