// ============================================================================
//  Hora.h
//  QUE ES: una hora del dia en formato 24h (07:05, 13:50...).
//  Internamente guarda horas y minutos; para comparar las convierte a
//  minutos totales (07:05 -> 425), que es mas facil.
//  Tiene operadores sobrecargados para sumar/restar minutos y comparar.
// ============================================================================
#ifndef MODELO_HORA_H
#define MODELO_HORA_H

#include <iostream>
#include <string>
using namespace std;

class Hora {
private:
    int horas;     // 0 a 23
    int minutos;   // 0 a 59

public:
    // ---- Constructores sobrecargados ----
    Hora();                  // 00:00
    Hora(int h, int m);      // Hora(7, 5) -> 07:05 (valores invalidos quedan en 0)
    Hora(string texto);      // Hora("07:05")      (texto invalido queda en 00:00)

    // ---- Funciones de clase (static): se usan sin crear un objeto ----
    static bool esValida(string texto);       // true si el texto es HH:MM valido
    static Hora horaActual();                 // hora del reloj de la computadora
    static Hora desdeMinutos(int totales);    // 425 -> 07:05

    // ---- Getters y setters ----
    int getHoras() const;
    int getMinutos() const;
    void setHoras(int h);
    void setMinutos(int m);

    int enMinutos() const;   // 07:05 -> 425
    string texto() const;    // "07:05"

    // ---- Operadores sobrecargados ----
    Hora operator+(int mins) const;   // 08:55 + 10 = 09:05
    Hora operator-(int mins) const;   // 09:00 - 10 = 08:50
    bool operator<(const Hora& otra) const;
    bool operator>(const Hora& otra) const;
    bool operator<=(const Hora& otra) const;
    bool operator>=(const Hora& otra) const;
    bool operator==(const Hora& otra) const;
    bool operator!=(const Hora& otra) const;

    friend ostream& operator<<(ostream& os, const Hora& h);   // cout << hora
};

#endif
