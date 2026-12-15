// ============================================================================
//  MenuPrincipal.cpp
//  Implementacion de los menus en consola.
// ============================================================================
#include "interfaz/MenuPrincipal.h"
#include "servicios/Validador.h"
#include "servicios/CalendarioLaboral.h"
#include "algoritmos/Grafo.h"

// ============================================================================
//                               MENU PRINCIPAL
// ============================================================================

void MenuPrincipal::iniciar() {
    gestor.cargarTodo();   // recupera lo guardado la ultima vez
    cout << gestor.getMensaje() << endl;
    saludar();   // despues de cargar, asi ya se conocen los feriados extra

    int opcion = -1;
    while (opcion != 0) {
        titulo("CONTROL DE ASISTENCIA DOCENTE - ESPE");
        cout << "  Hoy: " << Validador::fechaHoy() << " (" << Validador::nombreDia(Validador::fechaHoy())
             << ")  |  Docentes: " << gestor.totalDocentes() << endl << endl;
        cout << "  1. Docentes" << endl;
        cout << "  2. Asistencia (entrada / salida)" << endl;
        cout << "  3. Busquedas y reportes" << endl;
        cout << "  4. Mapa del campus y rutas" << endl;
        cout << "  5. Calendario laboral (feriados)" << endl;
        cout << "  0. Salir" << endl;
        opcion = Validador::leerEntero("Opcion: ", 0, 5);

        switch (opcion) {
            case 1: menuDocentes(); break;
            case 2: menuAsistencia(); break;
            case 3: menuReportes(); break;
            case 4: menuCampus(); break;
            case 5: menuCalendario(); break;
            case 0: guardar(); cout << "Datos guardados. Hasta luego." << endl; break;
        }
    }
}

// ============================================================================
//                                  SUBMENUS
// ============================================================================

void MenuPrincipal::menuDocentes() {
    int op = -1;
    while (op != 0) {
        titulo("DOCENTES");
        cout << "  1. Registrar docente" << endl;
        cout << "  2. Asignar clase" << endl;
        cout << "  3. Retirar clase" << endl;
        cout << "  4. Buscar docente (hash)" << endl;
        cout << "  5. Listar en orden de registro (inicio -> fin)" << endl;
        cout << "  6. Listar al reves (fin -> inicio)" << endl;
        cout << "  7. Listar por apellido (ShellSort)" << endl;
        cout << "  8. Eliminar docente" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 8);
        cout << endl;
        switch (op) {
            case 1: registrarDocente(); break;
            case 2: asignarClase(); break;
            case 3: retirarClase(); break;
            case 4: buscarDocente(); break;
            case 5: gestor.listarDocentes(false); break;
            case 6: gestor.listarDocentes(true); break;
            case 7: gestor.listarPorApellido(); break;
            case 8: eliminarDocente(); break;
        }
        if (op != 0) pausa();
    }
}

void MenuPrincipal::menuAsistencia() {
    int op = -1;
    while (op != 0) {
        titulo("ASISTENCIA");
        cout << "  Entrada: hasta " << BloqueHorario::TOLERANCIA << " min despues del inicio | Salida: desde "
             << BloqueHorario::TOLERANCIA << " min antes del fin" << endl << endl;
        cout << "  1. Marcar entrada" << endl;
        cout << "  2. Marcar salida" << endl;
        cout << "  3. Historial general" << endl;
        cout << "  4. Historial de un docente" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 4);
        cout << endl;
        switch (op) {
            case 1: marcar(true); break;
            case 2: marcar(false); break;
            case 3: gestor.mostrarHistorial(); break;
            case 4: gestor.mostrarHistorialDe(Validador::leerCedula("Cedula: ")); break;
        }
        if (op != 0) pausa();
    }
}

void MenuPrincipal::menuReportes() {
    int op = -1;
    while (op != 0) {
        titulo("BUSQUEDAS Y REPORTES");
        cout << "  1. Docentes con clase a una hora (horario | QuickSort + busqueda binaria)" << endl;
        cout << "  2. Docentes que asistieron a una hora (asistencias | binaria + hash)" << endl;
        cout << "  3. Ver como estan repartidas las tablas hash" << endl;
        cout << "  4. Buscar docente por apellido (arbol binario de busqueda)" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 4);
        cout << endl;
        if (op == 1) {
            mostrarBloques();
            gestor.reporteHorarioPorHora(Validador::leerHora("Hora a consultar (HH:MM, ej. 07:00): "));
        } else if (op == 2) {
            Hora h = Validador::leerHora("Hora a consultar (HH:MM, ej. 07:00): ");
            string fecha = Validador::leerFechaOpcional("Fecha AAAA-MM-DD (Enter = todas las fechas): ");
            gestor.reporteAsistenciaPorHora(h, fecha);
        } else if (op == 3) {
            gestor.mostrarTablaHash();
        } else if (op == 4) {
            gestor.buscarPorApellido(Validador::leerNombre("Apellido a buscar: "));
        }
        if (op != 0) pausa();
    }
}

