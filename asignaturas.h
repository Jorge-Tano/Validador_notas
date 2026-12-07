#include "registros.h"

const int MAX_ASIGNATURAS = 20;
const int CORTES = 3;

// Busca una asignatura de un estudiante por su codigo (deben coincidir los dos).
// Recibe: los vectores de estudiante y codigo, la cantidad, el usuario y el codigo.
// Retorna: la posicion de la asignatura, o -1 si no existe.
int BuscarAsignatura(string asigEstudiante[], string asigCodigo[], int cantidadAsig, string usuario, string codigo)
{
    int i = 0;
    int pos = -1;
    while (i < cantidadAsig && pos == -1)
    {
        if (asigEstudiante[i] == usuario && asigCodigo[i] == codigo)
        {
            pos = i;
        }
        i += 1;
    }
    return pos;
}

double CalcularDefinitiva(double notas[][CORTES], int fila)
{
    double definitiva = 0;
    double nota;

    for (int j = 0; j < CORTES; j++)
    {
        nota = notas[fila][j];

        if (nota == -1)
        {
            nota = 0;
        }

        if (j == 0 || j == 1)
        {
            definitiva = definitiva + nota * 0.25;
        }
        else
        {
            definitiva = definitiva + nota * 0.5;
        }
    }

    return definitiva;
}

string ObtenerEstado(double definitiva)
{
    string estado;

    if (definitiva < 3)
    {
        estado = "Reprobada";
    }
    else if (definitiva < 4)
    {
        estado = "Aprobada";
    }
    else if (definitiva < 4.6)
    {
        estado = "Buena";
    }
    else
    {
        estado = "Excelente";
    }

    return estado;
}

// Registra una asignatura para el estudiante que inicio sesion.
// Valida que haya espacio, que el codigo no se repita y que los creditos sean mayores que 0.
// Las notas quedan en -1 (sin calificar) y la validacion en 0 (pendiente).
// Recibe: los vectores de asignaturas, la cantidad (por referencia) y el usuario actual. No retorna.
void RegistrarAsignatura(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                         double notas[][CORTES], int asigEstado[], int &cantidadAsig, string usuarioActual)
{
    int pos;
    MostrarTitulo("NUEVA ASIGNATURA  ");

    if (cantidadAsig == MAX_ASIGNATURAS)
    {
        cout << "==========================================" << endl;
        cout << "|        [ERROR] LIMITE ALCANZADO        |" << endl;
        cout << "|       No se pueden registrar mas       |" << endl;
        cout << "|              asignaturas               |" << endl;
        cout << "==========================================" << endl;
        Sleep(4000);
    }
    else
    {
        do
        {
            IngresarDatos("Codigo: ", asigCodigo[cantidadAsig]);
            pos = BuscarAsignatura(asigEstudiante, asigCodigo, cantidadAsig, usuarioActual, asigCodigo[cantidadAsig]);
            if (pos != -1)
            {
                system("cls");
                cout << "==========================================" << endl;
                cout << "|    [ERROR] Asignatura ya registrada    |" << endl;
                cout << "|      Ingrese un codigo diferente       |" << endl;
                cout << "==========================================" << endl;
                Sleep(4000);
            }
        } while (pos != -1);

        IngresarDatos("Nombre: ", asigNombre[cantidadAsig]);

        do
        {
            cout << "| > Creditos: ";
            asigCreditos[cantidadAsig] = LeerOpcion();
            if (asigCreditos[cantidadAsig] <= 0)
            {
                cout << "==========================================" << endl;
                cout << "|       [ERROR] Creditos invalidos       |" << endl;
                cout << "|        Deben ser mayores que 0         |" << endl;
                cout << "==========================================" << endl;
                Sleep(4000);
            }
        } while (asigCreditos[cantidadAsig] <= 0);

        asigEstudiante[cantidadAsig] = usuarioActual;
        for (int j = 0; j < CORTES; j++)
        {
            notas[cantidadAsig][j] = -1;
        }
        asigEstado[cantidadAsig] = 0;
        cantidadAsig = cantidadAsig + 1;

        system("cls");
        cout << "==========================================" << endl;
        cout << "|       [OK] ASIGNATURA REGISTRADA       |" << endl;
        cout << "|      Ya puede ingresar sus notas       |" << endl;
        cout << "==========================================" << endl;
        Sleep(4000);
    }
}

