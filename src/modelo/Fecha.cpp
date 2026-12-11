// ============================================================================
//  Fecha.cpp
//  Implementacion de la clase Fecha: validar, saber el dia de la semana,
//  avanzar / retroceder dias y comparar fechas.
// ============================================================================
#include "modelo/Fecha.h"
#include <ctime>   // time y localtime: leer la fecha de la computadora

// ---------------------------- Constructores ----------------------------

Fecha::Fecha() {
    dia = 1;
    mes = 1;
    anio = 2000;
}

// Si la fecha no existe (ej. 30 de febrero) se queda con la fecha por defecto
Fecha::Fecha(int d, int m, int a) {
    dia = 1;
    mes = 1;
    anio = 2000;

    if (esValida(d, m, a)) {
        dia = d;
        mes = m;
        anio = a;
    }
}

// Separa "AAAA-MM-DD". stoi convierte el texto de cada parte en numero.
Fecha::Fecha(string texto) {
    dia = 1;
    mes = 1;
    anio = 2000;

    if (esValida(texto)) {
        anio = stoi(texto.substr(0, 4));
        mes  = stoi(texto.substr(5, 2));
        dia  = stoi(texto.substr(8, 2));
    }
}

// ---------------------------- Funciones static ----------------------------

// Bisiesto: divisible para 4, menos los divisibles para 100 que no lo son para 400
bool Fecha::esBisiesto(int a) {
    return (a % 4 == 0 && a % 100 != 0) || a % 400 == 0;
}

