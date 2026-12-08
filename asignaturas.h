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

// Calcula la nota definitiva: Parcial 1 x 25% + Parcial 2 x 25% + Seguimiento x 50%.
// Un corte sin nota (-1) cuenta como 0.
// Recibe: la matriz de notas y la fila. Retorna: la definitiva.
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

// Calcula que porcentaje de la asignatura ya fue evaluado (cortes con nota).
// Recibe: la matriz de notas y la fila. Retorna: el porcentaje (0 a 100).
int CalcularPorcentajeEvaluado(double notas[][CORTES], int fila)
{
    int porcentaje = 0;

    for (int j = 0; j < CORTES; j++)
    {
        if (notas[fila][j] != -1)
        {
            if (j == 0 || j == 1)
            {
                porcentaje = porcentaje + 25;
            }
            else
            {
                porcentaje = porcentaje + 50;
            }
        }
    }
    return porcentaje;
}

// Calcula que nota necesita el estudiante en los cortes que faltan para llegar a 3.0.
// Recibe: la matriz de notas y la fila. Retorna: la nota necesaria.
double CalcularNotaNecesaria(double notas[][CORTES], int fila)
{
    double acumulado = CalcularDefinitiva(notas, fila);
    double pesoFaltante = (100 - CalcularPorcentajeEvaluado(notas, fila)) / 100.0;
    double necesaria = (3 - acumulado) / pesoFaltante;
    return necesaria;
}

// Devuelve el estado segun la definitiva: Reprobada, Aprobada, Buena o Excelente.
// Recibe: la definitiva. Retorna: el estado como texto.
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

// Calcula el promedio del semestre del estudiante, ponderado por creditos.
// Recibe: los vectores de estudiante y creditos, la matriz, la cantidad y el usuario. Retorna: el promedio.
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

// Muestra los datos de una inscripcion: notas, definitiva, estado, promedio necesario y validacion.
// Recibe: los vectores de la asignatura, la matriz, el estado y la fila. No retorna.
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

    if (CalcularPorcentajeEvaluado(notas, fila) < 100)
    {
        MostrarResultadosTxt("Estado: ", "En curso");
    }
    else
    {
        MostrarResultadosTxt("Estado: ", ObtenerEstado(CalcularDefinitiva(notas, fila)));
    }
    if (CalcularPorcentajeEvaluado(notas, fila) < 100)
    {
        double necesaria = CalcularNotaNecesaria(notas, fila);
        if (necesaria <= 0)
        {
            MostrarResultadosTxt("Prom. necesario: ", "Ya gano");
        }
        else if (necesaria > 5)
        {
            MostrarResultadosTxt("Prom. necesario: ", "No alcanza");
        }
        else
        {
            MostrarResultadosDouble("Prom. necesario: ", necesaria);
        }
    }

    if (asigEstado[fila] == 0)
    {
        MostrarResultadosTxt("Validacion: ", "Pendiente");
    }
    else
    {
        MostrarResultadosTxt("Validacion: ", "Realizada");
    }
}

// Muestra el catalogo de asignaturas en una tabla con columnas separadas.
// Recibe: los vectores del catalogo y la cantidad. No retorna.
void MostrarCatalogoAsignatura(string catCodigo[], string catNombre[], int catCreditos[],
                               string catDocente[], int cantidadCat)
{
    MostrarTitulo("CATALOGO DE ASIGNATURAS");
    DibujarBorde("╰", "╯");

    DibujarBordeTabla("╭", "┬", "╮");
    cout << C_BORDE << "│ " << C_ACENTO << left << setw(9) << "Codigo";
    cout << C_BORDE << "│ " << C_ACENTO << setw(ANCHO - 36) << "Asignatura";
    cout << C_BORDE << "│ " << C_ACENTO << setw(4) << "Cr.";
    cout << C_BORDE << "│ " << C_ACENTO << setw(14) << "Docente";
    cout << C_BORDE << "│" << C_NORMAL << endl;
    DibujarBordeTabla("├", "┼", "┤");

    for (int i = 0; i < cantidadCat; i++)
    {
        cout << C_BORDE << "│ " << C_TEXTO << left << setw(9) << catCodigo[i];
        cout << C_BORDE << "│ " << C_TEXTO << setw(ANCHO - 36) << catNombre[i];
        cout << C_BORDE << "│ " << C_TEXTO << setw(4) << catCreditos[i];
        cout << C_BORDE << "│ " << C_TEXTO << setw(14) << catDocente[i];
        cout << C_BORDE << "│" << C_NORMAL << endl;
    }
    DibujarBordeTabla("╰", "┴", "╯");
}

