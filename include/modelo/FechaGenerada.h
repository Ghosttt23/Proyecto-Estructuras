// ============================================================================
//  FechaGenerada.h
//  QUE ES: una fecha que se genero a partir de un "dia fijo del mes"
//  (por ejemplo, todos los dias 30). Guarda:
//   - la fecha PROGRAMADA: dia fijo + mes + anio (puede no existir, ej. 30 de febrero)
//   - la fecha REAL: el dia laborable que realmente se usa (siempre hacia adelante)
//   - cuantos dias se corrio y el motivo ("Sabado, Domingo", "feriado: Navidad",
//     "el mes no tiene dia 30")
//  CalendarioLaboral las genera y las guarda en una ListaDoble<FechaGenerada>.
// ============================================================================
#ifndef MODELO_FECHA_GENERADA_H
#define MODELO_FECHA_GENERADA_H

#include "modelo/Fecha.h"

class FechaGenerada {
private:
    int numero;          // 1, 2, 3... en el orden en que se generaron
    int diaFijo;         // dia del mes que se pidio (1 a 31)
    int mesProgramado;   // 1 a 12
    int anioProgramado;
    Fecha fechaReal;     // dia laborable que se usa
    int diasCorridos;    // 0 si la fecha programada ya era laborable
    string motivo;       // "" si no se corrio

public:
    // ---- Constructores sobrecargados ----
    FechaGenerada();
    FechaGenerada(int numero, int diaFijo, int mes, int anio, Fecha real, int corridos, string motivo);

    // ---- Getters y setters ----
    int getNumero() const;
    int getDiaFijo() const;
    int getMesProgramado() const;
    int getAnioProgramado() const;
    Fecha getFechaReal() const;
    int getDiasCorridos() const;
    string getMotivo() const;
    void setNumero(int n);
    void setFechaReal(Fecha f);

    bool existeDiaProgramado() const;   // false para 30 de febrero, 31 de abril...
    bool fueCorrida() const;            // true si la fecha real no es la programada
    string textoProgramado() const;     // "2027-02-30" (aunque ese dia no exista)

    // cout << fecha -> "  2) 2027-02-30 -> lunes 2027-03-01   +1 dia(s)  el mes no tiene dia 30"
    friend ostream& operator<<(ostream& os, const FechaGenerada& f);
};

#endif
