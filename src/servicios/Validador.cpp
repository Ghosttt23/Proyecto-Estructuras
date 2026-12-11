// ============================================================================
//  Validador.cpp
//  Implementacion de todas las validaciones y de la lectura segura del teclado.
// ============================================================================
#include "servicios/Validador.h"
#include "servicios/CalendarioLaboral.h"
#include <cstdlib>   // exit

// ---------------------------- Auxiliares ----------------------------

bool Validador::esDigito(char c) { return c >= '0' && c <= '9'; }

// Los caracteres con tilde o la enie tienen codigo mayor a 127 (por eso el >= 128)
bool Validador::esLetra(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (unsigned char)c >= 128;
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

// Nombre de un feriado extra ("Fundacion de Quito"): mismas reglas que una materia
bool Validador::esNombreFeriado(string nom) { return esMateria(nom); }

// AAAA-MM-DD real (la clase Fecha revisa meses y bisiestos) con anio 2000-2100.
// "2026-02-30" no es valida.
bool Validador::esFecha(string fecha) {
    if (!Fecha::esValida(fecha)) return false;
    int anio = Fecha(fecha).getAnio();
    return anio >= 2000 && anio <= 2100;
}

// Como el formato es AAAA-MM-DD, comparar los textos equivale a comparar las fechas
bool Validador::esFechaNoFutura(string fecha) {
    return esFecha(fecha) && fecha <= fechaHoy();
}

// La clase Fecha calcula el dia con la formula de Zeller. 0 si la fecha es invalida.
int Validador::diaDeLaSemana(string fecha) {
    if (!esFecha(fecha)) return 0;
    return Fecha(fecha).diaDeLaSemana();
}

string Validador::nombreDia(string fecha) {
    if (!esFecha(fecha)) return "";   // fecha invalida
    return Fecha(fecha).nombreDia();
}

// Laborable = de lunes a viernes y que no sea feriado nacional ni extra
bool Validador::esDiaLaborable(string fecha) {
    if (!esFecha(fecha)) return false;
    return CalendarioLaboral::esLaborable(Fecha(fecha));
}

string Validador::fechaHoy() { return Fecha::hoy().texto(); }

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

Fecha Validador::leerFecha(string mensaje) {
    string texto = leerTexto(mensaje);
    while (!esFecha(texto)) {
        cout << "   [!] Fecha invalida: use AAAA-MM-DD con anio entre 2000 y 2100 (ej. 2026-12-14)." << endl;
        texto = leerTexto(mensaje);
    }
    return Fecha(texto);
}

// La fecha final no puede ser anterior a la inicial y el rango (contando ambas)
// no puede tener mas de maxDias dias
Fecha Validador::leerFechaFinal(string mensaje, Fecha inicial, int maxDias) {
    Fecha limite = inicial + (maxDias - 1);
    Fecha fin = leerFecha(mensaje);
    while (fin < inicial || fin > limite) {
        if (fin < inicial)
            cout << "   [!] La fecha final no puede ser anterior a la inicial (" << inicial << ")." << endl;
        else
            cout << "   [!] El rango es muy largo: maximo " << maxDias << " dias (hasta " << limite << ")." << endl;
        fin = leerFecha(mensaje);
    }
    return fin;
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
