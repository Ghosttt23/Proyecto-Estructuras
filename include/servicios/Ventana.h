// ============================================================================
//  Ventana.h
//  QUE ES: abre una VENTANA propia del programa (fuera de la consola) y dibuja
//  en ella el grafo, solo o con su matriz de adyacencia.
//  Usa lo que ya trae Windows (windows.h y GDI), no hay que instalar nada.
//
//  SE REDIMENSIONA: cada vez que la ventana cambia de tamanio, Windows pide
//  dibujar de nuevo y las posiciones se calculan con el ancho y alto actuales.
//
//  El programa espera hasta que se cierre la ventana (con la X o con Esc) y
//  luego sigue en el menu.
//
//  DONDE SE USA: grafo de NRCs, mapa del campus y horario semanal.
// ============================================================================
#ifndef SERVICIOS_VENTANA_H
#define SERVICIOS_VENTANA_H

#include <string>
#include "estructuras/ListaDoble.h"
#include "modelo/Camino.h"
#include "modelo/BloqueHorario.h"
using namespace std;

class Ventana {
public:
    // Devuelve false si no se pudo abrir la ventana.
    // "marcados" son los pasillos que se pintan de rojo.
    // Si conMatriz es true, al lado del grafo va la matriz de adyacencia.
    // unidadPeso: "m" escribe los metros de cada arista; "" no escribe pesos.
    static bool mostrarGrafo(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos,
                             const ListaDoble<Camino>& marcados, string referencia, string titulo, bool conMatriz,
                             string unidadPeso);

    // Horario semanal: columnas de lunes a viernes, filas por hora, y cada
    // clase pintada como un bloque de color (cada materia con su color).
    // Si dos clases caen en el mismo dia y franja, el bloque se parte en dos.
    static bool mostrarHorario(const ListaDoble<BloqueHorario>& bloques, string titulo);
};

#endif