// Registra una asignatura para el estudiante que inicio sesion.
// Las notas quedan en -1 (sin calificar) y la validacion en 0 (pendiente).
// Recibe: los vectores de asignaturas, la cantidad (por referencia) y el usuario actual. No retorna.
void RegistrarAsignatura(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                         double notas[][CORTES], int asigEstado[], int &cantidadAsig, string usuarioActual,
                         string catCodigo[], string catNombre[], int catCreditos[], string catDocente[], int cantidadCat, string asigDocente[])
{
    int pos;
    MostrarTitulo("INSCRIBIR ASIGNATURA");

    if (cantidadAsig == MAX_ASIGNATURAS)
    {
        LineaCentrada("[ERROR] LIMITE ALCANZADO", C_ERROR);
        LineaCentrada("No se pueden registrar mas asignaturas", C_TEXTO);
        DibujarBorde("╰", "╯");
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
                MostrarMensaje("[ERROR] Ya inscrita");
                Sleep(2000);
            }
        } while (posCat == -1 || pos != -1);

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

        LimpiarPantalla();
        DibujarBorde("╭", "╮");
        LineaCentrada("[OK] ASIGNATURA REGISTRADA", C_OK);
        LineaCentrada("Ya puede ingresar sus notas", C_TEXTO);
        DibujarBorde("╰", "╯");
        Sleep(4000);
    }
}

// Ordena las inscripciones de mayor a menor definitiva con el metodo burbuja.
// Cuando dos filas estan en mal orden, intercambia TODOS sus datos (vectores y notas).
// Recibe: los vectores de inscripciones, la matriz y la cantidad. No retorna.
void OrdenarPorDefinitiva(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                          string asigDocente[], double notas[][CORTES], int asigEstado[], int cantidadAsig)
{
    string auxTexto;
    int auxEntero;
    double auxNota;

    for (int i = 0; i < cantidadAsig - 1; i++)
    {
        for (int j = 0; j < cantidadAsig - 1 - i; j++)
        {
            // 1. COMPARAR: si la de arriba es menor, estan en mal orden
            if (CalcularDefinitiva(notas, j) < CalcularDefinitiva(notas, j + 1))
            {
                // 2. INTERCAMBIAR la fila j con la fila j + 1 (todos los datos)
                auxTexto = asigEstudiante[j];
                asigEstudiante[j] = asigEstudiante[j + 1];
                asigEstudiante[j + 1] = auxTexto;

                auxTexto = asigCodigo[j];
                asigCodigo[j] = asigCodigo[j + 1];
                asigCodigo[j + 1] = auxTexto;

                auxTexto = asigNombre[j];
                asigNombre[j] = asigNombre[j + 1];
                asigNombre[j + 1] = auxTexto;

                auxTexto = asigDocente[j];
                asigDocente[j] = asigDocente[j + 1];
                asigDocente[j + 1] = auxTexto;

                auxEntero = asigCreditos[j];
                asigCreditos[j] = asigCreditos[j + 1];
                asigCreditos[j + 1] = auxEntero;

                auxEntero = asigEstado[j];
                asigEstado[j] = asigEstado[j + 1];
                asigEstado[j + 1] = auxEntero;

                for (int k = 0; k < CORTES; k++)
                {
                    auxNota = notas[j][k];
                    notas[j][k] = notas[j + 1][k];
                    notas[j + 1][k] = auxNota;
                }
            }
        }
    }
}

