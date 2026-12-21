// ============================================================================
//  Persistencia.h
//  QUE ES: se encarga SOLO de leer y escribir los archivos de texto.
//  Al cargar, NO confia en el archivo: cada dato pasa por las mismas
//  validaciones del gestor; las lineas danadas o repetidas se ignoran
//  y se cuentan en "ignoradas".
//
//  FORMATOS (separador ';'):
//   asignaturas.txt  codigo;nombre;referencia      (SOLO se lee: 06;Estructura de Datos;36865)
//   nrcs.txt         codigo;asignatura;franja;descripcion   (0001;06;1;Ref. 36865 - 07:00 a 09:00)
//   profesores.txt   codigo;cedula;nombre;apellido         (0001;1710034065;Martin;Paz)
//   movimientos.txt  profesor;nrc;fecha;hora               (0001;0003;2026-12-20;18:30)
//   asistencias.txt  fecha;profesor;nrc;entrada;salida     (salida = --:-- si falta)
//   campus.txt       L;LUGAR | P;LUGAR1;LUGAR2;metros | R;LUGAR (punto de partida)   (SOLO se lee)
//  (feriados.txt y feriados_extra.txt los lee CalendarioLaboral)
// ============================================================================
#ifndef SERVICIOS_PERSISTENCIA_H
#define SERVICIOS_PERSISTENCIA_H

#include <string>
#include "estructuras/ListaDoble.h"
#include "modelo/Nrc.h"
#include "modelo/Profesor.h"
#include "modelo/Movimiento.h"
#include "modelo/Asistencia.h"
#include "modelo/Camino.h"
using namespace std;

class GestorAsignacion;   // declaracion adelantada (se incluye en el .cpp)

class Persistencia {
private:
    // Separa una linea por ';' en el arreglo campos. Devuelve cuantos campos encontro.
    static int separar(const string& linea, string* campos, int maximo);
    static void quitarRetorno(string& linea);   // quita el '\r' de Windows

public:
    static bool guardarNrcs(const ListaDoble<Nrc>& lista, string ruta);
    static bool guardarProfesores(const ListaDoble<Profesor>& lista, string ruta);
    static bool guardarMovimientos(const ListaDoble<Movimiento>& lista, string ruta);
    static bool guardarAsistencias(const ListaDoble<Asistencia>& lista, string ruta);

    // Devuelven false si el archivo no existe (la primera vez)
    static bool cargarAsignaturas(GestorAsignacion& gestor, string ruta, int& ignoradas);
    static bool cargarNrcs(GestorAsignacion& gestor, string ruta, int& ignoradas);
    static bool cargarProfesores(GestorAsignacion& gestor, string ruta, int& ignoradas);
    static bool cargarMovimientos(GestorAsignacion& gestor, string ruta, int& ignoradas);
    static bool cargarAsistencias(GestorAsignacion& gestor, string ruta, int& ignoradas);
    static bool cargarCampus(GestorAsignacion& gestor, string ruta, int& ignoradas);
};

#endif
