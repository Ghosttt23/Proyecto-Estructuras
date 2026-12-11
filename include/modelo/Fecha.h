// ============================================================================
//  Fecha.h
//  QUE ES: una fecha del calendario (dia, mes y anio), por ejemplo 2026-12-14.
//  Sabe que dia de la semana es (formula de Zeller) y tiene operadores
//  sobrecargados para avanzar o retroceder dias:
//     ++f  -> dia siguiente (31 dic 2026 -> 1 ene 2027)
//     --f  -> dia anterior  (1 mar 2028  -> 29 feb 2028, anio bisiesto)
//     f + 3, f - 3, y comparaciones (f1 < f2, f1 == f2...).
//  Para comparar convierte la fecha al numero AAAAMMDD (20261214), que
//  queda en el mismo orden que el calendario.
// ============================================================================
#ifndef MODELO_FECHA_H
#define MODELO_FECHA_H

#include <iostream>
#include <string>
using namespace std;

class Fecha {
private:
    int dia;    // 1 a 31 (segun el mes)
    int mes;    // 1 a 12
    int anio;   // ANIO_MIN a ANIO_MAX

    int enNumero() const;   // 2026-12-14 -> 20261214 (para comparar)

public:
    static const int ANIO_MIN = 1900;
    static const int ANIO_MAX = 2200;

    // ---- Constructores sobrecargados ----
    Fecha();                       // 2000-01-01
    Fecha(int d, int m, int a);    // Fecha(14, 12, 2026); si no existe queda en 2000-01-01
    Fecha(string texto);           // Fecha("2026-12-14"); texto invalido -> 2000-01-01

    // ---- Funciones de clase (static) ----
    static bool esBisiesto(int a);
    static int diasDelMes(int m, int a);
    static bool esValida(int d, int m, int a);
    static bool esValida(string texto);    // "AAAA-MM-DD" con dia, mes y anio reales
    static Fecha hoy();                    // fecha de la computadora
    static string nombreMes(int m);        // 1 -> "Enero" ... 12 -> "Diciembre"

    // ---- Getters y setters (los setters validan y devuelven si se pudo) ----
    int getDia() const;
    int getMes() const;
    int getAnio() const;
    bool setDia(int d);     // debe existir en el mes actual
    bool setMes(int m);     // el dia actual debe existir en ese mes
    bool setAnio(int a);    // cuidado con el 29 de febrero

    // ---- Dia de la semana ----
    int diaDeLaSemana() const;     // 1 = lunes ... 7 = domingo (Zeller)
    string nombreDia() const;      // "Lunes", "Martes", ...
    bool esFinDeSemana() const;    // sabado o domingo
    string texto() const;          // "2026-12-14"
    string textoConDia() const;    // "lunes 2026-12-14"
    Fecha sumarAnios(int n) const; // mismo dia n anios despues (29 feb -> 28 feb si no es bisiesto)

    // ---- Operadores sobrecargados ----
    Fecha& operator++();       // ++f  (pre-incremento: dia siguiente)
    Fecha operator++(int);     // f++  (post-incremento)
    Fecha& operator--();       // --f  (dia anterior)
    Fecha operator--(int);     // f--
    Fecha operator+(int dias) const;   // f + 10 -> 10 dias despues
    Fecha operator-(int dias) const;   // f - 10 -> 10 dias antes
    bool operator==(const Fecha& otra) const;
    bool operator!=(const Fecha& otra) const;
    bool operator<(const Fecha& otra) const;
    bool operator<=(const Fecha& otra) const;
    bool operator>(const Fecha& otra) const;
    bool operator>=(const Fecha& otra) const;

    friend ostream& operator<<(ostream& os, const Fecha& f);   // cout << fecha
};

#endif
