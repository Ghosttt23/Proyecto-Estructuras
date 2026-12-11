// ============================================================================
//  Validador.h
//  QUE ES: reune TODAS las validaciones del sistema en un solo lugar.
//  Todos sus metodos son static: se usan sin crear objeto -> Validador::esCedula("...")
//
//  Dos grupos de funciones:
//   - esXxx(texto)   : solo dicen si un texto es valido (true / false).
//   - leerXxx(msg)   : muestran el mensaje, leen la linea completa y, si el
//                      dato esta mal, explican el error y lo vuelven a pedir.
//                      Usan getline: el programa no se rompe si escriben letras
//                      donde van numeros.
// ============================================================================
#ifndef SERVICIOS_VALIDADOR_H
#define SERVICIOS_VALIDADOR_H

#include "modelo/Hora.h"
#include "modelo/Fecha.h"

class Validador {
private:
    static bool esLetra(char c);    // a-z, A-Z o letra con tilde / enie
    static bool esDigito(char c);   // 0-9
    static string recortar(string texto);   // quita espacios al inicio y al final

public:
    // ---- Revisar un texto ----
    static bool esCedula(string ced);       // cedula ecuatoriana real (provincia + digito verificador)
    static bool esNombre(string nom);       // letras y espacios simples, 2 a 40 caracteres
    static bool esMateria(string mat);      // letras, numeros y espacios, 2 a 40, con al menos una letra
    static bool esAula(string aula);        // letras, numeros y '-', 2 a 10, con al menos un numero (A-204)
    static bool esLugar(string lugar);      // nombre de un punto del campus (ENTRADA, A-204), 2 a 15
    static bool esNombreFeriado(string nom);   // como una materia: letras, numeros y espacios
    static bool esFecha(string fecha);      // AAAA-MM-DD real (meses y bisiestos), anio 2000-2100
    static bool esFechaNoFutura(string fecha);   // valida y no posterior a hoy
    static bool esDiaLaborable(string fecha);    // valida, de lunes a viernes y no feriado (CalendarioLaboral)
    static int diaDeLaSemana(string fecha);      // 1 = lunes ... 7 = domingo
    static string nombreDia(string fecha);       // "Lunes", "Martes", ...
    static string fechaHoy();                    // fecha de la computadora (AAAA-MM-DD)
    static bool esHora(string hora);             // HH:MM
    static bool esEntero(string texto);          // solo digitos (maximo 9)
    static bool esEnteroEnRango(string texto, int min, int max);
    static string aMayusculas(string texto);

    // ---- Leer del teclado hasta que el dato sea valido ----
    static string leerTexto(string mensaje);         // linea completa, sin espacios a los lados
    static string leerCedula(string mensaje);
    static string leerNombre(string mensaje);
    static string leerMateria(string mensaje);
    static string leerAula(string mensaje);          // la devuelve en MAYUSCULAS
    static string leerLugar(string mensaje);         // la devuelve en MAYUSCULAS
    static string leerFechaOpcional(string mensaje); // Enter = "" (todas las fechas)
    static Fecha leerFecha(string mensaje);          // obligatoria (puede ser futura)
    static Fecha leerFechaFinal(string mensaje, Fecha inicial, Fecha limite);  // entre la inicial y el limite
    static Hora leerHora(string mensaje);
    static Hora leerHoraOActual(string mensaje);     // Enter = hora actual del reloj
    static int leerEntero(string mensaje, int min, int max);
    static bool leerSiNo(string mensaje);            // S / N
};

#endif
