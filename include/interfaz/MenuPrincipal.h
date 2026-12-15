// ============================================================================
//  MenuPrincipal.h
//  QUE ES: la interfaz en consola. Muestra los menus, pide los datos con
//  el Validador (que los vuelve a pedir si estan mal) y llama al gestor.
//  No tiene reglas de negocio: esas viven en GestorAsistencia.
//
//  Organizado en submenus:
//   1. Docentes   2. Asistencia   3. Busquedas y reportes   4. Mapa del campus
//   5. Calendario laboral (feriados de Ecuador)
// ============================================================================
#ifndef INTERFAZ_MENU_PRINCIPAL_H
#define INTERFAZ_MENU_PRINCIPAL_H

#include "servicios/GestorAsistencia.h"

class MenuPrincipal {
private:
    GestorAsistencia gestor;

    // ---- Submenus ----
    void menuDocentes();
    void menuAsistencia();
    void menuReportes();
    void menuCampus();
    void menuCalendario();

    // ---- Opciones de docentes ----
    void registrarDocente();
    void asignarClase();
    void retirarClase();
    void buscarDocente();
    void eliminarDocente();

    // ---- Opciones de asistencia ----
    void marcar(bool esEntrada);

    // ---- Opciones del mapa ----
    void agregarLugar();
    void conectarLugares();
    void rutaEntreLugares();
    void rutaAulaDocente();
    void cambiarReferencia();

    // ---- Opciones del calendario ----
    void consultarFecha();
    void listarDiasLaborables();
    void generarFechasDiaFijo();

    // ---- Ayudas ----
    void saludar();                       // saludo segun la hora y aviso del calendario
    void titulo(string texto);
    void mostrarBloques();
    void mostrarResultado(bool ok);       // imprime el mensaje del gestor con [OK] o [X]
    void guardar();                       // guarda despues de cada cambio
    string pedirCedulaExistente();        // "" si el docente no existe
    void pausa();

public:
    void iniciar();
};

#endif
