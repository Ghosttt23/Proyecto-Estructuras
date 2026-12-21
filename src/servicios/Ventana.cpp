// ============================================================================
//  Ventana.cpp
//  Implementacion de la ventana con windows.h.
//  Las funciones "static" de este archivo son ayudas que solo se usan aqui.
//
//  COMO FUNCIONA:
//   1) mostrarGrafo guarda QUE se va a dibujar.
//   2) abrir() crea la ventana y espera los avisos de Windows (mensajes).
//   3) atender() responde a cada aviso: dibujar, tecla Esc o cerrar.
// ============================================================================
#include "servicios/Ventana.h"
#include "algoritmos/Grafo.h"
#include <windows.h>
#include <cmath>
#include <iostream>

// ---------------------------- Que se va a dibujar ----------------------------

static string tituloActual;
static string* nombres = nullptr;
static int n = 0;
static int** matriz = nullptr;      // metros entre i y j (0 = sin pasillo)
static int** marcas = nullptr;      // distinto de 0 si el pasillo es parte de la ruta
static string puntoReferencial;
static bool verMatriz = false;
static string unidad;               // "m" en el mapa del campus; "" = no se escribe el peso
static bool verHorario = false;     // true: se dibuja el horario en lugar del grafo
static BloqueHorario* bloques = nullptr;   // arreglo dinamico con las clases del horario
static int totalBloques = 0;

// ---------------------------- Colores ----------------------------

static const COLORREF BLANCO = RGB(255, 255, 255);
static const COLORREF NEGRO = RGB(30, 30, 30);
static const COLORREF GRIS = RGB(150, 160, 155);
static const COLORREF VERDE = RGB(222, 240, 230);
static const COLORREF VERDE_OSCURO = RGB(27, 107, 69);
static const COLORREF AMARILLO = RGB(255, 215, 107);
static const COLORREF ROJO = RGB(200, 30, 30);
static const COLORREF ROJO_CLARO = RGB(255, 214, 209);

// ---------------------------- Ayudas de dibujo ----------------------------

static int limitar(int valor, int minimo, int maximo) {
    if (valor < minimo) return minimo;
    return valor > maximo ? maximo : valor;
}

// Pasa el texto de la consola al formato de la ventana, para que salgan bien las tildes
static wstring aVentana(const string& texto) {
    if (texto == "") return L"";
    int largo = MultiByteToWideChar(GetConsoleCP(), 0, texto.c_str(), (int)texto.length(), nullptr, 0);
    wstring r(largo, L' ');
    MultiByteToWideChar(GetConsoleCP(), 0, texto.c_str(), (int)texto.length(), &r.front(), largo);
    return r;
}

// Cambia el tamanio de la letra; angulo 900 = texto hacia arriba (90 grados)
static void usarLetra(HDC dc, int alto, int angulo) {
    HFONT letra = CreateFontW(-alto, 0, angulo, angulo, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                              CLEARTYPE_QUALITY, 0, L"Segoe UI");
    DeleteObject(SelectObject(dc, letra));   // libera la letra anterior
}

static int anchoTexto(HDC dc, const string& texto) {
    wstring t = aVentana(texto);
    SIZE medida;
    GetTextExtentPoint32W(dc, t.c_str(), (int)t.length(), &medida);
    return medida.cx;
}

static int altoTexto(HDC dc) {
    TEXTMETRICW m;
    GetTextMetricsW(dc, &m);
    return m.tmHeight;
}

// Texto centrado en (x, y)
static void escribir(HDC dc, int x, int y, const string& texto, COLORREF color) {
    wstring t = aVentana(texto);
    SetTextColor(dc, color);
    SetTextAlign(dc, TA_CENTER | TA_TOP);
    TextOutW(dc, x, y - altoTexto(dc) / 2, t.c_str(), (int)t.length());
}

static void linea(HDC dc, int x1, int y1, int x2, int y2, int grosor, COLORREF color) {
    HPEN lapiz = CreatePen(PS_SOLID, grosor, color);
    HGDIOBJ anterior = SelectObject(dc, lapiz);
    MoveToEx(dc, x1, y1, nullptr);
    LineTo(dc, x2, y2);
    SelectObject(dc, anterior);
    DeleteObject(lapiz);
}