// Muestra todas las asignaturas del estudiante que inicio sesion.
// Si no tiene ninguna, muestra un aviso.
// Recibe: los vectores de asignaturas, la cantidad y el usuario actual. No retorna.
void MostrarAsignatura(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                       double notas[][CORTES], int asigEstado[], int cantidadAsig, string usuarioActual, string asigDocente[])
{
    int contador = 0;
    OrdenarPorDefinitiva(asigEstudiante, asigCodigo, asigNombre, asigCreditos, asigDocente, notas, asigEstado, cantidadAsig);
    MostrarTitulo("MIS ASIGNATURAS");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigEstudiante[i] == usuarioActual)
        {
            MostrarFilaAsignatura(asigCodigo, asigNombre, asigCreditos, notas, asigEstado, i);

            contador = contador + 1;
            DibujarBorde("├", "┤");
        }
    }

    if (contador == 0)
    {
        LineaCentrada("SIN ASIGNATURAS REGISTRADAS", C_ACENTO);
        DibujarBorde("╰", "╯");
    }
    else
    {
        MostrarResultadosDouble("Prom. Semestre: ", CalcularPromedioSemestre(asigEstudiante, asigCreditos, notas, cantidadAsig, usuarioActual));
        DibujarBorde("╰", "╯");
    }

    Pausar();
}

// Muestra al docente las notas de todos los estudiantes inscritos en las asignaturas que dicta.
// Recibe: los vectores de inscripciones, la matriz, la cantidad, el vector de docentes y el usuario. No retorna.
void MostrarNotasEstudiantes(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                             double notas[][CORTES], int asigEstado[], int cantidadAsig, string asigDocente[], string usuarioActual)
{
    int contador = 0;
    MostrarTitulo("NOTAS DE ESTUDIANTES");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigDocente[i] == usuarioActual)
        {

            MostrarResultadosTxt("Estudiante: ", asigEstudiante[i]);
            MostrarFilaAsignatura(asigCodigo, asigNombre, asigCreditos, notas, asigEstado, i);
            DibujarBorde("├", "┤");
            contador = contador + 1;
        }
    }
    if (contador == 0)
    {
        LineaCentrada("SIN ASIGNATURAS REGISTRADAS", C_ACENTO);
        DibujarBorde("╰", "╯");
    }
    else
    {
        DibujarBorde("╰", "╯");
    }

    Pausar();
}

// Muestra estadisticas de las definitivas: cantidad, promedio, mayor, menor, aprobadas, reprobadas y en curso.
// Sirve para estudiante y docente: solo cambia el vector filtro (asigEstudiante o asigDocente).
// Recibe: los vectores de inscripciones, la matriz, la cantidad, el filtro y el usuario. No retorna.
void MostrarEstadisticas(string asigEstudiante[], string asigNombre[], double notas[][CORTES],
                         int cantidadAsig, string filtro[], string usuarioActual)
{
    int contador = 0, aprobadas = 0, reprobadas = 0, enCurso = 0;
    int posMayor = -1, posMenor = -1;
    double suma = 0, definitiva;

    MostrarTitulo("ESTADISTICAS");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (filtro[i] == usuarioActual)
        {
            definitiva = CalcularDefinitiva(notas, i);
            suma = suma + definitiva;
            contador = contador + 1;

            if (CalcularPorcentajeEvaluado(notas, i) < 100)
            {
                enCurso = enCurso + 1;
            }
            else if (definitiva >= 3)
            {
                aprobadas = aprobadas + 1;
            }
            else
            {
                reprobadas = reprobadas + 1;
            }

            if (posMayor == -1 || definitiva > CalcularDefinitiva(notas, posMayor))
            {
                posMayor = i;
            }
            if (posMenor == -1 || definitiva < CalcularDefinitiva(notas, posMenor))
            {
                posMenor = i;
            }
        }
    }

    if (contador == 0)
    {
        LineaCentrada("SIN ASIGNATURAS REGISTRADAS", C_ACENTO);
    }
    else
    {
        MostrarResultadosNumero("Inscripciones: ", contador);
        MostrarResultadosDouble("Promedio: ", suma / contador);
        MostrarResultadosNumero("Aprobadas: ", aprobadas);
        MostrarResultadosNumero("Reprobadas: ", reprobadas);
        MostrarResultadosNumero("En curso: ", enCurso);
        DibujarBorde("├", "┤");
        MostrarResultadosDouble("Mayor: ", CalcularDefinitiva(notas, posMayor));
        MostrarResultadosTxt("  Asignatura: ", asigNombre[posMayor]);
        if (asigEstudiante[posMayor] != usuarioActual)
        {
            MostrarResultadosTxt("  Estudiante: ", asigEstudiante[posMayor]);
        }
        DibujarBorde("├", "┤");
        MostrarResultadosDouble("Menor: ", CalcularDefinitiva(notas, posMenor));
        MostrarResultadosTxt("  Asignatura: ", asigNombre[posMenor]);
        if (asigEstudiante[posMenor] != usuarioActual)
        {
            MostrarResultadosTxt("  Estudiante: ", asigEstudiante[posMenor]);
        }
    }
    DibujarBorde("╰", "╯");
    Pausar();
}

