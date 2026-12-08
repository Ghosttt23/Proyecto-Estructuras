// ============================================================================
//  Comprobar.h
//  QUE ES: una ayuda minima para las pruebas. comprobar(condicion, "texto")
//  imprime [OK] o [FALLA] y cuenta cuantas fallaron.
// ============================================================================
#ifndef PRUEBAS_COMPROBAR_H
#define PRUEBAS_COMPROBAR_H

#include <iostream>
#include <string>
using namespace std;

static int pruebasFallidas = 0;

static void comprobar(bool condicion, string descripcion) {
    cout << (condicion ? "  [OK]    " : "  [FALLA] ") << descripcion << endl;
    if (!condicion) pruebasFallidas++;
}

// Imprime el resumen y devuelve el codigo de salida del programa de prueba
static int resumen() {
    cout << endl << (pruebasFallidas == 0 ? "Todas las pruebas pasaron." :
                     to_string(pruebasFallidas) + " prueba(s) fallaron.") << endl;
    return pruebasFallidas == 0 ? 0 : 1;
}

#endif
