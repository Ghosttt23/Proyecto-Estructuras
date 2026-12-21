// ============================================================================
//  pruebaModelo.cpp
//  Prueba el modelo (Franja, Persona/Profesor, Asignatura, Nrc, Movimiento)
//  y las 5 validaciones del ingeniero sobre el gestor de asignacion.
//  Se corre desde la carpeta del proyecto (lee asignaturas.txt y feriados.txt)
//  y NO guarda nada: no toca los archivos del sistema.
//  Compilar: ver pruebas/ejecutar_pruebas.bat
// ============================================================================
#include "servicios/GestorAsignacion.h"
#include "servicios/Persistencia.h"
#include "servicios/CalendarioLaboral.h"
#include "Comprobar.h"

int main() {
    cout << "--- Hora ---" << endl;
    comprobar(Hora("07:05").enMinutos() == 425, "07:05 = 425 minutos");
    comprobar(Hora("08:55") + 10 == Hora("09:05"), "08:55 + 10 = 09:05");
    comprobar(Hora("ab:cd") == Hora(0, 0), "texto invalido queda en 00:00");

    cout << "--- Franja (enum) ---" << endl;
    comprobar(inicioDeFranja(FRANJA_07_09) == Hora(7, 0) && finDeFranja(FRANJA_07_09) == Hora(9, 0), "franja 1 = 07:00 - 09:00");
    comprobar(inicioDeFranja(FRANJA_19_21) == Hora(19, 0) && finDeFranja(FRANJA_19_21) == Hora(21, 0), "franja 7 = 19:00 - 21:00");
    comprobar(franjaDesdeNumero(3) == FRANJA_11_13, "3 -> FRANJA_11_13");
    comprobar(franjaDesdeNumero(0) == SIN_FRANJA && franjaDesdeNumero(8) == SIN_FRANJA, "solo existen las franjas 1 a 7");
    comprobar(franjaQueContiene(Hora("07:30")) == FRANJA_07_09 && franjaQueContiene(Hora("21:00")) == SIN_FRANJA,
              "07:30 cae en la franja 1; 21:00 en ninguna");
    comprobar(permiteEntrada(FRANJA_07_09, Hora("07:10")) && !permiteEntrada(FRANJA_07_09, Hora("07:11")), "entrada hasta 07:10");
    comprobar(permiteSalida(FRANJA_07_09, Hora("08:50")) && !permiteSalida(FRANJA_07_09, Hora("08:49")), "salida desde 08:50");

    cout << "--- Dias (LMV / MJ) ---" << endl;
    comprobar(diasDesdeTexto("LMV") == LUN_MIE_VIE && diasDesdeTexto("mj") == MAR_JUE && diasDesdeTexto("X") == SIN_DIAS,
              "LMV y MJ se leen del texto");
    comprobar(seDictaEl(LUN_MIE_VIE, 1) && seDictaEl(LUN_MIE_VIE, 3) && seDictaEl(LUN_MIE_VIE, 5) && !seDictaEl(LUN_MIE_VIE, 2),
              "LMV = lunes, miercoles y viernes");
    comprobar(seDictaEl(MAR_JUE, 2) && seDictaEl(MAR_JUE, 4) && !seDictaEl(MAR_JUE, 5), "MJ = martes y jueves");
    comprobar(diasDelDia(6) == SIN_DIAS && diasDelDia(7) == SIN_DIAS, "sabado y domingo no tienen clases");

    cout << "--- Persona / Profesor (herencia y arreglo dinamico) ---" << endl;
    Profesor p("0001", "1710034065", "Martin", "Paz");
    comprobar(p.datosCompletos() && p.getCodigo() == "0001", "profesor con codigo 0001");
    Persona& comoPersona = p;   // un Profesor ES una Persona
    comprobar(comoPersona.nombreCompleto() == "Paz Martin", "usa los datos heredados de Persona");
    comprobar(!Profesor("1", "1710034065", "Martin", "Paz").datosCompletos(), "codigo de 1 digito no es valido");
    comprobar(p.agregarNrc("0003") && p.agregarNrc("0001") && p.agregarNrc("0002"), "acepta 3 NRCs");
    comprobar(p.getNrc(0) == "0001" && p.getNrc(2) == "0003", "los NRCs quedan ordenados");
    comprobar(!p.agregarNrc("0004") && !p.tieneCupo(), "el cuarto NRC se rechaza (maximo 3)");
    Profesor copia = p;   // constructor copia: arreglo propio
    copia.quitarNrc("0001");
    comprobar(p.tieneNrc("0001") && !copia.tieneNrc("0001"), "la copia no comparte el arreglo (regla de tres)");

    cout << "--- Asignatura, NRC y Movimiento ---" << endl;
    Asignatura a("06", "Estructura de Datos", "36865");
    comprobar(a.datosCompletos() && a.getReferencia() == "36865", "asignatura 06 con su referencia");
    comprobar(!Asignatura("6", "Fisica").datosCompletos(), "codigo de asignatura de 1 digito no");
    comprobar(Asignatura("03", "Metodos Numericos", "36039", MAR_JUE).getDias() == MAR_JUE, "asignatura de martes y jueves");
    comprobar(!Asignatura("03", "Metodos Numericos", "36039", SIN_DIAS).datosCompletos(), "asignatura sin dias no");
    Nrc n("0001", "Ref. 36865 - 07:00 a 09:00", "06", FRANJA_09_11);
    comprobar(n.datosCompletos() && n.getFranja() == FRANJA_09_11, "NRC con su franja");
    comprobar(!Nrc("0002", "x;y", "06", FRANJA_07_09).datosCompletos(), "descripcion con ';' no");
    Movimiento m("0001", "0001", FRANJA_09_11, MAR_JUE, Fecha(21, 12, 2026), Hora(8, 30));
    comprobar(m.getHoraInicio() == Hora(9, 0) && m.getHoraFin() == Hora(11, 0), "el movimiento toma las horas de la franja");
    comprobar(m.claveProfesorFranja() == "0001|MJ|2", "clave hash profesor|dias|franja");

    cout << "--- Gestor: flujo y validaciones del ingeniero ---" << endl;
    GestorAsignacion g;
    int ignoradas = 0;
    CalendarioLaboral::cargarFeriadosNacionales("feriados.txt", ignoradas);
    comprobar(Persistencia::cargarAsignaturas(g, "asignaturas.txt", ignoradas) && g.totalAsignaturas() >= 6,
              "las asignaturas se leen de asignaturas.txt");
    comprobar(g.buscarAsignatura("06") != nullptr && g.buscarAsignatura("99") == nullptr, "busqueda binaria de asignaturas");

    comprobar(g.generarNrc("06", 1) && g.generarNrc("06", 2) && g.generarNrc("04", 1) && g.generarNrc("04", 3),
              "se generan NRCs con su franja");
    comprobar(g.buscarNrc("0001") != nullptr && g.buscarNrc("0004") != nullptr, "codigos secuenciales 0001..0004");
    comprobar(g.generarNrc("06", 1) && g.generarNrc("06", 1) && g.buscarNrc("0006") != nullptr,
              "la misma materia puede tener varios NRCs en la misma franja (paralelos)");
    comprobar(!g.generarNrc("06", 8) && !g.generarNrc("06", 0), "franja fuera de 1-7 rechazada");
    comprobar(g.generarNrc("06", 3) && g.buscarNrc("0007") != nullptr, "el siguiente codigo sigue la secuencia (0007)");

    comprobar(g.registrarProfesor("1710034065", "Martin", "Paz"), "registra el profesor 0001");
    comprobar(g.registrarProfesor("0912345675", "Ana", "Lopez"), "registra el profesor 0002");
    comprobar(!g.registrarProfesor("1710034065", "Otro", "Mas"), "no repite cedula");
    comprobar(g.buscarProfesor("0002") != nullptr, "busqueda con hash por codigo");

    Hora h(10, 0);
    comprobar(g.asignarNrc("0001", "0001", h), "2) escoge NRC 0001 (franja 1) y se registra");
    comprobar(!g.asignarNrc("0001", "0003", h) && g.getMensaje().find("Ya esta asignado") == 0,
              "3) misma franja otra vez -> ya esta asignado");
    comprobar(!g.asignarNrc("0002", "0001", h) && g.getMensaje().find("NRC ya ocupado por otro profesor") == 0,
              "4) otro profesor con el mismo NRC -> NRC ya ocupado");
    comprobar(g.asignarNrc("0001", "0002", h) && g.asignarNrc("0001", "0004", h), "toma su segundo y tercer NRC");
    comprobar(!g.asignarNrc("0001", "0005", h) && g.getMensaje().find("maximo de 3") != string::npos,
              "5) maximo 3 NRCs por profesor");
    comprobar((*g.buscarProfesor("0001")).getNumNrcs() == 3, "1) el profesor queda con sus 3 NRCs");
    comprobar(g.getMovimientos().getCantidad() == 3, "cada asignacion genera un movimiento");

    comprobar(g.eliminarProfesor("0001") && g.asignarNrc("0002", "0001", h), "al eliminar un profesor su NRC queda libre");

    cout << "--- Gestor: dias LMV / MJ ---" << endl;
    comprobar((*g.buscarAsignatura("03")).getDias() == MAR_JUE && (*g.buscarAsignatura("06")).getDias() == LUN_MIE_VIE,
              "asignaturas.txt trae los dias (Metodos MJ, Estructura LMV)");
    comprobar(g.generarNrc("03", 1) && (*g.buscarNrc("0008")).getDias() == MAR_JUE, "el NRC copia los dias de su materia");
    comprobar(g.asignarNrc("0002", "0008", h),
              "LMV franja 1 (NRC 0001) y MJ franja 1 (NRC 0008) no chocan: son otros dias");
    comprobar(g.generarNrc("01", 1) && !g.asignarNrc("0002", "0009", h) && g.getMensaje().find("Ya esta asignado") == 0,
              "MJ franja 1 dos veces si choca");
    return resumen();
}