void MenuPrincipal::menuCampus() {
    int op = -1;
    while (op != 0) {
        titulo("MAPA DEL CAMPUS (GRAFO)");
        cout << "  Punto referencial actual: " << gestor.getPuntoReferencial() << endl << endl;
        cout << "  1. Ver mapa (lista de adyacencia)" << endl;
        cout << "  2. Distancias desde el punto referencial (Dijkstra)" << endl;
        cout << "  3. Ruta mas corta entre dos lugares" << endl;
        cout << "  4. Ruta al aula de un docente" << endl;
        cout << "  5. Cambiar punto referencial" << endl;
        cout << "  6. Agregar lugar / aula" << endl;
        cout << "  7. Conectar dos lugares (pasillo)" << endl;
        cout << "  8. Arbol de rutas mas cortas desde el punto referencial" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 8);
        cout << endl;
        switch (op) {
            case 1: gestor.mostrarMapa(); break;
            case 2: if (!gestor.mostrarDistanciasDesdeReferencia()) mostrarResultado(false); break;
            case 3: rutaEntreLugares(); break;
            case 4: rutaAulaDocente(); break;
            case 5: cambiarReferencia(); break;
            case 6: agregarLugar(); break;
            case 7: conectarLugares(); break;
            case 8: if (!gestor.mostrarArbolDeRutas()) mostrarResultado(false); break;
        }
        if (op != 0) pausa();
    }
}

void MenuPrincipal::menuCalendario() {
    int op = -1;
    while (op != 0) {
        titulo("CALENDARIO LABORAL (ECUADOR)");
        cout << "  No se registra asistencia los sabados, domingos ni feriados." << endl << endl;
        cout << "  1. Ver los feriados de un anio" << endl;
        cout << "  2. Consultar si una fecha es laborable" << endl;
        cout << "  3. Listar los dias laborables entre dos fechas" << endl;
        cout << "  4. Generar fechas de un dia fijo del mes (ej. todos los 30)" << endl;
        cout << "  0. Volver" << endl;
        op = Validador::leerEntero("Opcion: ", 0, 4);
        cout << endl;
        switch (op) {
            case 1: CalendarioLaboral::mostrarFeriadosDelAnio(Validador::leerEntero("Anio (2000-2100): ", 2000, 2100)); break;
            case 2: consultarFecha(); break;
            case 3: listarDiasLaborables(); break;
            case 4: generarFechasDiaFijo(); break;
        }
        if (op != 0) pausa();
    }
}

// ============================================================================
//                             OPCIONES DE DOCENTES
// ============================================================================

// Registra al docente y le pide sus clases; debe quedar con al menos una
void MenuPrincipal::registrarDocente() {
    cout << "--- Registrar docente ---" << endl;
    string ced = Validador::leerCedula("Cedula: ");
    if (gestor.existeDocente(ced)) {   // se avisa antes de pedir el resto de datos
        cout << "[X] Ya existe un docente con esa cedula." << endl;
        return;
    }
    string nom = Validador::leerNombre("Nombre(s): ");
    string ape = Validador::leerNombre("Apellido(s): ");
    if (!gestor.registrarDocente(ced, nom, ape)) {
        mostrarResultado(false);
        return;
    }
    mostrarResultado(true);

    int clases = 0;
    bool otra = true;
    while (otra) {
        cout << endl;
        mostrarBloques();
        int bloque = Validador::leerEntero("Bloque (1-7): ", 1, 7);
        string materia = Validador::leerMateria("Materia: ");
        string aula = Validador::leerAula("Aula (ej. A-204): ");
        bool ok = gestor.asignarClase(ced, bloque, materia, aula);
        mostrarResultado(ok);
        if (ok) clases++;
        otra = Validador::leerSiNo(clases == 0 ? "Debe tener al menos una clase. Intentar de nuevo? (S/N): "
                                               : "Agregar otra clase? (S/N): ");
    }
    if (clases == 0) {   // sin ninguna clase valida, el registro se cancela
        gestor.eliminarDocente(ced);
        cout << "[X] Registro cancelado: el docente no tiene ninguna clase." << endl;
    }
    guardar();
}

