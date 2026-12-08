// ============================================================================
//  Busqueda.h
//  QUE ES: busqueda BINARIA generica (plantilla) sobre un arreglo ORDENADO.
//
//  La binaria mira el elemento del medio y descarta la mitad donde no puede
//  estar lo que busca; asi, en cada paso el problema se reduce a la mitad.
//  Con 1000 datos necesita ~10 comparaciones (la secuencial, hasta 1000).
//
//  Como varios docentes pueden tener clase a la MISMA hora, no basta con
//  encontrar uno: se buscan los dos limites del grupo.
//      primeraPosicion -> primer elemento con clave >= buscada
//      posicionDespues -> primer elemento con clave >  buscada
//  Todo lo que esta entre esos dos indices tiene exactamente la clave buscada.
//
//  "obtenerClave" es una funcion que dice cual es la clave numerica de cada
//  elemento (ej. la hora de inicio de la clase en minutos).
// ============================================================================
#ifndef ALGORITMOS_BUSQUEDA_H
#define ALGORITMOS_BUSQUEDA_H

class Busqueda {
public:
    template <typename T, typename ObtenerClave>
    static int primeraPosicion(const T* arr, int n, int clave, ObtenerClave obtenerClave, int& comparaciones) {
        int izq = 0, der = n;   // se busca en [izq, der)
        while (izq < der) {
            int medio = izq + (der - izq) / 2;
            comparaciones++;
            if (obtenerClave(*(arr + medio)) < clave) izq = medio + 1;   // esta a la derecha
            else der = medio;                                         // esta aqui o a la izquierda
        }
        return izq;
    }

    template <typename T, typename ObtenerClave>
    static int posicionDespues(const T* arr, int n, int clave, ObtenerClave obtenerClave, int& comparaciones) {
        int izq = 0, der = n;
        while (izq < der) {
            int medio = izq + (der - izq) / 2;
            comparaciones++;
            if (obtenerClave(*(arr + medio)) <= clave) izq = medio + 1;
            else der = medio;
        }
        return izq;
    }

    // Version RECURSIVA clasica: devuelve la posicion de algun elemento con esa clave, o -1
    template <typename T, typename ObtenerClave>
    static int binariaRecursiva(const T* arr, int izq, int der, int clave, ObtenerClave obtenerClave) {
        if (izq > der) return -1;                         // caso base: no esta
        int medio = izq + (der - izq) / 2;
        int valor = obtenerClave(*(arr + medio));
        if (valor == clave) return medio;                 // caso base: encontrado
        if (valor < clave) return binariaRecursiva(arr, medio + 1, der, clave, obtenerClave);
        return binariaRecursiva(arr, izq, medio - 1, clave, obtenerClave);
    }
};

#endif
