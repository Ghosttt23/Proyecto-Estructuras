// ============================================================================
//  MenuPrincipal.cpp
//  Implementacion de los menus en consola.
// ============================================================================
#include "interfaz/MenuPrincipal.h"
#include "servicios/Validador.h"
#include "servicios/CalendarioLaboral.h"
#include "algoritmos/Grafo.h"
#include <cstdlib>

// ============================================================================
//                               MENU PRINCIPAL
// ============================================================================

void MenuPrincipal::iniciar() {
    gestor.cargarTodo();   // lee los TXT (asignaturas, NRCs, profesores, movimientos...)
    cout << gestor.getMensaje() << endl;
    saludar();

    int opcion = -1;
    while (opcion != 0) {
        titulo("ASIGNACION DE NRCs A DOCENTES - ESPE");
        cout << "  Hoy: " << Validador::fechaHoy() << " (" << Validador::nombreDia(Validador::fechaHoy())
             << ")  |  Asignaturas: " << gestor.totalAsignaturas() << "  |  NRCs: " << gestor.totalNrcs()
             << "  |  Profesores: " << gestor.totalProfesores() << endl << endl;
        cout << "  1. Administrador (asignaturas, NRCs y profesores)" << endl;
        cout << "  2. Docente (ingresar con su codigo)" << endl;
        cout << "  3. Consultas y reportes" << endl;
        cout << "  4. Mapa del campus y rutas" << endl;
        cout << "  5. Calendario laboral (feriados)" << endl;
        cout << "  0. Salir" << endl;
        opcion = Validador::leerEntero("Opcion: ", 0, 5);

        switch (opcion) {
            case 1: menuAdministrador(); break;
            case 2: menuDocente(); break;
            case 3: menuConsultas(); break;
            case 4: menuCampus(); break;
            case 5: menuCalendario(); break;
            case 0: guardar(); cout << "Datos guardados. Hasta luego." << endl; break;
        }
    }
}

// ============================================================================
//                               ADMINISTRADOR
// ============================================================================

// El administrador prepara todo, pero NO asigna NRCs a los profesores
void MenuPrincipal::menuAdministrador() {
    int op = -1;
    while (op != 0) {
        titulo("ADMINISTRADOR");
        cout << "  1. Ver asignaturas (leidas de " << GestorAsignacion::ARCHIVO_ASIGNATURAS << ")" << endl;
        cout << "  2. Consultar una asignatura y sus NRCs (busqueda binaria)" << endl;
        cout << "  3. Generar NRCs para una asignatura" << endl;
        cout << "  4. Listar NRCs" << endl;
        cout << "  5. Registrar profesor" << endl;
        cout << "  6. Listar profesores" << endl;
        cout << "  7. Eliminar profesor" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 7);
        cout << endl;
        switch (op) {
            case 1: gestor.listarAsignaturas(); break;
            case 2: consultarAsignatura(); break;
            case 3: generarNrcs(); break;
            case 4: listarNrcs(); break;
            case 5: registrarProfesor(); break;
            case 6: listarProfesores(); break;
            case 7: eliminarProfesor(); break;
        }
        if (op != 0) pausa();
    }
}

void MenuPrincipal::consultarAsignatura() {
    gestor.listarAsignaturas();
    cout << endl;
    gestor.consultarAsignatura(Validador::leerCodigo("Codigo de la asignatura (ej. 06): ", 2));
}

// Se pide cuantos NRCs y la franja de cada uno (menu del 1 al 7).
// Una materia puede tener varios NRCs (paralelos) en la misma franja:
// se puede escoger una sola franja para todos o una para cada uno.
void MenuPrincipal::generarNrcs() {
    const int MAX_POR_VEZ = 20;
    cout << "--- Generar NRCs ---" << endl;
    if (gestor.totalAsignaturas() == 0) {
        cout << "[X] No hay asignaturas. Revise el archivo " << GestorAsignacion::ARCHIVO_ASIGNATURAS << "." << endl;
        return;
    }
    gestor.listarAsignaturas();
    cout << endl;
    string codAsig = Validador::leerCodigo("Codigo de la asignatura (ej. 06): ", 2);
    Asignatura* a = gestor.buscarAsignatura(codAsig);
    if (a == nullptr) {
        cout << "[X] No existe la asignatura " << codAsig << "." << endl;
        return;
    }
    cout << (*a).getNombre() << " (" << textoDias((*a).getDias()) << ")" << endl << endl;
    gestor.mostrarFranjasDeAsignatura(codAsig);
    int cantidad = Validador::leerEntero("Cuantos NRCs generar (1-" + to_string(MAX_POR_VEZ) + "): ", 1, MAX_POR_VEZ);
    bool mismaFranja = cantidad > 1 && Validador::leerSiNo("Todos en la misma franja? (S/N): ");
    int franja = 0;
    if (mismaFranja) franja = pedirFranja("Franja de los " + to_string(cantidad) + " NRCs (1-7): ");
    for (int k = 1; k <= cantidad; k++) {
        if (!mismaFranja) {
            cout << endl;
            gestor.mostrarFranjasDeAsignatura(codAsig);
            franja = Validador::leerEntero("Franja del NRC " + to_string(k) + " de " + to_string(cantidad) + " (1-7): ",
                                           1, TOTAL_FRANJAS);
        }
        bool ok = gestor.generarNrc(codAsig, franja);
        mostrarResultado(ok);
        if (!ok) break;   // solo falla si se llego al maximo de 9999 NRCs
    }
    guardar();
}