void MenuPrincipal::asignarClase() {
    cout << "--- Asignar clase ---" << endl;
    string ced = pedirCedulaExistente();
    if (ced == "") return;
    cout << "Clases actuales:" << endl << *gestor.buscarDocente(ced) << endl << endl;
    mostrarBloques();
    int bloque = Validador::leerEntero("Bloque (1-7): ", 1, 7);
    string materia = Validador::leerMateria("Materia: ");
    string aula = Validador::leerAula("Aula (ej. A-204): ");
    bool ok = gestor.asignarClase(ced, bloque, materia, aula);
    mostrarResultado(ok);
    if (ok) guardar();
}

void MenuPrincipal::retirarClase() {
    cout << "--- Retirar clase ---" << endl;
    string ced = pedirCedulaExistente();
    if (ced == "") return;
    cout << *gestor.buscarDocente(ced) << endl;
    int bloque = Validador::leerEntero("Bloque a retirar (1-7): ", 1, 7);
    bool ok = gestor.retirarClase(ced, bloque);
    mostrarResultado(ok);
    if (ok) guardar();
}

// Busca con hash (cedula -> docente)
void MenuPrincipal::buscarDocente() {
    cout << "--- Buscar docente ---" << endl;
    string ced = Validador::leerCedula("Cedula: ");
    Docente* d = gestor.buscarDocente(ced);
    if (d == nullptr) cout << "[X] No existe un docente con esa cedula." << endl;
    else cout << *d << endl;
}

void MenuPrincipal::eliminarDocente() {
    cout << "--- Eliminar docente ---" << endl;
    string ced = pedirCedulaExistente();
    if (ced == "") return;
    cout << *gestor.buscarDocente(ced) << endl;
    if (!Validador::leerSiNo("Se borraran tambien sus asistencias. Confirmar? (S/N): ")) {
        cout << "Operacion cancelada." << endl;
        return;
    }
    mostrarResultado(gestor.eliminarDocente(ced));
    guardar();
}

// ============================================================================
//                            OPCIONES DE ASISTENCIA
// ============================================================================

// La fecha siempre es la de hoy (reloj de la computadora); la hora se escribe o se toma del reloj
void MenuPrincipal::marcar(bool esEntrada) {
    cout << (esEntrada ? "--- Marcar entrada ---" : "--- Marcar salida ---") << endl;
    string ced = pedirCedulaExistente();
    if (ced == "") return;
    string hoy = Validador::fechaHoy();
    cout << "Fecha: " << hoy << " (" << Validador::nombreDia(hoy) << ")" << endl;
    Hora h = Validador::leerHoraOActual("Hora (HH:MM, Enter = hora actual): ");
    bool ok = esEntrada ? gestor.marcarEntrada(ced, h) : gestor.marcarSalida(ced, h);
    mostrarResultado(ok);
    if (ok) guardar();
}

// ============================================================================
//                              OPCIONES DEL MAPA
// ============================================================================

void MenuPrincipal::agregarLugar() {
    cout << "--- Agregar lugar ---" << endl;
    bool ok = gestor.agregarLugar(Validador::leerLugar("Nombre (ej. A-305, AUDITORIO): "));
    mostrarResultado(ok);
    if (ok) guardar();
}

void MenuPrincipal::conectarLugares() {
    cout << "--- Conectar lugares ---" << endl;
    string a = Validador::leerLugar("Lugar 1: ");
    string b = Validador::leerLugar("Lugar 2: ");
    int metros = Validador::leerEntero("Distancia en metros (1-5000): ", 1, MAX_METROS);
    bool ok = gestor.conectarLugares(a, b, metros);
    mostrarResultado(ok);
    if (ok) guardar();
}

void MenuPrincipal::rutaEntreLugares() {
    cout << "--- Ruta mas corta ---" << endl;
    string origen = Validador::leerTexto("Origen (Enter = " + gestor.getPuntoReferencial() + "): ");
    if (origen == "") origen = gestor.getPuntoReferencial();
    string destino = Validador::leerLugar("Destino: ");
    if (!gestor.mostrarRuta(origen, destino)) mostrarResultado(false);
}