// Nodo: un ovalo con su texto adentro; (x, y) es el centro
static void nodo(HDC dc, int x, int y, int ancho, int alto, const string& texto, COLORREF fondo, COLORREF borde) {
    HPEN lapiz = CreatePen(PS_SOLID, 2, borde);
    HBRUSH brocha = CreateSolidBrush(fondo);
    HGDIOBJ lapizAnterior = SelectObject(dc, lapiz);
    HGDIOBJ brochaAnterior = SelectObject(dc, brocha);
    Ellipse(dc, x - ancho / 2, y - alto / 2, x + ancho / 2, y + alto / 2);
    SelectObject(dc, lapizAnterior);
    SelectObject(dc, brochaAnterior);
    DeleteObject(lapiz);
    DeleteObject(brocha);
    escribir(dc, x, y, texto, NEGRO);
}

// ---------------------------- Grafo y matriz ----------------------------

// true si algun pasillo marcado llega al lugar i
static bool estaEnLaRuta(int i) {
    for (int j = 0; j < n; j++)
        if (*(*(marcas + i) + j) != 0) return true;
    return false;
}

// Los lugares se reparten alrededor de un ovalo: al lugar i le toca el angulo
// i * 360 / n, y con coseno y seno salen su x y su y.
static void dibujarGrafoEn(HDC dc, int izquierda, int arriba, int ancho, int alto) {
    const double PI = 3.14159265358979;
    int letra = limitar(ancho / 62 < alto / 38 ? ancho / 62 : alto / 38, 8, 22);
    usarLetra(dc, letra, 0);
    int altoNodo = letra * 5 / 2;

    int masAncho = 0;   // el nombre mas largo, para que ningun nodo se salga
    for (int i = 0; i < n; i++)
        if (anchoTexto(dc, *(nombres + i)) > masAncho) masAncho = anchoTexto(dc, *(nombres + i));
    int radioX = ancho / 2 - masAncho / 2 - 2 * letra;
    int radioY = alto / 2 - altoNodo;

    int* x = new int[n];
    int* y = new int[n];
    for (int i = 0; i < n; i++) {
        double angulo = 2 * PI * i / n - PI / 2;   // el primero queda arriba
        *(x + i) = (int)(izquierda + ancho / 2 + radioX * cos(angulo));
        *(y + i) = (int)(arriba + alto / 2 + radioY * sin(angulo));
    }

    // Solo j > i, porque cada pasillo esta dos veces en la matriz.
    // vuelta 0: pasillos normales; vuelta 1: los de la ruta, para que queden encima
    for (int vuelta = 0; vuelta < 2; vuelta++)
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                bool marcado = *(*(marcas + i) + j) != 0;
                if (*(*(matriz + i) + j) == 0 || marcado != (vuelta == 1)) continue;
                linea(dc, *(x + i), *(y + i), *(x + j), *(y + j), marcado ? 5 : 2, marcado ? ROJO : GRIS);
            }
    // Los metros van a un tercio de la linea (en la mitad los tapan otros nodos)
    SetBkMode(dc, OPAQUE);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int metros = *(*(matriz + i) + j);
            if (metros == 0) continue;
            if (unidad == "") continue;   // grafo sin pesos (ej. el de NRCs)
            escribir(dc, (2 * *(x + i) + *(x + j)) / 3, (2 * *(y + i) + *(y + j)) / 3, to_string(metros) + " " + unidad,
                     *(*(marcas + i) + j) != 0 ? ROJO : NEGRO);
        }
    SetBkMode(dc, TRANSPARENT);

    for (int i = 0; i < n; i++) {
        bool enRuta = estaEnLaRuta(i);
        COLORREF fondo = *(nombres + i) == puntoReferencial ? AMARILLO : (enRuta ? ROJO_CLARO : VERDE);
        nodo(dc, *(x + i), *(y + i), anchoTexto(dc, *(nombres + i)) + 2 * letra, altoNodo, *(nombres + i),
             fondo, enRuta ? ROJO : VERDE_OSCURO);
    }
    delete[] x;
    delete[] y;
}

