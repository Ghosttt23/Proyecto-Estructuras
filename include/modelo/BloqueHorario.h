// ============================================================================
//  BloqueHorario.h
//  QUE ES: un cuadrito del horario semanal: una clase un dia en una franja.
//  Un NRC de LMV da 3 bloques (lunes, miercoles y viernes); uno de MJ da 2.
//  El gestor arma la lista de bloques y la consola / la ventana la dibujan.
//   - diaSemana: 1 = lunes ... 5 = viernes
//   - franja   : 1 a 7 (la fila del horario)
//   - titulo   : nombre de la materia ("ESTADISTICA")
//   - detalle  : "NRC 0001" o "NRC 0001 Prof 0002"
//   - color    : numero de color de la materia (la misma materia, el mismo color)
// ============================================================================
#ifndef MODELO_BLOQUE_HORARIO_H
#define MODELO_BLOQUE_HORARIO_H

#include "modelo/Franja.h"

struct BloqueHorario {
    int diaSemana;
    Franja franja;
    string titulo;
    string detalle;
    int color;

    BloqueHorario() {
        diaSemana = 0;
        franja = SIN_FRANJA;
        titulo = "";
        detalle = "";
        color = 0;
    }

    BloqueHorario(int dia, Franja f, string tit, string det, int col) {
        diaSemana = dia;
        franja = f;
        titulo = tit;
        detalle = det;
        color = col;
    }
};

#endif
