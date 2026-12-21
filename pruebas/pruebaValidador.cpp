// ============================================================================
//  pruebaValidador.cpp
//  Prueba las validaciones con datos correctos e incorrectos.
//  Compilar: g++ -Iinclude pruebas/pruebaValidador.cpp src/servicios/Validador.cpp
//            src/servicios/CalendarioLaboral.cpp src/modelo/Hora.cpp src/modelo/Fecha.cpp src/modelo/Feriado.cpp -o pruebaValidador
// ============================================================================
#include "servicios/Validador.h"
#include "servicios/CalendarioLaboral.h"
#include "Comprobar.h"

int main() {
    int ignoradas = 0;
    CalendarioLaboral::cargarFeriadosNacionales("feriados.txt", ignoradas);   // para saber que Navidad es feriado

    cout << "--- Cedula ---" << endl;
    comprobar(Validador::esCedula("1710034065"), "1710034065 es valida");
    comprobar(Validador::esCedula("0912345675"), "0912345675 es valida");
    comprobar(!Validador::esCedula("1234567890"), "1234567890 no (digito verificador)");
    comprobar(!Validador::esCedula("2510034065"), "provincia 25 no existe");
    comprobar(!Validador::esCedula("1770034065"), "tercer digito 7 no es persona natural");
    comprobar(!Validador::esCedula("171003406"), "9 digitos no");
    comprobar(!Validador::esCedula("17100340a5"), "con letras no");

    cout << "--- Nombre y materia ---" << endl;
    comprobar(Validador::esNombre("Juan Carlos"), "Juan Carlos si");
    comprobar(!Validador::esNombre("Juan  Carlos"), "dos espacios seguidos no");
    comprobar(!Validador::esNombre("Juan2"), "con numero no");
    comprobar(!Validador::esNombre("J"), "una letra no");
    comprobar(!Validador::esNombre("Ana;Paz"), "con ';' no (romperia el archivo)");
    comprobar(Validador::esMateria("Calculo 2"), "Calculo 2 si");
    comprobar(!Validador::esMateria("123"), "materia sin letras no");

    cout << "--- Codigos y lugar ---" << endl;
    comprobar(Validador::esCodigo("0001", 4) && Validador::esCodigo("06", 2), "0001 y 06 son codigos validos");
    comprobar(!Validador::esCodigo("1", 4) && !Validador::esCodigo("0000", 4), "1 (le faltan digitos) y 0000 no");
    comprobar(!Validador::esCodigo("00a1", 4) && Validador::conCeros(3, 4) == "0003", "00a1 no; 3 -> 0003");
    comprobar(Validador::esLugar("ENTRADA"), "ENTRADA es un lugar valido");
    comprobar(!Validador::esLugar("X"), "lugar de 1 letra no");
    comprobar(Validador::aMayusculas("a-204") == "A-204", "aMayusculas");

    cout << "--- Fechas ---" << endl;
    comprobar(Validador::esFecha("2028-02-29"), "29 de febrero de 2028 (bisiesto) si");
    comprobar(!Validador::esFecha("2027-02-29"), "29 de febrero de 2027 no");
    comprobar(!Validador::esFecha("2026-13-01") && !Validador::esFecha("2026-1-01"), "mes 13 o formato corto no");
    comprobar(Validador::nombreDia("2026-12-07") == "Lunes", "2026-12-07 es lunes");
    comprobar(!Validador::esDiaLaborable("2026-12-05"), "2026-12-05 (sabado) no es laborable");
    comprobar(!Validador::esDiaLaborable("2026-12-25"), "2026-12-25 (viernes, Navidad) no es laborable");
    comprobar(Validador::esDiaLaborable("2026-12-07"), "2026-12-07 (lunes) si es laborable");
    comprobar(!Validador::esFechaNoFutura("2099-01-01"), "fecha futura no");
    comprobar(Validador::esFechaNoFutura(Validador::fechaHoy()), "la fecha de hoy si");

    cout << "--- Numeros y horas ---" << endl;
    comprobar(Validador::esEnteroEnRango("7", 1, 7) && !Validador::esEnteroEnRango("8", 1, 7), "rango 1-7");
    comprobar(!Validador::esEntero("-3") && !Validador::esEntero("2a") && !Validador::esEntero("9999999999"), "negativos, letras o enormes no");
    comprobar(Validador::esHora("07:05") && !Validador::esHora("24:00") && !Validador::esHora("7:05"), "horas HH:MM");

    return resumen();
}