// Cuadricula de n x n. Crece sola si se agregan lugares al mapa.
static void dibujarMatrizEn(HDC dc, int izquierda, int arriba, int ancho, int alto) {
    int letra = limitar((ancho < alto ? ancho : alto) / (2 * n + 10), 7, 18);
    usarLetra(dc, letra, 0);
    int margen = 0;   // espacio para los nombres
    for (int i = 0; i < n; i++)
        if (anchoTexto(dc, *(nombres + i)) > margen) margen = anchoTexto(dc, *(nombres + i));
    margen += letra;
    int anchoCelda = limitar((ancho - margen - 10) / n, 4, 70);
    int altoCelda = limitar((alto - margen - 10) / n, 4, 45);
    int x0 = izquierda + margen, y0 = arriba + margen;

    HPEN lapiz = CreatePen(PS_SOLID, 1, GRIS);
    HBRUSH conPasillo = CreateSolidBrush(AMARILLO);
    HBRUSH sinPasillo = CreateSolidBrush(BLANCO);
    HGDIOBJ lapizAnterior = SelectObject(dc, lapiz);
    HGDIOBJ brochaAnterior = SelectObject(dc, sinPasillo);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int metros = *(*(matriz + i) + j);
            SelectObject(dc, metros == 0 ? sinPasillo : conPasillo);
            int x = x0 + j * anchoCelda, y = y0 + i * altoCelda;
            Rectangle(dc, x, y, x + anchoCelda + 1, y + altoCelda + 1);
            escribir(dc, x + anchoCelda / 2, y + altoCelda / 2, to_string(metros), metros == 0 ? GRIS : NEGRO);
        }
    SelectObject(dc, lapizAnterior);
    SelectObject(dc, brochaAnterior);
    DeleteObject(lapiz);
    DeleteObject(conPasillo);
    DeleteObject(sinPasillo);

    int mitadLetra = altoTexto(dc) / 2;
    SetTextColor(dc, NEGRO);
    SetTextAlign(dc, TA_RIGHT | TA_TOP);   // nombres de las filas
    for (int i = 0; i < n; i++) {
        wstring t = aVentana(*(nombres + i));
        TextOutW(dc, x0 - letra / 2, y0 + i * altoCelda + altoCelda / 2 - mitadLetra, t.c_str(), (int)t.length());
    }
    usarLetra(dc, letra, 900);
    SetTextAlign(dc, TA_LEFT | TA_TOP);    // nombres de las columnas, girados
    for (int i = 0; i < n; i++) {
        wstring t = aVentana(*(nombres + i));
        TextOutW(dc, x0 + i * anchoCelda + anchoCelda / 2 - mitadLetra, y0 - letra / 2, t.c_str(), (int)t.length());
    }
}

// ---------------------------- Horario semanal ----------------------------

// Un color por materia (indice = codigo de la asignatura - 1):
//   01 Liderazgo verde, 02 Cultura morado, 03 Metodos azul, 04 Estadistica rosa,
//   05 Modelos naranja, 06 Estructura cafe, 07 Ingles turquesa...
static const int TOTAL_COLORES = 10;
static COLORREF colorDeMateria(int i) {
    static const COLORREF colores[TOTAL_COLORES] = {
        RGB(130, 187, 112), RGB(160, 94, 214),  RGB(103, 166, 212), RGB(226, 99, 138),  RGB(226, 165, 88),
        RGB(200, 140, 108), RGB(86, 186, 176),  RGB(222, 200, 86),  RGB(140, 150, 222), RGB(222, 118, 92)};
    if (i < 0) i = -i;
    return *(colores + i % TOTAL_COLORES);
}

// Rectangulo relleno con borde
static void rectangulo(HDC dc, int x1, int y1, int x2, int y2, COLORREF fondo, COLORREF borde) {
    HPEN lapiz = CreatePen(PS_SOLID, 1, borde);
    HBRUSH brocha = CreateSolidBrush(fondo);
    HGDIOBJ lapizAnterior = SelectObject(dc, lapiz);
    HGDIOBJ brochaAnterior = SelectObject(dc, brocha);
    Rectangle(dc, x1, y1, x2, y2);
    SelectObject(dc, lapizAnterior);
    SelectObject(dc, brochaAnterior);
    DeleteObject(lapiz);
    DeleteObject(brocha);
}