void MenuPrincipal::listarNrcs() {
    cout << "Ordenar por: 1) codigo  2) asignatura (ShellSort)  3) franja (QuickSort)" << endl;
    int orden = Validador::leerEntero("Orden: ", 1, 3);
    cout << endl;
    gestor.listarNrcs(orden);
}

void MenuPrincipal::registrarProfesor() {
    cout << "--- Registrar profesor (el codigo se genera solo) ---" << endl;
    string ced = Validador::leerCedula("Cedula: ");
    if (gestor.existeCedula(ced)) {   // se avisa antes de pedir el resto de datos
        cout << "[X] Ya existe un profesor con esa cedula." << endl;
        return;
    }
    string nom = Validador::leerNombre("Nombre(s): ");
    string ape = Validador::leerNombre("Apellido(s): ");
    bool ok = gestor.registrarProfesor(ced, nom, ape);
    mostrarResultado(ok);
    if (ok) guardar();
}

void MenuPrincipal::listarProfesores() {
    cout << "Orden: 1) de registro (inicio -> fin)  2) al reves (fin -> inicio)  3) por apellido (ShellSort)" << endl;
    int orden = Validador::leerEntero("Orden: ", 1, 3);
    cout << endl;
    if (orden == 3) gestor.listarPorApellido();
    else gestor.listarProfesores(orden == 2);
}

void MenuPrincipal::eliminarProfesor() {
    cout << "--- Eliminar profesor ---" << endl;
    string cod = Validador::leerCodigo("Codigo del profesor (ej. 0001): ", 4);
    if (!gestor.mostrarProfesor(cod)) return;
    if (!Validador::leerSiNo("Sus NRCs quedaran libres y se borraran sus asistencias. Confirmar? (S/N): ")) {
        cout << "Operacion cancelada." << endl;
        return;
    }
    mostrarResultado(gestor.eliminarProfesor(cod));
    guardar();
}

// ============================================================================
//                                  DOCENTE
// ============================================================================

// El profesor es el usuario: entra con su codigo y trabaja solo con sus datos
void MenuPrincipal::menuDocente() {
    titulo("INGRESO DE DOCENTE");
    string cod = Validador::leerCodigo("Su codigo de profesor (ej. 0001): ", 4);
    Profesor* p = gestor.buscarProfesor(cod);
    if (p == nullptr) {
        cout << "[X] No existe un profesor con el codigo " << cod << ". Pida al administrador que lo registre." << endl;
        pausa();
        return;
    }
    int op = -1;
    while (op != 0) {
        titulo("DOCENTE: " + (*gestor.buscarProfesor(cod)).nombreCompleto());
        gestor.mostrarProfesor(cod);   // sus datos y sus NRCs
        cout << endl;
        cout << "  1. Ver NRCs (libres y ocupados)" << endl;
        cout << "  2. Escoger un NRC" << endl;
        cout << "  3. Marcar entrada" << endl;
        cout << "  4. Marcar salida" << endl;
        cout << "  5. Mis movimientos" << endl;
        cout << "  6. Mis asistencias" << endl;
        cout << "  7. Mi horario semanal" << endl;
        cout << "  0. Salir de la cuenta" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 7);
        cout << endl;
        switch (op) {
            case 1: gestor.mostrarNrcsDisponibles(); break;
            case 2: escogerNrc(cod); break;
            case 3: marcar(cod, true); break;
            case 4: marcar(cod, false); break;
            case 5: gestor.movimientosDeProfesor(cod); break;
            case 6: gestor.mostrarHistorialDe(cod); break;
            case 7: gestor.mostrarHorarioProfesor(cod); break;
        }
        if (op != 0) pausa();
    }
}