// Guarda una nota en la columna del corte escogido (1 seguimiento, 2 parcial 1, 3 parcial 2).
// La usan el estudiante (IngresarNotas) y el docente (ValidarNotas) para no repetir el switch.
// Recibe: la matriz de notas, la fila, el tipo de nota y la nota. No retorna.
void GuardarNota(double notas[][CORTES], int fila, int tipoNota, double nota)
{
    switch (tipoNota)
    {
    case 1:
        notas[fila][2] = nota;
        break;
    case 2:
        notas[fila][0] = nota;
        break;
    case 3:
        notas[fila][1] = nota;
        break;
    }
}

// Muestra al docente las inscripciones pendientes; busca una por estudiante y codigo,
// y permite validarla (si tiene las 3 notas) o corregir una nota.
// Recibe: los vectores de inscripciones, la matriz, la cantidad, el vector de docentes y el usuario. No retorna.
void ValidarNotas(string asigEstudiante[], string asigCodigo[], string asigNombre[],
                  double notas[][CORTES], int asigEstado[], int cantidadAsig, string asigDocente[], string usuarioActual)
{
    int contador = 0;
    MostrarTitulo("VALIDAR NOTAS");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigEstado[i] == 0 && asigDocente[i] == usuarioActual)
        {
            MostrarResultadosTxt("Asignatura: ", asigNombre[i]);
            MostrarResultadosTxt("Estudiante: ", asigEstudiante[i]);
            MostrarResultadosTxt("Codigo: ", asigCodigo[i]);
            DibujarBorde("├", "┤");
            contador = contador + 1;
        }
    }

    if (contador == 0)
    {
        LineaCentrada("SIN NOTAS PENDIENTES", C_ACENTO);
        DibujarBorde("╰", "╯");
        Pausar();
    }
    else
    {
        string usuarioEst, codigo;
        DibujarBorde("╰", "╯");
        IngresarDatos("Usuario estudiante: ", usuarioEst);
        IngresarDatos("Codigo: ", codigo);
        int pos = BuscarAsignatura(asigEstudiante, asigCodigo, cantidadAsig, usuarioEst, codigo);

        if (pos == -1 || asigDocente[pos] != usuarioActual)
        {
            MostrarMensaje("[ERROR] No se encontro");
            Sleep(2000);
        }
        else
        {
            int accion, tipoNota;
            do
            {
                MostrarAccionDocente(accion);
            } while (accion < 0 || accion > 2);

            if (accion == 1)
            {
                if (notas[pos][0] == -1 || notas[pos][1] == -1 || notas[pos][2] == -1)
                {
                    MostrarMensaje("[ERROR] Faltan notas");
                }
                else
                {
                    asigEstado[pos] = 1;
                    MostrarMensaje("[OK] Notas validadas");
                }
                Sleep(2000);
            }
            else if (accion == 2)
            {
                do
                {
                    MostrarTipoNota(tipoNota);
                } while (tipoNota < 0 || tipoNota > 3);

                if (tipoNota != 0)
                {
                    GuardarNota(notas, pos, tipoNota, PedirNota("Nota corregida: "));
                    asigEstado[pos] = 0;
                    MostrarMensaje("[OK] Nota corregida");
                    Sleep(2000);
                }
            }
        }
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

    MostrarTitulo("CONSULTAR ASIGNATURA");
    DibujarBorde("╰", "╯");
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
        DibujarBorde("╭", "╮");
        MostrarFilaAsignatura(asigCodigo, asigNombre, asigCreditos, notas, asigEstado, pos);
        DibujarBorde("╰", "╯");
    }
    else
    {
        DibujarBorde("╭", "╮");
        LineaCentrada("NO SE ENCONTRO ASIGNATURA", C_ERROR);
        DibujarBorde("╰", "╯");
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
    MostrarTitulo("INGRESAR NOTA");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigEstudiante[i] == usuarioActual)
        {
            Linea(asigCodigo[i] + "  " + asigNombre[i], C_TEXTO);
        }
    }
    DibujarBorde("╰", "╯");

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
        DibujarBorde("╭", "╮");
        LineaCentrada("NO SE ENCONTRO ASIGNATURA", C_ERROR);
        DibujarBorde("╰", "╯");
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
            GuardarNota(notas, pos, tipoNota, nota);
            asigEstado[pos] = 0;
            MostrarMensaje("[OK] Nota guardada");
            Sleep(2000);
        }
    }
}