// Texto que se parte en varias lineas dentro de un rectangulo (con "..." si no cabe)
static void escribirEnCaja(HDC dc, int x1, int y1, int x2, int y2, const string& texto, COLORREF color) {
    wstring t = aVentana(texto);
    RECT caja = {x1, y1, x2, y2};
    SetTextColor(dc, color);
    SetTextAlign(dc, TA_LEFT | TA_TOP);
    DrawTextW(dc, t.c_str(), (int)t.length(), &caja, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX);
}

static void usarLetraNegrita(HDC dc, int alto) {
    HFONT letra = CreateFontW(-alto, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    DeleteObject(SelectObject(dc, letra));
}

// Cuantos bloques hay en ese dia y franja, y en que posicion esta el bloque k entre ellos
static int bloquesEnCelda(int dia, Franja f) {
    int total = 0;
    for (int i = 0; i < totalBloques; i++)
        if ((*(bloques + i)).diaSemana == dia && (*(bloques + i)).franja == f) total++;
    return total;
}

static int posicionEnCelda(int k) {
    int pos = 0;
    for (int i = 0; i < k; i++)
        if ((*(bloques + i)).diaSemana == (*(bloques + k)).diaSemana && (*(bloques + i)).franja == (*(bloques + k)).franja)
            pos++;
    return pos;
}

// Columnas: lunes a viernes. Filas: una por hora, desde la primera franja
// con clases hasta la ultima (asi el horario queda compacto, como el de la ESPE).
static void dibujarHorarioEn(HDC dc, int izquierda, int arriba, int ancho, int alto) {
    int fMin = TOTAL_FRANJAS, fMax = 1;
    for (int i = 0; i < totalBloques; i++) {
        int f = (int)(*(bloques + i)).franja;
        if (f < fMin) fMin = f;
        if (f > fMax) fMax = f;
    }
    if (totalBloques == 0) { fMin = 1; fMax = TOTAL_FRANJAS; }
    int primeraHora = inicioDeFranja(franjaDesdeNumero(fMin)).getHoras();
    int horas = (fMax - fMin + 1) * DURACION_FRANJA / 60;

    int letra = limitar(ancho / 75 < alto / 30 ? ancho / 75 : alto / 30, 9, 18);
    usarLetra(dc, letra, 0);
    int margen = letra * 3;              // columna de las horas
    int cabecera = letra * 2;            // fila con los nombres de los dias
    int anchoDia = (ancho - margen) / DIAS_SEMANA_CLASE;
    int altoHora = (alto - cabecera) / horas;
    int x0 = izquierda + margen, y0 = arriba + cabecera;
    int xFin = x0 + anchoDia * DIAS_SEMANA_CLASE, yFin = y0 + altoHora * horas;

    // Nombres de los dias
    for (int d = 1; d <= DIAS_SEMANA_CLASE; d++)
        escribir(dc, x0 + (d - 1) * anchoDia + anchoDia / 2, arriba + cabecera / 2, nombreDiaSemana(d), NEGRO);

    // Lineas de cada hora (y punteadas cada media hora) con la hora a la izquierda
    const COLORREF GRIS_CLARO = RGB(225, 225, 225);
    for (int h = 0; h <= horas; h++) {
        int y = y0 + h * altoHora;
        linea(dc, izquierda, y, xFin, y, 1, GRIS_CLARO);
        if (h < horas) {
            HPEN punteado = CreatePen(PS_DOT, 1, GRIS_CLARO);
            HGDIOBJ anterior = SelectObject(dc, punteado);
            MoveToEx(dc, izquierda, y + altoHora / 2, nullptr);
            LineTo(dc, xFin, y + altoHora / 2);
            SelectObject(dc, anterior);
            DeleteObject(punteado);
            int hora = primeraHora + h;
            escribir(dc, izquierda + margen / 2, y + letra, (hora < 10 ? "0" : "") + to_string(hora), GRIS);
        }
    }
    linea(dc, x0, y0, x0, yFin, 1, GRIS_CLARO);

    // Bloques de cada clase
    int altoFranja = altoHora * DURACION_FRANJA / 60;
    for (int k = 0; k < totalBloques; k++) {
        const BloqueHorario& b = *(bloques + k);
        int enCelda = bloquesEnCelda(b.diaSemana, b.franja);
        int pos = posicionEnCelda(k);
        int xCelda = x0 + (b.diaSemana - 1) * anchoDia;
        int x1 = xCelda + pos * anchoDia / enCelda, x2 = xCelda + (pos + 1) * anchoDia / enCelda;
        int y1 = y0 + ((int)b.franja - fMin) * altoFranja, y2 = y1 + altoFranja;
        rectangulo(dc, x1, y1, x2 + 1, y2 + 1, colorDeMateria(b.color), BLANCO);

        int relleno = letra / 2;
        usarLetraNegrita(dc, letra);
        RECT medida = {x1 + relleno, y1 + relleno, x2 - relleno, y2 - relleno};
        wstring t = aVentana(b.titulo);
        int altoTitulo = DrawTextW(dc, t.c_str(), (int)t.length(), &medida, DT_WORDBREAK | DT_CALCRECT | DT_NOPREFIX);
        escribirEnCaja(dc, x1 + relleno, y1 + relleno, x2 - relleno, y2 - relleno, b.titulo, NEGRO);
        usarLetra(dc, letra * 9 / 10, 0);
        escribirEnCaja(dc, x1 + relleno, y1 + relleno + altoTitulo + 2, x2 - relleno, y2 - relleno, b.detalle, NEGRO);
    }
    usarLetra(dc, letra, 0);
}

// ---------------------------- Ventana ----------------------------

// Dibuja todo segun el tamanio actual de la ventana
static void dibujarTodo(HDC dc, int ancho, int alto) {
    SetBkMode(dc, TRANSPARENT);
    SetBkColor(dc, BLANCO);
    int letra = limitar(ancho / 45, 12, 24);
    int arriba = letra * 5 / 2;   // espacio del titulo
    usarLetra(dc, letra, 0);
    escribir(dc, ancho / 2, arriba / 2, tituloActual, NEGRO);
    alto -= arriba + 10;
    if (alto < 60 || ancho < 60) return;   // ventana demasiado pequenia

    if (verHorario) {
        dibujarHorarioEn(dc, 10, arriba, ancho - 20, alto);
    } else if (!verMatriz) {
        dibujarGrafoEn(dc, 0, arriba, ancho, alto);
    } else if (ancho >= alto) {            // ventana ancha: uno al lado del otro
        dibujarGrafoEn(dc, 0, arriba, ancho / 2, alto);
        dibujarMatrizEn(dc, ancho / 2 + 10, arriba, ancho / 2 - 10, alto);
    } else {                               // ventana alta: uno debajo del otro
        dibujarGrafoEn(dc, 0, arriba, ancho, alto / 2);
        dibujarMatrizEn(dc, 10, arriba + alto / 2, ancho - 10, alto / 2);
    }
}

// Windows llama a esta funcion cada vez que pasa algo en la ventana
static LRESULT CALLBACK atender(HWND ventana, UINT aviso, WPARAM w, LPARAM l) {
    switch (aviso) {
        case WM_PAINT: {   // hay que dibujar (al abrir y en cada cambio de tamanio)
            PAINTSTRUCT ps;
            HDC pantalla = BeginPaint(ventana, &ps);
            RECT r;
            GetClientRect(ventana, &r);
            // Se dibuja en una imagen en memoria y se copia de una vez, para que no parpadee
            HDC dc = CreateCompatibleDC(pantalla);
            HBITMAP imagen = CreateCompatibleBitmap(pantalla, r.right, r.bottom);
            HGDIOBJ imagenAnterior = SelectObject(dc, imagen);
            HGDIOBJ letraAnterior = GetCurrentObject(dc, OBJ_FONT);
            FillRect(dc, &r, (HBRUSH)GetStockObject(WHITE_BRUSH));
            dibujarTodo(dc, r.right, r.bottom);
            BitBlt(pantalla, 0, 0, r.right, r.bottom, dc, 0, 0, SRCCOPY);
            DeleteObject(SelectObject(dc, letraAnterior));
            SelectObject(dc, imagenAnterior);
            DeleteObject(imagen);
            DeleteDC(dc);
            EndPaint(ventana, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;   // el fondo ya se pinta en WM_PAINT
        case WM_KEYDOWN:
            if (w == VK_ESCAPE) DestroyWindow(ventana);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);   // termina el ciclo de abrir()
            return 0;
    }
    return DefWindowProcW(ventana, aviso, w, l);   // lo demas lo resuelve Windows
}

// Crea la ventana y espera hasta que el usuario la cierre
static bool abrir() {
    SetProcessDPIAware();   // para que no salga borrosa en pantallas con zoom
    WNDCLASSW clase = {};
    clase.style = CS_HREDRAW | CS_VREDRAW;   // redibujar toda la ventana si cambia el tamanio
    clase.lpfnWndProc = atender;
    clase.hInstance = GetModuleHandleW(nullptr);
    clase.hCursor = LoadCursor(nullptr, IDC_ARROW);
    clase.lpszClassName = L"VentanaEstructuras";
    RegisterClassW(&clase);   // desde la segunda vez ya esta registrada y no pasa nada

    int ancho = GetSystemMetrics(SM_CXSCREEN) * 3 / 4, alto = GetSystemMetrics(SM_CYSCREEN) * 3 / 4;
    HWND ventana = CreateWindowExW(WS_EX_TOPMOST, clase.lpszClassName, aVentana(tituloActual).c_str(),
                                   WS_OVERLAPPEDWINDOW, ancho / 6, alto / 8, ancho, alto,
                                   nullptr, nullptr, clase.hInstance, nullptr);
    if (ventana == nullptr) return false;
    cout << "(Se abrio una ventana con el dibujo. Cierrela con la X o Esc para continuar)" << endl;
    ShowWindow(ventana, SW_SHOWNORMAL);
    SetForegroundWindow(ventana);
    // Nace encima de la consola, pero despues se comporta como una ventana normal
    SetWindowPos(ventana, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

    MSG mensaje;
    while (GetMessageW(&mensaje, nullptr, 0, 0) > 0) {
        TranslateMessage(&mensaje);
        DispatchMessageW(&mensaje);   // llama a atender()
    }
    return true;
}

// Si los datos vienen de un archivo (la demo), no hay quien cierre la ventana
static bool hayUsuario() {
    return GetFileType(GetStdHandle(STD_INPUT_HANDLE)) == FILE_TYPE_CHAR;
}

// ---------------------------- Lo que usa el gestor ----------------------------

bool Ventana::mostrarGrafo(const ListaDoble<string>& lugares, const ListaDoble<Camino>& caminos,
                           const ListaDoble<Camino>& marcados, string referencia, string titulo, bool conMatriz,
                           string unidadPeso) {
    if (lugares.estaVacia() || !hayUsuario()) return false;
    tituloActual = titulo;
    verHorario = false;
    puntoReferencial = referencia;
    verMatriz = conMatriz;
    unidad = unidadPeso;
    n = lugares.getCantidad();
    nombres = lugaresEnArreglo(lugares);
    matriz = armarMatriz(nombres, n, caminos);    // la misma matriz que usa Dijkstra
    marcas = armarMatriz(nombres, n, marcados);   // otra igual, solo con los pasillos de la ruta
    bool ok = abrir();
    liberarMatriz(matriz, n);
    liberarMatriz(marcas, n);
    delete[] nombres;
    return ok;
}

bool Ventana::mostrarHorario(const ListaDoble<BloqueHorario>& lista, string titulo) {
    if (lista.estaVacia() || !hayUsuario()) return false;
    tituloActual = titulo;
    verHorario = true;
    totalBloques = lista.getCantidad();
    bloques = new BloqueHorario[totalBloques];
    int i = 0;
    lista.recorrerAdelante([&](const BloqueHorario& b) { *(bloques + i++) = b; });
    bool ok = abrir();
    delete[] bloques;
    bloques = nullptr;
    totalBloques = 0;
    verHorario = false;
    return ok;
}
