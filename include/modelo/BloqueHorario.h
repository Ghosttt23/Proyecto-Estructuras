// ============================================================================
//  BloqueHorario.h
//  QUE ES: una clase que un docente dicta en uno de los 7 bloques de 2 horas:
//      1) 07-09  2) 09-11  3) 11-13  4) 13-15  5) 15-17  6) 17-19  7) 19-21
//  Guarda el numero de bloque, la materia y el aula.
//  Las horas de inicio y fin NO se guardan: se calculan con el numero,
//  asi nunca pueden quedar incoherentes.
//
//  Tambien aplica la regla de los 10 minutos de tolerancia:
//      entrada: desde el inicio hasta 10 min despues   (07:00 a 07:10)
//      salida : desde 10 min antes del fin hasta el fin (08:50 a 09:00)
// ============================================================================
#ifndef MODELO_BLOQUE_HORARIO_H
#define MODELO_BLOQUE_HORARIO_H

#include "modelo/Hora.h"

class BloqueHorario {
public:
    static const int TOTAL_BLOQUES = 7;
    static const int PRIMERA_HORA = 7;     // el bloque 1 empieza a las 07:00
    static const int DURACION = 120;       // minutos de cada bloque
    static const int TOLERANCIA = 10;      // minutos para marcar entrada / salida

private:
    int numero;       // 1 a 7 (0 = sin bloque)
    string materia;
    string aula;      // siempre en mayusculas (ej. A-204)

public:
    // ---- Constructores sobrecargados ----
    BloqueHorario();
    BloqueHorario(int numero);
    BloqueHorario(int numero, string materia, string aula);

    // ---- Getters ----
    int getNumero() const;
    string getMateria() const;
    string getAula() const;
    Hora getInicio() const;
    Hora getFin() const;

    // ---- Setters (validan; si el dato es invalido no cambian y devuelven false) ----
    bool setNumero(int n);
    bool setMateria(string m);
    bool setAula(string a);

    bool estaCompleto() const;          // tiene bloque, materia y aula validos
    bool permiteEntrada(Hora h) const;  // h esta en la ventana de entrada
    bool permiteSalida(Hora h) const;   // h esta en la ventana de salida

    // ---- Utilidades de clase ----
    static bool esNumeroValido(int n);
    static Hora inicioDe(int n);                // 3 -> 11:00
    static int bloqueQueContiene(Hora h);       // 07:30 -> 1 ; 21:00 -> 0 (fuera de horario)

    // ---- Operadores ----
    bool operator==(const BloqueHorario& otro) const;   // mismo numero de bloque
    bool operator<(const BloqueHorario& otro) const;    // ordena por horario
    friend ostream& operator<<(ostream& os, const BloqueHorario& b);
};

#endif
