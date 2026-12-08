#include "estilos.h"

// Verifica que la contrasena cumpla las reglas.
// Recibe: la contrasena. Retorna: true si cumple, false si no.
bool ValidarContrasena(string contrasena)
{
    bool largoValido = false;
    bool tieneMayuscula = false;
    bool tieneMinuscula = false;
    bool tieneNumero = false;

    if (contrasena.length() >= 8)
    {
        largoValido = true;
    }
    for (int i = 0; i < contrasena.length(); i++)
    {
        if (contrasena[i] >= 'A' && contrasena[i] <= 'Z')
        {
            tieneMayuscula = true;
        }
        if (contrasena[i] >= 'a' && contrasena[i] <= 'z')
        {
            tieneMinuscula = true;
        }
        if (contrasena[i] >= '0' && contrasena[i] <= '9')
        {
            tieneNumero = true;
        }
    }

    return largoValido && tieneMayuscula && tieneMinuscula && tieneNumero;
}

// Preguntar al Profesor si es posible utilizarlo
// Lee un numero entero o decimal del teclado. Si se escribe algo que no es numero,
// limpia el error y retorna -1.
// Recibe: nada. Retorna: el numero leido, o -1 si no es valido.
double LeerOpcion()
{
    double opcion;
    cin >> opcion;
    if (cin.fail()) // ¿escribió algo que no es número?
    {
        cin.clear();            // 1) le quita a cin el "estado de error"
        cin.ignore(1000, '\n'); // 2) bota todo lo que escribió, hasta el Enter
        opcion = -1;            // 3) valor que no es ninguna opción
    }
    else
    {
        cin.ignore(); // todo bien: solo limpia el Enter, como antes
    }

    return opcion;
}

// Lee la contrasena tecla por tecla mostrando * en vez de las letras.
// Enter (13) termina; Backspace (8) borra el ultimo caracter.
// Recibe: la etiqueta a mostrar. Retorna: la contrasena escrita.
string LeerContrasena(string etiqueta)
{
    string contrasena = "";
    char tecla;
    cout << "| > " << etiqueta;
    tecla = _getch();
    while (tecla != 13)
    {
        if (tecla == 8)
        {
            if (contrasena.length() > 0)
            {
                contrasena = contrasena.substr(0, contrasena.length() - 1);
                cout << "\b \b";
            }
        }
        else
        {
            contrasena = contrasena + tecla;
            cout << "*";
        }
        tecla = _getch();
    }
    cout << endl;
    return contrasena;
}

// Limpia la pantalla y muestra el encabezado: nombre en barra amarilla y subtitulo centrado.
// Recibe: el subtitulo. No retorna.
void MostrarTitulo(string subtitulo)
{
    LimpiarPantalla();
    cout << endl;
    DibujarBorde("╭", "╮");
    LineaCentrada("VALIDADOR DE NOTAS - POLI", C_BARRA);
    DibujarBorde("├", "┤");
    LineaCentrada(subtitulo, C_ACENTO);
    DibujarBorde("├", "┤");
}

// Muestra un mensaje centrado en un cuadro.
// Si empieza por [ERROR] sale en rojo; si empieza por [OK], en verde menta.
// Recibe: el mensaje. No retorna.
void MostrarMensaje(string mensaje)
{
    string color = C_TEXTO;
    if (mensaje.substr(0, 7) == "[ERROR]")
    {
        color = C_ERROR;
    }
    else if (mensaje.substr(0, 4) == "[OK]")
    {
        color = C_OK;
    }

    DibujarBorde("╭", "╮");
    LineaCentrada(mensaje, color);
    DibujarBorde("╰", "╯");
}

// Muestra un mensaje y un numero dentro de un cuadro y espera 4 segundos.
// Recibe: el mensaje, el texto que acompana al numero y el numero. No retorna.
void MostrarMensajeConNumero(string mensaje, string texto2, int total)
{
    cout << "==========================================" << endl;
    cout << "|       " << mensaje << "        |" << endl;
    cout << "|       " << texto2 << total << "            |" << endl;
    cout << "==========================================" << endl;
    Sleep(4000);
}

// Muestra una linea con un rotulo y un texto, alineada al ancho del cuadro.
// Recibe: el rotulo y el texto. No retorna.
void MostrarResultadosTxt(string mensaje, string total)
{
    cout << "|  " << left << setw(18) << mensaje << setw(20) << total << "|" << endl;
}

// Muestra una linea con un rotulo y un numero entero, alineada al ancho del cuadro.
// Recibe: el rotulo y el numero. No retorna.
void MostrarResultadosNumero(string mensaje, int total)
{
    cout << "|  " << left << setw(18) << mensaje << setw(20) << total << "|" << endl;
}

// Muestra una linea con un rotulo y un numero decimal, alineada al ancho del cuadro.
// Recibe: el rotulo y el numero. No retorna.
void MostrarResultadosDouble(string mensaje, double total)
{
    cout << "|  " << left << setw(18) << mensaje << setw(20) << fixed << setprecision(2) << total << "|" << endl;
}

// Muestra el mensaje de cierre segun el caso: 1 sesion cerrada,
// 2 fin del programa, 3 cuenta bloqueada.
// Recibe: el tipo de mensaje (1, 2 o 3). No retorna.
void MostrarFin(int tipo)
{
    LimpiarPantalla();
    cout << "+----------------------------------------+" << endl;
    switch (tipo)
    {
    case 1:
        cout << "|            Sesion cerrada              |" << endl;
        cout << "|   Volviendo al menu principal...       |" << endl;
        break;
    case 2:
        cout << "|            GRACIAS POR USAR            |" << endl;
        cout << "|       VALIDADOR DE NOTAS - POLI        |" << endl;
        cout << "|----------------------------------------|" << endl;
        cout << "|    Autor: Jorge Eliecer Gomez Tano     |" << endl;
        break;

    case 3:
        cout << "|          [!] CUENTA BLOQUEADA          |" << endl;
        cout << "|   Supero los 3 intentos permitidos.    |" << endl;
        cout << "|   Comuniquese con el administrador.    |" << endl;
        break;
    }
    cout << "+----------------------------------------+" << endl;
}