// Cancela una asignatura del estudiante si no tiene mas del 75% evaluado.
// Para eliminarla, corre una posicion hacia adelante todos los vectores y las filas de la matriz.
// Recibe: los vectores de inscripciones, la matriz, la cantidad (por referencia) y el usuario. No retorna.
void CancelarAsignatura(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                        string asigDocente[], double notas[][CORTES], int asigEstado[],
                        int &cantidadAsig, string usuarioActual)
{
    string codigo;
    int pos;

    MostrarTitulo("CANCELAR ASIGNATURA");
    for (int i = 0; i < cantidadAsig; i++)
    {
        if (asigEstudiante[i] == usuarioActual)
        {
            cout << C_BORDE << "│" << C_TEXTO << "  " << left << setw(ANCHO - 11) << (asigCodigo[i] + "  " + asigNombre[i]);
            cout << C_ACENTO << right << setw(3) << CalcularPorcentajeEvaluado(notas, i) << "%   ";
            cout << C_BORDE << "│" << C_NORMAL << endl;
        }
    }
    DibujarBorde("╰", "╯");

    IngresarDatos("Codigo a cancelar: ", codigo);
    pos = BuscarAsignatura(asigEstudiante, asigCodigo, cantidadAsig, usuarioActual, codigo);

    if (pos == -1)
    {
        MostrarMensaje("[ERROR] No se encontro");
    }
    else if (CalcularPorcentajeEvaluado(notas, pos) > 75)
    {
        MostrarMensaje("[ERROR] Mas del 75%");
    }
    else
    {
        // Eliminar: cada fila desde pos toma los datos de la fila siguiente
        for (int k = pos; k < cantidadAsig - 1; k++)
        {
            asigEstudiante[k] = asigEstudiante[k + 1];
            asigCodigo[k] = asigCodigo[k + 1];
            asigNombre[k] = asigNombre[k + 1];
            asigCreditos[k] = asigCreditos[k + 1];
            asigDocente[k] = asigDocente[k + 1];
            asigEstado[k] = asigEstado[k + 1];
            for (int j = 0; j < CORTES; j++)
            {
                notas[k][j] = notas[k + 1][j];
            }
        }
        cantidadAsig = cantidadAsig - 1;
        MostrarMensaje("[OK] Asig. cancelada");
    }
    Sleep(2000);
}