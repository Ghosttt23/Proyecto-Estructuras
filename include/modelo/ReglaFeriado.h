// ============================================================================
//  ReglaFeriado.h
//  QUE ES: la regla de UN feriado nacional, leida de feriados.txt (los
//  nombres y fechas NO estan escritos en el codigo). Con la regla y el anio,
//  CalendarioLaboral calcula el dia exacto del feriado.
//
//  Tipos (primer campo de cada linea del archivo):
//    F;dia;mes;nombre   fecha fija que NO se traslada (1 de enero, Navidad)
//    T;dia;mes;nombre   se TRASLADA con la ley de 2016 (24 de mayo, 10 de agosto)
//    S;dia;mes;nombre   va el dia SIGUIENTE al descanso del feriado de la linea
//                       anterior (Independencia de Cuenca despues de Difuntos)
//    P;dias;nombre      cuenta dias desde el Domingo de Pascua (-2 = Viernes Santo)
// ============================================================================
#ifndef MODELO_REGLA_FERIADO_H
#define MODELO_REGLA_FERIADO_H

#include <string>
using namespace std;

class ReglaFeriado {
private:
    char tipo;          // 'F', 'T', 'S' o 'P'
    int dia;            // 1 a 31 (no se usa en tipo P)
    int mes;            // 1 a 12 (no se usa en tipo P)
    int diasDesdePascua;// solo tipo P
    string nombre;

public:
    // ---- Constructores sobrecargados ----
    ReglaFeriado();
    ReglaFeriado(char tipo, int dia, int mes, string nombre);   // tipos F, T y S
    ReglaFeriado(int diasDesdePascua, string nombre);           // tipo P

    char getTipo() const;
    int getDia() const;
    int getMes() const;
    int getDiasDesdePascua() const;
    string getNombre() const;

    bool esValida() const;   // tipo conocido, fecha posible y nombre valido
};

#endif