// Detiene el programa hasta que la persona presione Enter.
// Recibe: nada. No retorna.
void Pausar()
{
    cout << "  Presione Enter para volver al menu principal...";
    cin.get();
}

// Muestra un aviso de opcion invalida y espera 4 segundos.
// Recibe: nada. No retorna.
void MostrarOpcionInvalida()
{
    LimpiarPantalla();
    cout << "+----------------------------------------+" << endl;
    cout << "|        [ERROR] OPCION INVALIDA         |" << endl;
    cout << "|       Digite una de las opciones       |" << endl;
    cout << "|        que aparecen en el menu.        |" << endl;
    cout << "+----------------------------------------+" << endl;
    Sleep(4000);
}

// Muestra una etiqueta y lee una linea de texto (permite espacios).
// Recibe: la etiqueta y la variable donde se guarda lo escrito (por referencia). No retorna.
void IngresarDatos(string etiqueta, string &respuesta)
{
    cout << "| > " << etiqueta;
    getline(cin, respuesta);
}

// Muestra el menu para escoger el tipo de registro y lee la opcion.
// Recibe: la variable del tipo (por referencia): 1 docente, 2 estudiante, 0 volver. No retorna.
void MostrarRegistrarse(int &tipo)
{
    MostrarTitulo("    REGISTRARSE   ");
    cout << "| Seleccione Tipo de Registro:           |" << endl;
    cout << "|  1. Docente                            |" << endl;
    cout << "|  2. Estudiante                         |" << endl;
    cout << "|  0. Menu Anterior                      |" << endl;
    cout << "------------------------------------------" << endl;
    cout << "|  Seleccione una opcion: ";
    tipo = LeerOpcion();
}

// Muestra el menu principal y lee la opcion escogida.
// Recibe: la variable de la opcion (por referencia). No retorna.
void MostrarMenu(int &opcion)
{
    MostrarTitulo("  MENU PRINCIPAL  ");
    cout << "|  1. Iniciar sesion                     |" << endl;
    cout << "|  2. Registrarte                        |" << endl;
    cout << "|  0. Salir                              |" << endl;
    cout << "------------------------------------------" << endl;
    cout << "|  Seleccione una opcion: ";
    opcion = LeerOpcion();
}

// Muestra el menu del estudiante y lee la opcion escogida.
// Recibe: la variable de la opcion (por referencia). No retorna.
void MostrarMenuEstudiante(int &opcionEstudiante)
{
    MostrarTitulo("  MENU ESTUDIANTE ");
    cout << "|  1. Registrar asignatura               |" << endl;
    cout << "|  2. Mis asignaturas                    |" << endl;
    cout << "|  3. Buscar asignatura                  |" << endl;
    cout << "|  4. Ingresar nota                      |" << endl;
    cout << "|  5. Cancelar Asignatura                |" << endl;
    cout << "|  6. Estadisticas                       |" << endl;
    cout << "|  0. Cerrar Sesion                      |" << endl;
    cout << "------------------------------------------" << endl;
    cout << "|  Seleccione una opcion: ";
    opcionEstudiante = LeerOpcion();
}

// Muestra el menu del docente y lee la opcion escogida.
// Recibe: la variable de la opcion (por referencia). No retorna.
void MostrarMenuDocente(int &opcionDocente)
{
    MostrarTitulo("   MENU DOCENTE   ");
    cout << "|  1. Ver notas de estudiantes           |" << endl;
    cout << "|  2. Validar notas                      |" << endl;
    cout << "|  3. Estadisticas                       |" << endl;
    cout << "|  0. Cerrar Sesion                      |" << endl;
    cout << "------------------------------------------" << endl;
    cout << "|  Seleccione una opcion: ";
    opcionDocente = LeerOpcion();
}

/* Muestra el menu de cortes y lee cual se escoge. Recibe: el tipo por referencia (1 seguimiento, 2 parcial 1, 3 parcial 2, 0 volver). No retorna. */
void MostrarTipoNota(int &tipo)
{
    MostrarTitulo("   TIPO DE NOTA   ");
    cout << "| Seleccione Tipo de Nota:               |" << endl;
    cout << "|  1. Seguimiento                        |" << endl;
    cout << "|  2. Parcial 1                          |" << endl;
    cout << "|  3. Parcial 2                          |" << endl;
    cout << "|  0. Menu Anterior                      |" << endl;
    cout << "------------------------------------------" << endl;
    cout << "|  Seleccione una opcion: ";
    tipo = LeerOpcion();
}

/* Pide una nota hasta que este entre 0.0 y 5.0 (con LeerOpcion, tambien rechaza letras).
   Recibe: el texto que se muestra al pedirla. Retorna: la nota valida. */
double PedirNota(string etiqueta)
{
    double nota;
    do
    {
        cout << "| > " << etiqueta;
        nota = LeerOpcion();
        if (nota < 0 || nota > 5)
        {
            MostrarMensaje("[ERROR] Nota 0.0 a 5.0 ");
            Sleep(3000);
        }
    } while (nota < 0 || nota > 5);
    return nota;
}