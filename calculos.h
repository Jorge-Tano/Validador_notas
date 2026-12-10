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