void MenuPrincipal::rutaAulaDocente() {
    cout << "--- Ruta al aula de un docente ---" << endl;
    string ced = pedirCedulaExistente();
    if (ced == "") return;
    cout << *gestor.buscarDocente(ced) << endl;
    int bloque = Validador::leerEntero("Bloque de la clase (1-7): ", 1, 7);
    if (!gestor.rutaAlAulaDeDocente(ced, bloque)) mostrarResultado(false);
}

void MenuPrincipal::cambiarReferencia() {
    bool ok = gestor.cambiarPuntoReferencial(Validador::leerLugar("Nuevo punto referencial: "));
    mostrarResultado(ok);
    if (ok) guardar();
}

// ============================================================================
//                           OPCIONES DEL CALENDARIO
// ============================================================================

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

void MenuPrincipal::listarDiasLaborables() {
    cout << "--- Dias laborables entre dos fechas (maximo " << CalendarioLaboral::MAX_DIAS_RANGO << " dias) ---" << endl;
    Fecha inicio = Validador::leerFecha("Fecha inicial (AAAA-MM-DD): ");
    Fecha limite = inicio + (CalendarioLaboral::MAX_DIAS_RANGO - 1);   // contando ambas fechas
    Fecha fin = Validador::leerFechaFinal("Fecha final (AAAA-MM-DD): ", inicio, limite);
    cout << endl;
    CalendarioLaboral::mostrarDiasLaborables(inicio, fin);
}

// El dia de la fecha inicial es el dia fijo (2027-01-30 -> todos los dias 30)
void MenuPrincipal::generarFechasDiaFijo() {
    cout << "--- Fechas de un dia fijo del mes (maximo " << CalendarioLaboral::MAX_ANIOS_DIA_FIJO << " anios) ---" << endl;
    Fecha inicio = Validador::leerFecha("Fecha inicial (su dia es el dia fijo, AAAA-MM-DD): ");
    Fecha limite = inicio.sumarAnios(CalendarioLaboral::MAX_ANIOS_DIA_FIJO);
    Fecha fin = Validador::leerFechaFinal("Fecha final (AAAA-MM-DD): ", inicio, limite);
    cout << endl;
    CalendarioLaboral::mostrarFechasDiaFijo(inicio, fin);
}

// ============================================================================
//                                   AYUDAS
// ============================================================================

// Saludo segun la hora del reloj y aviso del calendario laboral:
//  - si hoy no es laborable, dice por que y cual es el siguiente dia laborable
//  - si hoy es laborable, dice cuantos dias faltan para el proximo feriado
void MenuPrincipal::saludar() {
    int horas = Hora::horaActual().getHoras();
    string saludo;
    if (horas < 12) saludo = "Buenos dias";          // 00:00 - 11:59
    else if (horas < 19) saludo = "Buenas tardes";   // 12:00 - 18:59
    else saludo = "Buenas noches";                   // 19:00 - 23:59
    cout << endl << "  " << saludo << "! Bienvenido al Control de Asistencia Docente." << endl;

    Fecha hoy = Fecha::hoy();
    if (!CalendarioLaboral::esLaborable(hoy)) {
        cout << "  Hoy no se registra asistencia (" << CalendarioLaboral::motivoNoLaborable(hoy) << ")." << endl;
        cout << "  El siguiente dia laborable es el " << CalendarioLaboral::siguienteLaborable(hoy).textoConDia()
             << "." << endl;
        return;
    }

    // Busca el proximo feriado dia por dia (como maximo un anio hacia adelante)
    Fecha dia = hoy + 1;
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

void MenuPrincipal::mostrarBloques() {
    cout << "Bloques:" << endl;
    for (int i = 1; i <= BloqueHorario::TOTAL_BLOQUES; i++)
        cout << "   " << BloqueHorario(i) << endl;
}

void MenuPrincipal::mostrarResultado(bool ok) {
    cout << (ok ? "[OK] " : "[X] ") << gestor.getMensaje() << endl;
}

void MenuPrincipal::guardar() {
    if (!gestor.guardarTodo()) cout << "[X] " << gestor.getMensaje() << endl;
}

string MenuPrincipal::pedirCedulaExistente() {
    string ced = Validador::leerCedula("Cedula del docente: ");
    if (!gestor.existeDocente(ced)) {
        cout << "[X] No existe un docente con esa cedula." << endl;
        return "";
    }
    return ced;
}

void MenuPrincipal::pausa() {
    Validador::leerTexto("\nPresione Enter para continuar...");
}
