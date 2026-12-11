// ============================================================================
//  pruebaModelo.cpp
//  Prueba Hora, BloqueHorario (reglas de 10 minutos) y Docente (arreglo dinamico).
//  Compilar: g++ -Iinclude pruebas/pruebaModelo.cpp src/modelo/*.cpp src/servicios/Validador.cpp
//            src/servicios/CalendarioLaboral.cpp -o pruebaModelo
// ============================================================================
#include "modelo/Docente.h"
#include "Comprobar.h"

int main() {
    cout << "--- Hora ---" << endl;
    comprobar(Hora("07:05").enMinutos() == 425, "07:05 = 425 minutos");
    comprobar(Hora("08:55") + 10 == Hora("09:05"), "08:55 + 10 = 09:05");
    comprobar(Hora("00:05") - 10 == Hora("23:55"), "00:05 - 10 = 23:55");
    comprobar(Hora("ab:cd") == Hora(0, 0), "texto invalido queda en 00:00");

    cout << "--- BloqueHorario ---" << endl;
    BloqueHorario b1(1, "Estructura de Datos", "a-204");
    comprobar(b1.getAula() == "A-204", "el aula se guarda en mayusculas");
    comprobar(b1.getInicio() == Hora(7, 0) && b1.getFin() == Hora(9, 0), "bloque 1 = 07:00 - 09:00");
    comprobar(b1.permiteEntrada(Hora("07:10")) && !b1.permiteEntrada(Hora("07:11")), "entrada hasta 07:10");
    comprobar(b1.permiteSalida(Hora("08:50")) && !b1.permiteSalida(Hora("08:49")), "salida desde 08:50");
    comprobar(BloqueHorario::bloqueQueContiene(Hora("07:30")) == 1, "07:30 cae en el bloque 1");
    comprobar(BloqueHorario::bloqueQueContiene(Hora("20:59")) == 7, "20:59 cae en el bloque 7");
    comprobar(BloqueHorario::bloqueQueContiene(Hora("21:00")) == 0 &&
              BloqueHorario::bloqueQueContiene(Hora("06:59")) == 0, "fuera de horario -> 0");
    comprobar(!BloqueHorario(8, "Fisica", "A-1").estaCompleto(), "bloque 8 no existe");

    cout << "--- Docente ---" << endl;
    Docente d("1710034065", "Martin", "Paz");
    comprobar(d.datosCompletos(), "datos validos");
    comprobar(!Docente("1234567890", "Ana", "Paz").datosCompletos(), "cedula invalida -> datos incompletos");
    comprobar(d.asignarClase(3, "Quimica", "B-101"), "asigna bloque 3");
    comprobar(d.asignarClase(1, "Calculo", "A-101"), "asigna bloque 1");
    comprobar(d.asignarClase(5, "Fisica", "C-301"), "asigna bloque 5 (el arreglo crece)");
    comprobar(d.getCapacidad() == 4, "capacidad 2 -> 4");
    comprobar(!d.asignarClase(3, "Otra", "A-102"), "no dos clases en el mismo bloque");
    comprobar(d.getClase(0).getNumero() == 1 && d.getClase(2).getNumero() == 5, "clases ordenadas por bloque");
    comprobar(d.bloqueParaEntrada(Hora("11:05")) == 3, "11:05 abre la entrada del bloque 3");
    comprobar(d.bloqueParaSalida(Hora("16:55")) == 5, "16:55 abre la salida del bloque 5");

    Docente copia = d;                 // constructor copia
    copia.retirarClase(1);
    comprobar(d.getNumClases() == 3 && copia.getNumClases() == 2, "la copia tiene su propio arreglo");
    Docente asignado;
    asignado = d;                      // operator=
    comprobar(asignado.getNumClases() == 3 && asignado == d, "operator= copia todo");
    comprobar(Docente("0912345675", "Ana", "Lopez") < d, "Lopez va antes que Paz");

    return resumen();
}
