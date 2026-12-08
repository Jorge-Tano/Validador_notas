#include "datos.h"

/* Menu del estudiante: registrar, ver, buscar, ingresar notas, cancelar, estadisticas o cerrar sesion.
 Recibe: los vectores de asignaturas, la cantidad (por referencia) y el usuario actual. No retorna.*/
void MenuEstudiante(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                    double notas[][CORTES], int asigEstado[], int &cantidadAsig, string usuarioActual,
                    string catCodigo[], string catNombre[], int catCreditos[], string catDocente[], int cantidadCat, string asigDocente[])
{
    int opcionEstudiante;
    do
    {
        MostrarMenuEstudiante(opcionEstudiante);
        switch (opcionEstudiante)
        {
        case 1:
            RegistrarAsignatura(asigEstudiante, asigCodigo, asigNombre, asigCreditos, notas, asigEstado, cantidadAsig, usuarioActual,
                                catCodigo, catNombre, catCreditos, catDocente, cantidadCat, asigDocente);
            break;
        case 2:
            MostrarAsignatura(asigEstudiante, asigCodigo, asigNombre, asigCreditos, notas, asigEstado, cantidadAsig, usuarioActual, asigDocente);
            break;
        case 3:
            ConsultarAsignatura(asigEstudiante, asigCodigo, asigNombre, asigCreditos, notas, asigEstado, cantidadAsig, usuarioActual);
            break;
        case 4:
            IngresarNotas(asigEstudiante, asigCodigo, asigNombre, asigCreditos, notas, asigEstado, cantidadAsig, usuarioActual);
            break;
        case 5:
            CancelarAsignatura(asigEstudiante, asigCodigo, asigNombre, asigCreditos, asigDocente, notas, asigEstado, cantidadAsig, usuarioActual);
            break;
        case 6:
            MostrarEstadisticas(asigEstudiante, asigNombre, notas, cantidadAsig, asigEstudiante, usuarioActual);
            break;
        case 0:
            MostrarFin(1);
            Sleep(2000);
            break;
        default:
            MostrarOpcionInvalida();
            break;
        }
    } while (opcionEstudiante != 0);
}

// Menu del docente: ver notas de estudiantes, validar o corregir notas, estadisticas o cerrar sesion.
// Recibe: los vectores de inscripciones, la matriz, la cantidad, el usuario actual y el vector de docentes. No retorna.
void MenuDocente(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[], double notas[][CORTES],
                 int asigEstado[], int &cantidadAsig, string usuarioActual, string asigDocente[])
{
    int opcionDocente;
    do
    {
        MostrarMenuDocente(opcionDocente);
        switch (opcionDocente)
        {
        case 1:
            MostrarNotasEstudiantes(asigEstudiante, asigCodigo, asigNombre, asigCreditos, notas, asigEstado, cantidadAsig, asigDocente, usuarioActual);
            break;
        case 2:
            ValidarNotas(asigEstudiante, asigCodigo, asigNombre, notas, asigEstado, cantidadAsig, asigDocente, usuarioActual);
            break;
        case 3:
            MostrarEstadisticas(asigEstudiante, asigNombre, notas, cantidadAsig, asigDocente, usuarioActual);
            break;
        case 0:
            MostrarFin(1);
            Sleep(2000);
            break;
        default:
            MostrarOpcionInvalida();
            break;
        }
    } while (opcionDocente != 0);
}

// Menu principal: iniciar sesion, registrarse o salir.
// Despues del login abre el menu segun el tipo de usuario.
// Recibe: los vectores de usuarios y de asignaturas y sus cantidades (por referencia). No retorna.
void Menu(string nombres[], string usuarios[], string contrasenas[], int tiposUsers[], int &cantidadUsers,
          string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
          double notas[][CORTES], int asigEstado[], int &cantidadAsig, string catCodigo[], string catNombre[],
          int catCreditos[], string catDocente[], int cantidadCat, string asigDocente[])
{
    int opcion, tipo, resultadoSesion, posusuario;
    do
    {
        MostrarMenu(opcion);
        switch (opcion)
        {
        case 1:
            resultadoSesion = IniciarSesion(usuarios, contrasenas, cantidadUsers, posusuario);
            switch (resultadoSesion)
            {
            case 0:
                break;
            case 1:
                if (tiposUsers[posusuario] == 2)
                {
                    MenuEstudiante(asigEstudiante, asigCodigo, asigNombre, asigCreditos, notas, asigEstado, cantidadAsig, usuarios[posusuario], catCodigo, catNombre, catCreditos, catDocente, cantidadCat, asigDocente);
                }
                else
                {
                    MenuDocente(asigEstudiante, asigCodigo, asigNombre, asigCreditos, notas, asigEstado, cantidadAsig, usuarios[posusuario], asigDocente);
                }

                break;
            case 2:
                MostrarFin(3);
                Pausar();
                break;
            }
            break;
        case 2:
            MostrarRegistrarse(tipo);
            if (tipo == 1 || tipo == 2)
            {
                Registrar(nombres, usuarios, contrasenas, tiposUsers, cantidadUsers, tipo);
            }
            else if (tipo != 0)
            {
                MostrarOpcionInvalida();
            }
            break;
        case 0:
            MostrarFin(2);
            break;
        default:
            MostrarOpcionInvalida();
            break;
        }
    } while (opcion != 0);
}