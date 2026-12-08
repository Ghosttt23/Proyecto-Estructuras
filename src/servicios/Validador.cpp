// ============================================================================
//  Validador.cpp
//  Implementacion de todas las validaciones y de la lectura segura del teclado.
// ============================================================================
#include "servicios/Validador.h"
#include <cstdlib>   // exit
#include <ctime>     // time, localtime

// ---------------------------- Auxiliares ----------------------------

bool Validador::esDigito(char c) { return c >= '0' && c <= '9'; }

// Los caracteres con tilde o la enie tienen codigo mayor a 127 (por eso el >= 128)
bool Validador::esLetra(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (unsigned char)c >= 128;
}

// Bisiesto: divisible para 4, menos los divisibles para 100 que no lo son para 400
bool Validador::esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
}

int Validador::diasDelMes(int mes, int anio) {
    if (mes == 2) return esBisiesto(anio) ? 29 : 28;
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11) return 30;
    return 31;
}

string Validador::recortar(string texto) {
    size_t ini = texto.find_first_not_of(" \t");
    if (ini == string::npos) return "";
    size_t fin = texto.find_last_not_of(" \t");
    return texto.substr(ini, fin - ini + 1);
}

string Validador::aMayusculas(string texto) {
    for (char& c : texto)
        if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
    return texto;
}

// ---------------------------- Revisar textos ----------------------------

// Cedula ecuatoriana:
//  1) 10 digitos   2) provincia 01-24 o 30   3) tercer digito menor a 6
//  4) digito verificador (modulo 10): los 9 primeros por 2,1,2,1...; si pasa de 9 se resta 9
bool Validador::esCedula(string ced) {
    if (ced.length() != 10) return false;
    for (char c : ced)
        if (!esDigito(c)) return false;

    int provincia = (ced.at(0) - '0') * 10 + (ced.at(1) - '0');
    if (!((provincia >= 1 && provincia <= 24) || provincia == 30)) return false;
    if (ced.at(2) - '0' >= 6) return false;

    int suma = 0;
    for (int i = 0; i < 9; i++) {
        int producto = (ced.at(i) - '0') * (i % 2 == 0 ? 2 : 1);
        if (producto > 9) producto -= 9;
        suma += producto;
    }
    int verificador = (10 - suma % 10) % 10;
    return verificador == ced.at(9) - '0';
}

// Solo letras y espacios; sin espacios al inicio/fin ni dos seguidos. Ej: "Juan Carlos"
bool Validador::esNombre(string nom) {
    if (nom.length() < 2 || nom.length() > 40) return false;
    if (nom.front() == ' ' || nom.back() == ' ') return false;
    for (size_t i = 0; i < nom.length(); i++) {
        if (nom.at(i) == ' ') {
            if (nom.at(i - 1) == ' ') return false;
        } else if (!esLetra(nom.at(i))) {
            return false;
        }
    }
    return true;
}

// Como el nombre pero acepta numeros ("Calculo 2"); debe tener al menos una letra
bool Validador::esMateria(string mat) {
    if (mat.length() < 2 || mat.length() > 40) return false;
    if (mat.front() == ' ' || mat.back() == ' ') return false;
    bool tieneLetra = false;
    for (size_t i = 0; i < mat.length(); i++) {
        char c = mat.at(i);
        if (c == ' ') {
            if (mat.at(i - 1) == ' ') return false;
        } else if (esLetra(c)) {
            tieneLetra = true;
        } else if (!esDigito(c)) {
            return false;
        }
    }
    return tieneLetra;
}

// Codigo de aula: letras, numeros y guiones (sin guion al inicio/fin ni "--"),
// con al menos un numero. "A-204", "LAB3" si; "AULA", "A 204", "-A1" no.
bool Validador::esAula(string aula) {
    if (aula.length() < 2 || aula.length() > 10) return false;
    if (aula.front() == '-' || aula.back() == '-') return false;
    bool tieneNumero = false;
    for (size_t i = 0; i < aula.length(); i++) {
        char c = aula.at(i);
        if (esDigito(c)) tieneNumero = true;
        else if (c == '-') { if (aula.at(i - 1) == '-') return false; }
        else if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) return false;
    }
    return tieneNumero;
}