int Fecha::diasDelMes(int m, int a) {
    if (m == 2) return esBisiesto(a) ? 29 : 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

bool Fecha::esValida(int d, int m, int a) {
    if (a < ANIO_MIN || a > ANIO_MAX) return false;
    if (m < 1 || m > 12) return false;
    return d >= 1 && d <= diasDelMes(m, a);
}

// Exactamente 10 caracteres: 4 digitos, guion, 2 digitos, guion, 2 digitos
bool Fecha::esValida(string texto) {
    if (texto.length() != 10 || texto.at(4) != '-' || texto.at(7) != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (texto.at(i) < '0' || texto.at(i) > '9') return false;
    }
    return esValida(stoi(texto.substr(8, 2)), stoi(texto.substr(5, 2)), stoi(texto.substr(0, 4)));
}

// tm_year cuenta desde 1900 y tm_mon va de 0 a 11
Fecha Fecha::hoy() {
    time_t ahora = time(nullptr);
    tm* t = localtime(&ahora);
    return Fecha(t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
}

string Fecha::nombreMes(int m) {
    switch (m) {
        case 1: return "Enero";       case 2: return "Febrero";
        case 3: return "Marzo";       case 4: return "Abril";
        case 5: return "Mayo";        case 6: return "Junio";
        case 7: return "Julio";       case 8: return "Agosto";
        case 9: return "Septiembre";  case 10: return "Octubre";
        case 11: return "Noviembre";  case 12: return "Diciembre";
        default: return "";
    }
}

// ---------------------------- Getters y setters ----------------------------

int Fecha::getDia() const  { return dia; }
int Fecha::getMes() const  { return mes; }
int Fecha::getAnio() const { return anio; }

bool Fecha::setDia(int d) {
    if (!esValida(d, mes, anio)) return false;
    dia = d;
    return true;
}

bool Fecha::setMes(int m) {
    if (!esValida(dia, m, anio)) return false;
    mes = m;
    return true;
}

bool Fecha::setAnio(int a) {
    if (!esValida(dia, mes, a)) return false;   // 29 feb 2028 -> 2027 no se puede
    anio = a;
    return true;
}

// ---------------------------- Dia de la semana ----------------------------

// Formula de Zeller (enero y febrero cuentan como meses 13 y 14 del anio anterior).
// Zeller da 0 = sabado ... 6 = viernes; se convierte a 1 = lunes ... 7 = domingo.
int Fecha::diaDeLaSemana() const {
    int m = mes, a = anio;
    if (m < 3) { m += 12; a -= 1; }
    int K = a % 100, J = a / 100;
    int h = (dia + 13 * (m + 1) / 5 + K + K / 4 + J / 4 + 5 * J) % 7;
    return ((h + 5) % 7) + 1;
}

string Fecha::nombreDia() const {
    switch (diaDeLaSemana()) {
        case 1: return "Lunes";
        case 2: return "Martes";
        case 3: return "Miercoles";
        case 4: return "Jueves";
        case 5: return "Viernes";
        case 6: return "Sabado";
        default: return "Domingo";
    }
}

bool Fecha::esFinDeSemana() const { return diaDeLaSemana() >= 6; }

string Fecha::texto() const {
    return to_string(anio) + "-" + (mes < 10 ? "0" : "") + to_string(mes) +
           "-" + (dia < 10 ? "0" : "") + to_string(dia);
}

// "Lunes" -> "lunes 2026-12-14" (la primera letra se pasa a minuscula)
string Fecha::textoConDia() const {
    string nombre = nombreDia();
    nombre.at(0) = nombre.at(0) - 'A' + 'a';
    return nombre + " " + texto();
}

// Si la fecha es 29 de febrero y el anio nuevo no es bisiesto, queda en 28 de febrero
Fecha Fecha::sumarAnios(int n) const {
    int a = anio + n;
    int d = dia;
    if (d > diasDelMes(mes, a)) d = diasDelMes(mes, a);
    return Fecha(d, mes, a);
}

int Fecha::enNumero() const { return anio * 10000 + mes * 100 + dia; }

// ---------------------------- Operadores ----------------------------

// Dia siguiente: si se pasa del ultimo dia del mes va al 1 del mes siguiente,
// y si se pasa de diciembre va al 1 de enero del anio siguiente.
Fecha& Fecha::operator++() {
    dia++;
    if (dia > diasDelMes(mes, anio)) {
        dia = 1;
        mes++;
        if (mes > 12) {
            mes = 1;
            anio++;
        }
    }
    return *this;
}

// Post-incremento: devuelve la fecha como estaba y luego avanza
Fecha Fecha::operator++(int) {
    Fecha copia = *this;
    ++(*this);
    return copia;
}

// Dia anterior: del 1 se pasa al ultimo dia del mes anterior (o al 31 de diciembre)
Fecha& Fecha::operator--() {
    dia--;
    if (dia < 1) {
        mes--;
        if (mes < 1) {
            mes = 12;
            anio--;
        }
        dia = diasDelMes(mes, anio);
    }
    return *this;
}

Fecha Fecha::operator--(int) {
    Fecha copia = *this;
    --(*this);
    return copia;
}

// Se reutilizan ++ y -- dia por dia (los dias negativos van hacia atras)
Fecha Fecha::operator+(int dias) const {
    Fecha resultado = *this;
    for (int i = 0; i < dias; i++) ++resultado;
    for (int i = 0; i > dias; i--) --resultado;
    return resultado;
}

Fecha Fecha::operator-(int dias) const { return *this + (-dias); }

bool Fecha::operator==(const Fecha& o) const { return enNumero() == o.enNumero(); }
bool Fecha::operator!=(const Fecha& o) const { return enNumero() != o.enNumero(); }
bool Fecha::operator<(const Fecha& o) const  { return enNumero() <  o.enNumero(); }
bool Fecha::operator<=(const Fecha& o) const { return enNumero() <= o.enNumero(); }
bool Fecha::operator>(const Fecha& o) const  { return enNumero() >  o.enNumero(); }
bool Fecha::operator>=(const Fecha& o) const { return enNumero() >= o.enNumero(); }

ostream& operator<<(ostream& os, const Fecha& f) {
    os << f.texto();
    return os;
}
