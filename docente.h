#include "asignaturas.h"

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