// Muestra todas las asignaturas del estudiante que inicio sesion.
// Si no tiene ninguna, muestra un aviso.
// Recibe: los vectores de asignaturas, la cantidad y el usuario actual. No retorna.
void MostrarAsignatura(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                       double notas[][CORTES], int asigEstado[], int cantidadAsig, string usuarioActual)
{
    int contador = 0;
    MostrarTitulo(" MIS ASIGNATURAS  ");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigEstudiante[i] == usuarioActual)
        {
            MostrarResultadosTxt("Asignatura: ", asigNombre[i]);
            MostrarResultadosTxt("Codigo: ", asigCodigo[i]);
            MostrarResultadosNumero("Creditos: ", asigCreditos[i]);
            if (notas[i][0] != -1)
            {
                MostrarResultadosDouble("Parcial 1, 25%: ", notas[i][0]);
            }
            if (notas[i][1] != -1)
            {
                MostrarResultadosDouble("Parcial 2, 25%: ", notas[i][1]);
            }
            if (notas[i][2] != -1)
            {
                MostrarResultadosDouble("Seguimiento 50%: ", notas[i][2]);
            }
            MostrarResultadosDouble("Nota Definitiva: ", CalcularDefinitiva(notas, i));
            MostrarResultadosTxt("Estado: ", ObtenerEstado(CalcularDefinitiva(notas, i)));

            if (asigEstado[i] == 0)
            {
                MostrarResultadosTxt("Validacion: ", "Pendiente");
            }
            else
            {
                MostrarResultadosTxt("Validacion: ", "Realizada");
            }
            contador = contador + 1;
            cout << "------------------------------------------" << endl;
        }
    }
    if (contador == 0)
    {
        cout << "|      SIN ASIGNATURAS REGISTRADAS       |" << endl;
        cout << "------------------------------------------" << endl;
    }
    Pausar();
}

// Busca una asignatura del estudiante por codigo o por nombre y muestra sus datos.
// Recibe: los vectores de asignaturas, la cantidad y el usuario actual. No retorna.
void ConsultarAsignatura(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                         double notas[][CORTES], int asigEstado[], int cantidadAsig, string usuarioActual)
{
    string buscador;
    int pos = -1;
    int i = 0;

    MostrarTitulo("BUSCAR ASIGNATURAS");
    IngresarDatos("Codigo o nombre: ", buscador);
    while (i < cantidadAsig && pos == -1)
    {
        if (asigEstudiante[i] == usuarioActual && (asigCodigo[i] == buscador || asigNombre[i] == buscador))
        {
            pos = i;
        }
        i += 1;
    }
    if (pos != -1)
    {
        MostrarResultadosTxt("Asignatura: ", asigNombre[pos]);
        MostrarResultadosTxt("Codigo: ", asigCodigo[pos]);
        MostrarResultadosNumero("Creditos: ", asigCreditos[pos]);
        if (notas[pos][0] != -1)
        {
            MostrarResultadosDouble("Parcial 1, 25%: ", notas[pos][0]);
        }
        if (notas[pos][1] != -1)
        {
            MostrarResultadosDouble("Parcial 2, 25%: ", notas[pos][1]);
        }
        if (notas[pos][2] != -1)
        {
            MostrarResultadosDouble("Seguimiento 50%: ", notas[pos][2]);
        }

        MostrarResultadosDouble("Nota Definitiva: ", CalcularDefinitiva(notas, pos));
        MostrarResultadosTxt("Estado: ", ObtenerEstado(CalcularDefinitiva(notas, pos)));

        if (asigEstado[pos] == 0)
        {
            MostrarResultadosTxt("Validacion: ", "Pendiente");
        }
        else
        {
            MostrarResultadosTxt("Validacion: ", "Realizada");
        }
        cout << "------------------------------------------" << endl;
    }
    else
    {
        cout << "|      NO SE ENCONTRO ASIGNATURA         |" << endl;
        cout << "------------------------------------------" << endl;
    }
    Pausar();
}

/* Muestra las asignaturas del estudiante, busca una por codigo o nombre y guarda la nota del corte que se escoja (1 seguimiento, 2 parcial 1, 3 parcial 2).
 Al cambiar una nota, la asignatura vuelve a quedar pendiente de validacion. Recibe: los vectores de asignaturas, la cantidad y el usuario actual. No retorna.*/
void IngresarNotas(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                   double notas[][CORTES], int asigEstado[],
                   int cantidadAsig, string usuarioActual)
{
    string buscador;
    int pos = -1, i = 0;
    int tipoNota;
    double nota;
    MostrarTitulo(" INGRESAR NOTA    ");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigEstudiante[i] == usuarioActual)
        {
            cout << "| " << asigCodigo[i] << "  " << asigNombre[i] << endl;
        }
    }

    IngresarDatos("Codigo o Nombre: ", buscador);
    while (i < cantidadAsig && pos == -1)
    {
        if (asigEstudiante[i] == usuarioActual && (asigCodigo[i] == buscador || asigNombre[i] == buscador))
        {
            pos = i;
        }
        i += 1;
    }

    if (pos == -1)
    {
        cout << "------------------------------------------" << endl;
        cout << "|      NO SE ENCONTRO ASIGNATURA         |" << endl;
        cout << "------------------------------------------" << endl;
        Sleep(2000);
    }
    else
    {
        do
        {
            MostrarTipoNota(tipoNota);
        } while (tipoNota < 0 || tipoNota > 3);

        if (tipoNota != 0)
        {
            nota = PedirNota("Por Favor Introduzca nota: ");
            switch (tipoNota)
            {
            case 1:
                notas[pos][2] = nota;
                break;
            case 2:
                notas[pos][0] = nota;
                break;
            case 3:
                notas[pos][1] = nota;
                break;
            }
            asigEstado[pos] = 0;
            MostrarMensaje("[OK] Nota guardada     ");
            Sleep(2000);
        }
    }
}
