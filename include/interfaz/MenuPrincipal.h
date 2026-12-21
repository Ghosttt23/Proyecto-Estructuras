// ============================================================================
//  MenuPrincipal.h
//  QUE ES: la interfaz en consola. Muestra los menus, pide los datos con
//  el Validador (que los vuelve a pedir si estan mal) y llama al gestor.
//  No tiene reglas de negocio: esas viven en GestorAsignacion.
//
//  Organizado por ROLES y submenus:
//   1. Administrador: asignaturas, generar NRCs y profesores (no asigna)
//   2. Docente: entra con su codigo, ve sus datos y NRCs, escoge un NRC
//      y marca su asistencia
//   3. Consultas y reportes (hash, ordenamientos, busqueda binaria, arbol, grafo)
//   4. Mapa del campus   5. Calendario laboral
// ============================================================================
#ifndef INTERFAZ_MENU_PRINCIPAL_H
#define INTERFAZ_MENU_PRINCIPAL_H

#include "servicios/GestorAsignacion.h"

class MenuPrincipal {
private:
    GestorAsignacion gestor;

    // ---- Submenus ----
    void menuAdministrador();
    void menuDocente();
    void menuConsultas();
    void menuCampus();
    void menuCalendario();

    // ---- Opciones del administrador ----
    void consultarAsignatura();
    void generarNrcs();
    void listarNrcs();
    void registrarProfesor();
    void listarProfesores();
    void eliminarProfesor();

    // ---- Opciones del docente ----
    void escogerNrc(string codProf);
    void marcar(string codProf, bool esEntrada);

    // ---- Opciones del calendario ----
    void consultarFecha();

    // ---- Ayudas ----
    void saludar();                       // saludo segun la hora y aviso del calendario
    void titulo(string texto);
    void mostrarFranjas();                // las 7 franjas con su horario
    int pedirFranja(string mensaje);      // menu del 1 al 7
    void mostrarResultado(bool ok);       // imprime el mensaje del gestor con [OK] o [X]
    void guardar();                       // guarda despues de cada cambio
    void pausa();
    void limpiarPantalla();

public:
    void iniciar();
};

#endif
