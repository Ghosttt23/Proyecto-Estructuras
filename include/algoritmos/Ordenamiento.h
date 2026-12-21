// ============================================================================
//  Ordenamiento.h
//  QUE ES: funciones de ordenamiento GENERICAS (plantillas) para arreglos.
//  Reciben un "comparador": una funcion que dice si a va antes que b.
//
//   - quickSort  (recursivo, divide y venceras). Promedio O(n log n).
//     Se usa antes de la busqueda binaria: la binaria SOLO funciona
//     si el arreglo esta ordenado.
//   - shellSort  (insercion con saltos que se van achicando). Se usa para
//     listar profesores por apellido, NRCs por asignatura y para armar el arbol.
// ============================================================================
#ifndef ALGORITMOS_ORDENAMIENTO_H
#define ALGORITMOS_ORDENAMIENTO_H

template <typename T>
void intercambiar(T& a, T& b) {
    T aux = a;
    a = b;
    b = aux;
}

// QuickSort sobre el tramo [izq, der]
template <typename T, typename Comparador>
void quickSortRec(T* arr, int izq, int der, Comparador vaAntes) {
    int i = izq, j = der;
    T pivote = *(arr + (izq + der) / 2);   // el elemento del medio es el pivote

    // Particion: los menores al pivote pasan a la izquierda y los mayores a la derecha
    while (i <= j) {
        while (vaAntes(*(arr + i), pivote)) i++;
        while (vaAntes(pivote, *(arr + j))) j--;
        if (i <= j) {
            intercambiar(*(arr + i), *(arr + j));
            i++;
            j--;
        }
    }
    // Se ordena cada mitad con la misma funcion (recursividad)
    if (izq < j) quickSortRec(arr, izq, j, vaAntes);
    if (i < der) quickSortRec(arr, i, der, vaAntes);
}

template <typename T, typename Comparador>
void quickSort(T* arr, int n, Comparador vaAntes) {
    if (n > 1) quickSortRec(arr, 0, n - 1, vaAntes);
}

// ShellSort: compara elementos separados por "salto" y lo va reduciendo a la mitad.
// Cuando el salto llega a 1 es una insercion normal, pero el arreglo ya esta casi ordenado.
template <typename T, typename Comparador>
void shellSort(T* arr, int n, Comparador vaAntes) {
    for (int salto = n / 2; salto > 0; salto /= 2) {
        for (int i = salto; i < n; i++) {
            T actual = *(arr + i);
            int j = i;
            while (j >= salto && vaAntes(actual, *(arr + j - salto))) {
                *(arr + j) = *(arr + j - salto);
                j -= salto;
            }
            *(arr + j) = actual;
        }
    }
}

#endif
