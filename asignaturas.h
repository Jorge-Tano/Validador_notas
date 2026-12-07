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

double CalcularPromedioSemestre(string asigEstudiante[], int asigCreditos[], double notas[][CORTES], int cantidadAsig, string usuarioActual)
{
    double suma = 0, promedio = 0;
    int totalCreditos = 0;
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigEstudiante[i] == usuarioActual)
        {
            suma = suma + CalcularDefinitiva(notas, i) * asigCreditos[i];
            totalCreditos = totalCreditos + asigCreditos[i];
        }
    }
    if (totalCreditos > 0)
    {
        promedio = suma / totalCreditos;
    }
    return promedio;
}

void MostrarFilaAsignatura(string asigCodigo[], string asigNombre[], int asigCreditos[],
                           double notas[][CORTES], int asigEstado[], int fila)
{
    MostrarResultadosTxt("Asignatura: ", asigNombre[fila]);
    MostrarResultadosTxt("Codigo: ", asigCodigo[fila]);
    MostrarResultadosNumero("Creditos: ", asigCreditos[fila]);
    if (notas[fila][0] != -1)
    {
        MostrarResultadosDouble("Parcial 1, 25%: ", notas[fila][0]);
    }
    if (notas[fila][1] != -1)
    {
        MostrarResultadosDouble("Parcial 2, 25%: ", notas[fila][1]);
    }
    if (notas[fila][2] != -1)
    {
        MostrarResultadosDouble("Seguimiento 50%: ", notas[fila][2]);
    }
    MostrarResultadosDouble("Nota Definitiva: ", CalcularDefinitiva(notas, fila));
    MostrarResultadosTxt("Estado: ", ObtenerEstado(CalcularDefinitiva(notas, fila)));

    if (asigEstado[fila] == 0)
    {
        MostrarResultadosTxt("Validacion: ", "Pendiente");
    }
    else
    {
        MostrarResultadosTxt("Validacion: ", "Realizada");
    }
}

void MostrarCatalogoAsignatura(string catCodigo[], string catNombre[], int catCreditos[],
                               string catDocente[], int cantidadCat)
{
    MostrarTitulo("CATAL. ASIGNATURA ");
    cout << "|" << left << setw(9) << "Codigo" << setw(20) << "Asignatura"
         << setw(4) << "Cr." << setw(7) << "Docente" << "|" << endl;
    cout << "------------------------------------------" << endl;

    for (int i = 0; i < cantidadCat; i++)
    {
        cout << "|" << left << setw(9) << catCodigo[i] << setw(20) << catNombre[i]
             << setw(4) << catCreditos[i] << setw(7) << catDocente[i] << "|" << endl;
    }
    cout << "------------------------------------------" << endl;
}

// Registra una asignatura para el estudiante que inicio sesion.
// Las notas quedan en -1 (sin calificar) y la validacion en 0 (pendiente).
// Recibe: los vectores de asignaturas, la cantidad (por referencia) y el usuario actual. No retorna.
void RegistrarAsignatura(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                         double notas[][CORTES], int asigEstado[], int &cantidadAsig, string usuarioActual,
                         string catCodigo[], string catNombre[], int catCreditos[], string catDocente[], int cantidadCat, string asigDocente[])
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
        string codigo;
        int posCat;

        MostrarCatalogoAsignatura(catCodigo, catNombre, catCreditos, catDocente, cantidadCat);
        do
        {
            IngresarDatos("Codigo a inscribir: ", codigo);

            posCat = BuscarDato(catCodigo, cantidadCat, codigo);
            pos = BuscarAsignatura(asigEstudiante, asigCodigo, cantidadAsig, usuarioActual, codigo);

            if (posCat == -1)
            {
                MostrarMensaje("[ERROR] Codigo invalido");
                Sleep(2000);
            }
            else if (pos != -1)
            {
                MostrarMensaje("[ERROR] Ya inscrita    ");
                Sleep(2000);
            }
        } while (posCat == -1 || pos  != -1);

        asigCodigo[cantidadAsig] = catCodigo[posCat];
        asigNombre[cantidadAsig] = catNombre[posCat];
        asigCreditos[cantidadAsig] = catCreditos[posCat];
        asigDocente[cantidadAsig] = catDocente[posCat];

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
            MostrarFilaAsignatura(asigCodigo, asigNombre, asigCreditos, notas, asigEstado, i);

            contador = contador + 1;
            cout << "------------------------------------------" << endl;
        }
    }

    if (contador == 0)
    {
        cout << "|      SIN ASIGNATURAS REGISTRADAS       |" << endl;
        cout << "------------------------------------------" << endl;
    }
    else
    {
        MostrarResultadosDouble("Prom. Semestre: ", CalcularPromedioSemestre(asigEstudiante, asigCreditos, notas, cantidadAsig, usuarioActual));
        cout << "------------------------------------------" << endl;
    }

    Pausar();
}

void MostrarNotasEstudiantes(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                             double notas[][CORTES], int asigEstado[], int cantidadAsig)
{
    MostrarTitulo(" NOTAS ESTUDIANTES");
    for (int i = 0; i < cantidadAsig; i++)
    {
        MostrarResultadosTxt("Estudiante: ", asigEstudiante[i]);
        MostrarFilaAsignatura(asigCodigo, asigNombre, asigCreditos, notas, asigEstado, i);
        cout << "------------------------------------------" << endl;
    }

    if (cantidadAsig == 0)
    {
        cout << "|      SIN ASIGNATURAS REGISTRADAS       |" << endl;
        cout << "------------------------------------------" << endl;
    }

    Pausar();
}

void ValidarNotas(string asigEstudiante[], string asigCodigo[], string asigNombre[],
                  double notas[][CORTES], int asigEstado[], int cantidadAsig)
{
    int contador = 0;
    MostrarTitulo("  VALIDAR NOTAS   ");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigEstado[i] == 0)
        {
            MostrarResultadosTxt("Asignatura: ", asigNombre[i]);
            MostrarResultadosTxt("Estudiante: ", asigEstudiante[i]);
            MostrarResultadosTxt("Codigo: ", asigCodigo[i]);
            cout << "------------------------------------------" << endl;
            contador = contador + 1;
        }
    }

    if (contador == 0)
    {
        cout << "|          SIN NOTAS PENDIENTES          |" << endl;
        cout << "------------------------------------------" << endl;
        Pausar();
    }
    else
    {
        string usuarioEst, codigo;
        IngresarDatos("Usuario estudiante: ", usuarioEst);
        IngresarDatos("Codigo: ", codigo);
        int pos = BuscarAsignatura(asigEstudiante, asigCodigo, cantidadAsig, usuarioEst, codigo);

        if (pos == -1)
        {
            MostrarMensaje("[ERROR] No se encontro ");
        }
        else if (notas[pos][0] == -1 || notas[pos][1] == -1 || notas[pos][2] == -1)
        {
            MostrarMensaje("[ERROR] Faltan notas   ");
        }
        else
        {
            asigEstado[pos] = 1;
            MostrarMensaje("[OK] Notas validadas   ");
        }
        Sleep(2000);
    }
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
        MostrarFilaAsignatura(asigCodigo, asigNombre, asigCreditos, notas, asigEstado, pos);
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