// Se muestra la tabla de NRCs, el docente escoge uno y se aplican las validaciones.
// La fecha es la del sistema; la hora es la actual (o se escribe para simular).
void MenuPrincipal::escogerNrc(string codProf) {
    cout << "--- Escoger NRC ---" << endl;
    if (gestor.totalNrcs() == 0) {
        cout << "[X] Todavia no hay NRCs. El administrador debe generarlos." << endl;
        return;
    }
    gestor.mostrarNrcsDisponibles();
    cout << endl;
    string texto = Validador::leerTexto("Codigo del NRC (ej. 0001, Enter = cancelar): ");
    while (texto != "" && !(Validador::esEntero(texto) && texto.length() <= 4 && stoi(texto) > 0)) {
        cout << "   [!] Escriba el codigo del NRC (hasta 4 digitos) o Enter para cancelar." << endl;
        texto = Validador::leerTexto("Codigo del NRC (ej. 0001, Enter = cancelar): ");
    }
    if (texto == "") {
        cout << "Operacion cancelada." << endl;
        return;
    }
    string codNrc = Validador::conCeros(stoi(texto), 4);
    cout << "Fecha del registro: " << Validador::fechaHoy() << " (automatica)" << endl;
    Hora h = Validador::leerHoraOActual("Hora del registro (Enter = hora actual, o HH:MM para simular): ");
    bool ok = gestor.asignarNrc(codProf, codNrc, h);
    mostrarResultado(ok);
    if (ok) guardar();
}

// La fecha siempre es la de hoy; la hora se toma del reloj o se escribe para simular
void MenuPrincipal::marcar(string codProf, bool esEntrada) {
    cout << (esEntrada ? "--- Marcar entrada ---" : "--- Marcar salida ---") << endl;
    cout << "Entrada: hasta " << TOLERANCIA << " min despues del inicio de la franja | Salida: desde "
         << TOLERANCIA << " min antes del fin" << endl;
    string hoy = Validador::fechaHoy();
    cout << "Fecha: " << hoy << " (" << Validador::nombreDia(hoy) << ")" << endl;
    Hora h = Validador::leerHoraOActual("Hora (Enter = hora actual, o HH:MM para simular): ");
    bool ok = esEntrada ? gestor.marcarEntrada(codProf, h) : gestor.marcarSalida(codProf, h);
    mostrarResultado(ok);
    if (ok) guardar();
}

// ============================================================================
//                           CONSULTAS Y REPORTES
// ============================================================================

void MenuPrincipal::menuConsultas() {
    int op = -1;
    while (op != 0) {
        titulo("CONSULTAS Y REPORTES");
        cout << "  1. Consultar profesor por codigo (datos y NRCs | hash)" << endl;
        cout << "  2. Historial de movimientos" << endl;
        cout << "  3. NRCs de una franja (QuickSort + busqueda binaria)" << endl;
        cout << "  4. Historial de asistencias" << endl;
        cout << "  5. Buscar profesor por apellido (arbol binario de busqueda)" << endl;
        cout << "  6. Grafo de NRCs (asignatura - NRC - profesor)" << endl;
        cout << "  7. Horario semanal de un profesor" << endl;
        cout << "  8. Horario semanal de todos los NRCs" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 8);
        cout << endl;
        switch (op) {
            case 1: gestor.mostrarProfesor(Validador::leerCodigo("Codigo del profesor (ej. 0001): ", 4)); break;
            case 2: gestor.mostrarMovimientos(); break;
            case 3: gestor.reporteNrcsPorFranja(pedirFranja("Franja (1-7): ")); break;
            case 4: gestor.mostrarHistorial(); break;
            case 5: gestor.buscarPorApellido(Validador::leerNombre("Apellido a buscar: ")); break;
            case 6: gestor.mostrarGrafoNrc(); break;
            case 7: gestor.mostrarHorarioProfesor(Validador::leerCodigo("Codigo del profesor (ej. 0001): ", 4)); break;
            case 8: gestor.mostrarHorarioGeneral(); break;
        }
        if (op != 0) pausa();
    }
}

// ============================================================================
//                              MAPA DEL CAMPUS
// ============================================================================

void MenuPrincipal::menuCampus() {
    int op = -1;
    while (op != 0) {
        titulo("MAPA DEL CAMPUS (GRAFO)");
        cout << "  Lugares y pasillos leidos de " << GestorAsignacion::ARCHIVO_CAMPUS
             << " | Punto de partida: " << gestor.getPuntoReferencial() << endl << endl;
        cout << "  1. Ver mapa (lista de adyacencia)" << endl;
        cout << "  2. Distancias desde el punto de partida (Dijkstra)" << endl;
        cout << "  3. Arbol de rutas mas cortas desde el punto de partida" << endl;
        cout << "  4. Ver el grafo y su matriz de adyacencia (ventana)" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 4);
        cout << endl;
        switch (op) {
            case 1: gestor.mostrarMapa(); break;
            case 2: if (!gestor.mostrarDistanciasDesdeReferencia()) mostrarResultado(false); break;
            case 3: if (!gestor.mostrarArbolDeRutas()) mostrarResultado(false); break;
            case 4: if (!gestor.abrirGrafoEnVentana()) mostrarResultado(false); break;
        }
        if (op != 0) pausa();
    }
}

