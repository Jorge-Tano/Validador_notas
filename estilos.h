/*Aqui estaran todos lo que tendria que ver con estilos para el proyecto*/
#include <string>
#include <iostream>
// exporte esta libleria para simular un cambio de pagina, al utilizar cls en algunos componentes
#include <cstdlib>
// exporte esta libleria para simular un tiempo de espera con Sleep
#include <windows.h>
// exporte esta libleria para rellenar con espacios blancos y asi no queden estructuras desfazadas
#include <iomanip>
// exporte esta libreria para leer teclas sin mostrarlas, con _getch
#include <conio.h>

// Valor que activa los colores RGB (codigos ANSI) en la consola de Windows
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

using namespace std;

// ===== PALETA POLI (colores RGB con codigos ANSI) =====
// 38;2;R;G;B = color de la letra     48;2;R;G;B = color del fondo
const string C_FONDO = "\x1b[48;2;30;90;54m";                     // fondo verde medio
const string C_TEXTO = "\x1b[38;2;255;255;255m";                  // letra blanca
const string C_BORDE = "\x1b[38;2;111;191;138m";                  // bordes verde claro
const string C_ACENTO = "\x1b[38;2;245;196;0m";                   // amarillo Poli
const string C_ERROR = "\x1b[38;2;255;180;168m";                  // rojo suave
const string C_OK = "\x1b[38;2;185;246;202m";                     // verde menta
const string C_BARRA = "\x1b[48;2;245;196;0m\x1b[38;2;30;90;54m"; // barra del titulo: fondo amarillo, letra verde
const string C_SELECCION = "\x1b[48;2;46;125;79m";                // fondo de la opcion resaltada
const string C_NORMAL = C_FONDO + C_TEXTO;                        // volver a lo normal: fondo verde y letra blanca
const string C_PARPADEO = "\x1b[5m";                              // lo que sigue parpadea
const string C_SIN_PARPADEO = "\x1b[25m";                         // deja de parpadear

// Muestra una pregunta para el usuario: una flecha amarilla que parpadea y la etiqueta en blanco.
// Recibe: la etiqueta de la pregunta (por ejemplo "Usuario: "). No retorna.
void MostrarPregunta(string etiqueta)
{
    cout << C_ACENTO << "  " << C_PARPADEO << ">" << C_SIN_PARPADEO << " " << C_TEXTO << etiqueta;
}

// Ancho total de los cuadros (incluidos los dos bordes).
// Si se cambia este numero, todas las pantallas se ajustan solas.
const int ANCHO = 60;

// Configura la consola: titulo, caracteres especiales (UTF-8), colores RGB y tamano.
// Recibe: nada. No retorna.
void ConfigurarConsola()
{
    SetConsoleTitleA("Validador de Notas");

    SetConsoleOutputCP(CP_UTF8);

    HANDLE pantalla = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo;
    GetConsoleMode(pantalla, &modo);
    SetConsoleMode(pantalla, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    system("mode con: cols=62 lines=40");
}

// Dibuja una linea con texto alineado a la izquierda, entre bordes, del ancho de ANCHO.
// Ejemplo: Linea("1. Iniciar sesion", C_TEXTO)  ->  │  1. Iniciar sesion           │
// Recibe: el texto y el color del texto. No retorna.
void Linea(string texto, string color)
{
    cout << C_BORDE << "│" << color << "  " << left << setw(ANCHO - 4) << texto;
    cout << C_NORMAL << C_BORDE << "│" << C_NORMAL << endl;
}

// Dibuja una linea con el texto centrado, entre bordes, del ancho de ANCHO.
// Ejemplo: LineaCentrada("MENU PRINCIPAL", C_ACENTO)  ->  │      MENU PRINCIPAL      │
// Recibe: el texto y el color del texto. No retorna.
void LineaCentrada(string texto, string color)
{
    int espacio = ANCHO - 2;                            // lo que hay entre los dos bordes
    int izquierda = (espacio - texto.length()) / 2;     // espacios antes del texto
    int derecha = espacio - texto.length() - izquierda; // espacios despues del texto

    cout << C_BORDE << "│" << color;
    for (int i = 0; i < izquierda; i++)
    {
        cout << " ";
    }
    cout << texto;
    for (int i = 0; i < derecha; i++)
    {
        cout << " ";
    }
    cout << C_NORMAL << C_BORDE << "│" << C_NORMAL << endl;
}

// Limpia la pantalla dejando todo el fondo en verde Poli.
// Reemplaza a system("cls"), que limpia con fondo negro.
// Recibe: nada. No retorna.
void LimpiarPantalla()
{
    cout << C_NORMAL;  // 1. pone el marcador en fondo verde y letra blanca
    cout << "\x1b[2J"; // 2. borra toda la pantalla, pintandola con ese fondo
    cout << "\x1b[3J"; // 3. borra tambien lo que quedo arriba (al subir con el mouse)
    cout << "\x1b[H";  // 4. pone el cursor arriba a la izquierda
}

// Dibuja una linea de borde del ancho de ANCHO, con las esquinas que se le pidan.
// Ejemplo: DibujarBorde("╭", "╮") dibuja  ╭──────────╮
// Recibe: la esquina izquierda y la esquina derecha. No retorna.
void DibujarBorde(string izquierda, string derecha)
{
    cout << C_BORDE << izquierda;
    for (int i = 0; i < ANCHO - 2; i++)
    {
        cout << "─";
    }
    cout << derecha << C_NORMAL << endl;
}

// Dibuja una linea horizontal de la tabla del catalogo, con un cruce entre cada columna.
// Ejemplo: DibujarBordeTabla("├", "┼", "┤")  ->  ├──────┼──────┼───┼─────┤
// Recibe: la esquina izquierda, el cruce del medio y la esquina derecha. No retorna.
void DibujarBordeTabla(string izquierda, string medio, string derecha)
{
    cout << C_BORDE << izquierda;
    for (int i = 0; i < 10; i++) // columna Codigo
    {
        cout << "─";
    }
    cout << medio;
    for (int i = 0; i < ANCHO - 35; i++) // columna Asignatura
    {
        cout << "─";
    }
    cout << medio;
    for (int i = 0; i < 5; i++) // columna Creditos
    {
        cout << "─";
    }
    cout << medio;
    for (int i = 0; i < 15; i++) // columna Docente
    {
        cout << "─";
    }
    cout << derecha << C_NORMAL << endl;
}