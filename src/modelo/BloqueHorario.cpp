// ============================================================================
//  BloqueHorario.cpp
//  Implementacion de BloqueHorario: calcula horas del bloque y valida
//  las ventanas de entrada y salida.
// ============================================================================
#include "modelo/BloqueHorario.h"
#include "servicios/Validador.h"

// ---------------------------- Constructores ----------------------------

BloqueHorario::BloqueHorario() {
    numero = 0;
    materia = "";
    aula = "";
}

BloqueHorario::BloqueHorario(int n) {
    numero = 0;
    materia = "";
    aula = "";

    setNumero(n);
}

BloqueHorario::BloqueHorario(int n, string m, string a) {
    numero = 0;
    materia = "";
    aula = "";

    setNumero(n);
    setMateria(m);
    setAula(a);
}

// ---------------------------- Getters ----------------------------

int BloqueHorario::getNumero() const     { return numero; }
string BloqueHorario::getMateria() const { return materia; }
string BloqueHorario::getAula() const    { return aula; }
Hora BloqueHorario::getInicio() const    { return inicioDe(numero); }
Hora BloqueHorario::getFin() const       { return inicioDe(numero) + DURACION; }

// ---------------------------- Setters ----------------------------

bool BloqueHorario::setNumero(int n) {
    if (!esNumeroValido(n)) return false;
    numero = n;
    return true;
}

bool BloqueHorario::setMateria(string m) {
    if (!Validador::esMateria(m)) return false;
    materia = m;
    return true;
}

// El aula se guarda en mayusculas: "a-204" y "A-204" son la misma
bool BloqueHorario::setAula(string a) {
    if (!Validador::esAula(a)) return false;
    aula = Validador::aMayusculas(a);
    return true;
}

// ---------------------------- Reglas ----------------------------

bool BloqueHorario::estaCompleto() const {
    return numero != 0 && materia != "" && aula != "";
}

bool BloqueHorario::permiteEntrada(Hora h) const {
    if (numero == 0) return false;
    Hora inicio = getInicio();
    return h >= inicio && h <= inicio + TOLERANCIA;
}

bool BloqueHorario::permiteSalida(Hora h) const {
    if (numero == 0) return false;
    Hora fin = getFin();
    return h >= fin - TOLERANCIA && h <= fin;
}

// ---------------------------- Utilidades static ----------------------------

bool BloqueHorario::esNumeroValido(int n) {
    return n >= 1 && n <= TOTAL_BLOQUES;
}

// Bloque 1 -> 07:00, cada bloque siguiente empieza 2 horas despues
Hora BloqueHorario::inicioDe(int n) {
    if (!esNumeroValido(n)) return Hora(0, 0);
    return Hora(PRIMERA_HORA + (n - 1) * 2, 0);
}

// Dice en que bloque cae una hora. Ej: 07:00 y 08:59 -> 1 ; 09:00 -> 2.
// Antes de 07:00 o desde 21:00 devuelve 0 (no hay clases).
int BloqueHorario::bloqueQueContiene(Hora h) {
    int desdeInicio = h.enMinutos() - PRIMERA_HORA * 60;
    if (desdeInicio < 0) return 0;
    int bloque = desdeInicio / DURACION + 1;
    return esNumeroValido(bloque) ? bloque : 0;
}

// ---------------------------- Operadores ----------------------------

bool BloqueHorario::operator==(const BloqueHorario& otro) const { return numero == otro.numero; }
bool BloqueHorario::operator<(const BloqueHorario& otro) const  { return numero < otro.numero; }

// Imprime: Bloque 1 (07:00 - 09:00) Estructura de Datos | Aula A-204
ostream& operator<<(ostream& os, const BloqueHorario& b) {
    if (b.numero == 0) return os << "Sin bloque";
    os << "Bloque " << b.numero << " (" << b.getInicio() << " - " << b.getFin() << ")";
    if (b.materia != "") os << " " << b.materia;
    if (b.aula != "") os << " | Aula " << b.aula;
    return os;
}
