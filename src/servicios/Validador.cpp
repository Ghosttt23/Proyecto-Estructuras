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

// Codigo de exactamente "digitos" numeros, distinto de cero: esCodigo("0001", 4) si;
// "1", "0000", "00a1" no
bool Validador::esCodigo(string codigo, int digitos) {
    if ((int)codigo.length() != digitos) return false;
    for (char c : codigo)
        if (!esDigito(c)) return false;
    return stoi(codigo) > 0;
}

// 3, 4 -> "0003" (rellena con ceros a la izquierda)
string Validador::conCeros(int numero, int digitos) {
    string texto = to_string(numero);
    while ((int)texto.length() < digitos) texto = "0" + texto;
    return texto;
}

// Descripcion de un NRC: 2 a 60 caracteres sin ';' (el separador de los archivos)
bool Validador::esDescripcion(string desc) {
    if (desc.length() < 2 || desc.length() > 60) return false;
    if (desc.front() == ' ' || desc.back() == ' ') return false;
    return desc.find(';') == string::npos;
}

// Lugar del campus: letras, numeros y guion, 2 a 15 caracteres (ENTRADA, BLOQUE-A)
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
// (tambien acepta parentesis: "Carnaval (lunes)")
bool Validador::esNombreFeriado(string nom) {
    string sinParentesis = "";
    for (char c : nom)
        if (c != '(' && c != ')') sinParentesis += c;
    return esMateria(sinParentesis);
}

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

// Acepta "1" o "0001" y lo devuelve con ceros: leerCodigo("Codigo: ", 4) -> "0001"
string Validador::leerCodigo(string mensaje, int digitos) {
    string texto = leerTexto(mensaje);
    while (!(esEntero(texto) && (int)texto.length() <= digitos && stoi(texto) > 0)) {
        cout << "   [!] Codigo invalido: hasta " << digitos << " digitos (ej. "
             << conCeros(1, digitos) << " o 1)." << endl;
        texto = leerTexto(mensaje);
    }
    return conCeros(stoi(texto), digitos);
}

Fecha Validador::leerFecha(string mensaje) {
    string texto = leerTexto(mensaje);
    while (!esFecha(texto)) {
        cout << "   [!] Fecha invalida: use AAAA-MM-DD con anio entre 2000 y 2100 (ej. 2026-12-14)." << endl;
        texto = leerTexto(mensaje);
    }
    return Fecha(texto);
}

// Las horas de CLASE nunca se escriben: salen de la franja. Esta solo se usa para
// la hora de un registro (asignacion o asistencia), para poder simular otra hora.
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
