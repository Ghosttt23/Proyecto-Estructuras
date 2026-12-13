// ============================================================================
//  Persistencia.h
//  QUE ES: se encarga SOLO de leer y escribir los archivos de texto.
//  Al cargar, NO confia en el archivo: cada dato pasa por las mismas
//  validaciones del gestor; las lineas danadas o repetidas se ignoran
//  y se cuentan en "ignoradas".
//
//  FORMATOS (separador ';', que ningun dato valido puede contener):
//   docentes.txt    D;cedula;nombre;apellido
//                   C;bloque;materia;aula          (clases del docente de arriba)
//   asistencias.txt fecha;cedula;bloque;entrada;salida   (salida = --:-- si falta)
//   campus.txt      L;LUGAR          (un lugar del mapa)
//                   P;LUGAR1;LUGAR2;metros   (un pasillo)
//                   R;LUGAR          (punto referencial)
//  (feriados_extra.txt lo lee CalendarioLaboral::cargarFeriadosExtra)
// ============================================================================
#ifndef SERVICIOS_PERSISTENCIA_H
#define SERVICIOS_PERSISTENCIA_H

#include <string>
#include "estructuras/ListaDoble.h"
#include "modelo/Docente.h"
#include "modelo/Asistencia.h"
#include "modelo/Camino.h"
using namespace std;

class GestorAsistencia;   // declaracion adelantada (se incluye en el .cpp)

class Persistencia {
private:
    // Separa una linea por ';' en el arreglo campos. Devuelve cuantos campos encontro.
    static int separar(const string& linea, string* campos, int maximo);
    static void quitarRetorno(string& linea);   // quita el '\r' de Windows

public:
    static bool guardarDocentes(const ListaDoble<Docente>& lista, string ruta);
    static bool guardarAsistencias(const ListaDoble<Asistencia>& lista, string ruta);
    static bool guardarCampus(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos,
                              string referencia, string ruta);

    // Devuelven false si el archivo no existe (la primera vez)
    static bool cargarDocentes(GestorAsistencia& gestor, string ruta, int& ignoradas);
    static bool cargarAsistencias(GestorAsistencia& gestor, string ruta, int& ignoradas);
    static bool cargarCampus(GestorAsistencia& gestor, string ruta, int& ignoradas);
};

#endif