// ============================================================================
//                            CALENDARIO LABORAL
// ============================================================================

void MenuPrincipal::menuCalendario() {
    int op = -1;
    while (op != 0) {
        titulo("CALENDARIO LABORAL (ECUADOR)");
        cout << "  No se registra asistencia los sabados, domingos ni feriados." << endl << endl;
        cout << "  1. Ver los feriados de un anio" << endl;
        cout << "  2. Consultar si una fecha es laborable" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 2);
        cout << endl;
        switch (op) {
            case 1: CalendarioLaboral::mostrarFeriadosDelAnio(Validador::leerEntero("Anio (2026-2027): ", 2026, 2027)); break;
            case 2: consultarFecha(); break;
        }
        if (op != 0) pausa();
    }
}

void MenuPrincipal::consultarFecha() {
    cout << "--- Consultar fecha ---" << endl;
    Fecha f = Validador::leerFecha("Fecha (AAAA-MM-DD): ");
    Feriado feriado;
    cout << f.nombreDia() << " " << f << ": ";
    if (CalendarioLaboral::buscarFeriado(f, feriado)) {
        cout << "NO es laborable, es feriado (" << feriado.getNombre() << ")." << endl;
        if (feriado.fueTrasladado())
            cout << "   Se traslado desde el " << feriado.getFechaOriginal().textoConDia() << "." << endl;
    } else if (f.esFinDeSemana()) {
        cout << "NO es laborable, es fin de semana." << endl;
    } else {
        cout << "SI es laborable." << endl;
        return;
    }
    cout << "   El siguiente dia laborable es el " << CalendarioLaboral::siguienteLaborable(f).textoConDia() << "." << endl;
}

// ============================================================================
//                                   AYUDAS
// ============================================================================

void MenuPrincipal::saludar() {
    int horas = Hora::horaActual().getHoras();
    string saludo;
    if (horas < 12) saludo = "Buenos dias";
    else if (horas < 19) saludo = "Buenas tardes";
    else saludo = "Buenas noches";
    cout << endl << "  " << saludo << "! Bienvenido al sistema de asignacion de NRCs." << endl;

    Fecha hoy = Fecha::hoy();
    if (!CalendarioLaboral::esLaborable(hoy)) {
        cout << "  Hoy no se registra asistencia (" << CalendarioLaboral::motivoNoLaborable(hoy) << ")." << endl;
        cout << "  El siguiente dia laborable es el " << CalendarioLaboral::siguienteLaborable(hoy).textoConDia()
             << "." << endl;
        return;
    }
    Fecha dia = hoy + 1;   // busca el proximo feriado dia por dia (maximo un anio)
    for (int faltan = 1; faltan <= CalendarioLaboral::MAX_DIAS_RANGO; faltan++, ++dia) {
        string nombre = CalendarioLaboral::nombreFeriado(dia);
        if (nombre != "") {
            if (faltan == 1) cout << "  Manana es feriado: " << nombre << "." << endl;
            else cout << "  Faltan " << faltan << " dias para el proximo feriado: " << nombre
                      << " (" << dia.textoConDia() << ")." << endl;
            return;
        }
    }
}

void MenuPrincipal::titulo(string texto) {
    cout << endl << "==================================================" << endl;
    cout << "  " << texto << endl;
    cout << "==================================================" << endl;
}

void MenuPrincipal::mostrarFranjas() {
    cout << "Franjas:" << endl;
    for (int i = 1; i <= TOTAL_FRANJAS; i++)
        cout << "   " << textoFranja(franjaDesdeNumero(i)) << endl;
}

int MenuPrincipal::pedirFranja(string mensaje) {
    mostrarFranjas();
    return Validador::leerEntero(mensaje, 1, TOTAL_FRANJAS);
}

void MenuPrincipal::mostrarResultado(bool ok) {
    cout << (ok ? "[OK] " : "[X] ") << gestor.getMensaje() << endl;
}

void MenuPrincipal::guardar() {
    if (!gestor.guardarTodo()) cout << "[X] " << gestor.getMensaje() << endl;
}

void MenuPrincipal::pausa() {
    Validador::leerTexto("\nPresione Enter para continuar...");
}

void MenuPrincipal::limpiarPantalla() {
    cout.flush();
    system("cls");   // comando de la consola de Windows
}