// Lugar del campus: como un aula, pero no necesita numero (ENTRADA, BIBLIOTECA)
bool Validador::esLugar(string lugar) {
    if (lugar.length() < 2 || lugar.length() > 15) return false;
    if (lugar.front() == '-' || lugar.back() == '-') return false;
    for (size_t i = 0; i < lugar.length(); i++) {
        char c = lugar.at(i);
        if (c == '-') { if (lugar.at(i - 1) == '-') return false; }
        else if (!esDigito(c) && !((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) return false;
    }
    return true;
}

// AAAA-MM-DD con anio 2000-2100, mes 1-12 y dia segun el mes. "2026-02-30" no es valida.
bool Validador::esFecha(string fecha) {
    if (fecha.length() != 10 || fecha.at(4) != '-' || fecha.at(7) != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!esDigito(fecha.at(i))) return false;
    }
    int anio = stoi(fecha.substr(0, 4));
    int mes  = stoi(fecha.substr(5, 2));
    int dia  = stoi(fecha.substr(8, 2));
    if (anio < 2000 || anio > 2100) return false;
    if (mes < 1 || mes > 12) return false;
    return dia >= 1 && dia <= diasDelMes(mes, anio);
}

// Como el formato es AAAA-MM-DD, comparar los textos equivale a comparar las fechas
bool Validador::esFechaNoFutura(string fecha) {
    return esFecha(fecha) && fecha <= fechaHoy();
}

// Formula de Zeller (enero y febrero cuentan como meses 13 y 14 del anio anterior).
// Zeller da 0 = sabado ... 6 = viernes; se convierte a 1 = lunes ... 7 = domingo.
int Validador::diaDeLaSemana(string fecha) {
    if (!esFecha(fecha)) return 0;
    int anio = stoi(fecha.substr(0, 4));
    int mes  = stoi(fecha.substr(5, 2));
    int dia  = stoi(fecha.substr(8, 2));
    if (mes < 3) { mes += 12; anio -= 1; }
    int K = anio % 100, J = anio / 100;
    int h = (dia + 13 * (mes + 1) / 5 + K + K / 4 + J / 4 + 5 * J) % 7;
    return ((h + 5) % 7) + 1;
}

string Validador::nombreDia(string fecha) {
    switch (diaDeLaSemana(fecha)) {
        case 1: return "Lunes";
        case 2: return "Martes";
        case 3: return "Miercoles";
        case 4: return "Jueves";
        case 5: return "Viernes";
        case 6: return "Sabado";
        case 7: return "Domingo";
        default: return "";   // fecha invalida
    }
}

bool Validador::esDiaLaborable(string fecha) {
    int d = diaDeLaSemana(fecha);
    return d >= 1 && d <= 5;
}

// tm_year cuenta desde 1900 y tm_mon va de 0 a 11
string Validador::fechaHoy() {
    time_t ahora = time(nullptr);
    tm* t = localtime(&ahora);
    int mes = t->tm_mon + 1, dia = t->tm_mday;
    return to_string(t->tm_year + 1900) + "-" + (mes < 10 ? "0" : "") + to_string(mes) +
           "-" + (dia < 10 ? "0" : "") + to_string(dia);
}

bool Validador::esHora(string hora) { return Hora::esValida(hora); }

// Maximo 9 digitos para que stoi nunca se desborde
bool Validador::esEntero(string texto) {
    if (texto.empty() || texto.length() > 9) return false;
    for (char c : texto)
        if (!esDigito(c)) return false;
    return true;
}

bool Validador::esEnteroEnRango(string texto, int min, int max) {
    if (!esEntero(texto)) return false;
    int n = stoi(texto);
    return n >= min && n <= max;
}

// ---------------------------- Leer del teclado ----------------------------

// Lee la linea completa. Si se acaba la entrada (Ctrl+Z / fin de archivo) cierra el programa.
string Validador::leerTexto(string mensaje) {
    cout << mensaje;
    string linea;
    if (!getline(cin, linea)) {
        cout << endl << "Entrada finalizada." << endl;
        exit(0);
    }
    if (!linea.empty() && linea.back() == '\r') linea.pop_back();   // fin de linea de Windows
    return recortar(linea);
}

string Validador::leerCedula(string mensaje) {
    string ced = leerTexto(mensaje);
    while (!esCedula(ced)) {
        cout << "   [!] Cedula invalida: 10 digitos de una cedula ecuatoriana real." << endl;
        ced = leerTexto(mensaje);
    }
    return ced;
}

string Validador::leerNombre(string mensaje) {
    string nom = leerTexto(mensaje);
    while (!esNombre(nom)) {
        cout << "   [!] Solo letras y espacios simples (2 a 40 caracteres)." << endl;
        nom = leerTexto(mensaje);
    }
    return nom;
}

string Validador::leerMateria(string mensaje) {
    string mat = leerTexto(mensaje);
    while (!esMateria(mat)) {
        cout << "   [!] Materia invalida: letras, numeros y espacios (2 a 40 caracteres)." << endl;
        mat = leerTexto(mensaje);
    }
    return mat;
}

string Validador::leerAula(string mensaje) {
    string aula = leerTexto(mensaje);
    while (!esAula(aula)) {
        cout << "   [!] Aula invalida: letras, numeros y guion, con al menos un numero (ej. A-204)." << endl;
        aula = leerTexto(mensaje);
    }
    return aMayusculas(aula);
}

string Validador::leerLugar(string mensaje) {
    string lugar = leerTexto(mensaje);
    while (!esLugar(lugar)) {
        cout << "   [!] Lugar invalido: letras, numeros y guion, 2 a 15 caracteres (ej. ENTRADA, A-204)." << endl;
        lugar = leerTexto(mensaje);
    }
    return aMayusculas(lugar);
}

// Enter vacio = todas las fechas. Si escribe una, debe ser valida y no futura.
string Validador::leerFechaOpcional(string mensaje) {
    string fecha = leerTexto(mensaje);
    while (fecha != "" && !esFechaNoFutura(fecha)) {
        if (!esFecha(fecha)) cout << "   [!] Use el formato AAAA-MM-DD (ej. 2026-12-07)." << endl;
        else cout << "   [!] La fecha no puede ser posterior a hoy (" << fechaHoy() << ")." << endl;
        fecha = leerTexto(mensaje);
    }
    return fecha;
}

Hora Validador::leerHora(string mensaje) {
    string texto = leerTexto(mensaje);
    while (!esHora(texto)) {
        cout << "   [!] Hora invalida: formato HH:MM de 24 horas (ej. 07:05)." << endl;
        texto = leerTexto(mensaje);
    }
    return Hora(texto);
}

Hora Validador::leerHoraOActual(string mensaje) {
    string texto = leerTexto(mensaje);
    while (texto != "" && !esHora(texto)) {
        cout << "   [!] Hora invalida: HH:MM de 24 horas, o Enter para la hora actual." << endl;
        texto = leerTexto(mensaje);
    }
    if (texto == "") {
        Hora h = Hora::horaActual();
        cout << "   Hora actual: " << h << endl;
        return h;
    }
    return Hora(texto);
}

int Validador::leerEntero(string mensaje, int min, int max) {
    string texto = leerTexto(mensaje);
    while (!esEnteroEnRango(texto, min, max)) {
        cout << "   [!] Ingrese un numero entero entre " << min << " y " << max << "." << endl;
        texto = leerTexto(mensaje);
    }
    return stoi(texto);
}

bool Validador::leerSiNo(string mensaje) {
    string r = aMayusculas(leerTexto(mensaje));
    while (r != "S" && r != "N") {
        cout << "   [!] Responda S (si) o N (no)." << endl;
        r = aMayusculas(leerTexto(mensaje));
    }
    return r == "S";
}
