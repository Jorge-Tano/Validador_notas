#include "asignaturas.h"

/* Menu del estudiante: registrar, ver, buscar asignaturas, ingresar notas o cerrar sesion.
 Recibe: los vectores de asignaturas, la cantidad (por referencia) y el usuario actual. No retorna.*/
void MenuEstudiante(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[], double parcial1[], double parcial2[], double seguimiento[], int asigEstado[], int &cantidadAsig, string usuarioActual)
{
    int opcionEstudiante;
    do
    {
        MostrarMenuEstudiante(opcionEstudiante);
        switch (opcionEstudiante)
        {
        case 1:
            RegistrarAsignatura(asigEstudiante, asigCodigo, asigNombre, asigCreditos, parcial1, parcial2, seguimiento, asigEstado, cantidadAsig, usuarioActual);
            break;
        case 2:
            MostrarAsignatura(asigEstudiante, asigCodigo, asigNombre, asigCreditos, parcial1, parcial2, seguimiento, asigEstado, cantidadAsig, usuarioActual);
            break;
        case 3:
            ConsultarAsignatura(asigEstudiante, asigCodigo, asigNombre, asigCreditos, parcial1, parcial2, seguimiento, asigEstado, cantidadAsig, usuarioActual);
            break;
        case 4:
            IngresarNotas(asigEstudiante, asigCodigo, asigNombre, asigCreditos, parcial1, parcial2, seguimiento, asigEstado, cantidadAsig, usuarioActual);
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

// Menu principal: iniciar sesion, registrarse o salir.
// Despues del login abre el menu segun el tipo de usuario.
// Recibe: los vectores de usuarios y de asignaturas y sus cantidades (por referencia). No retorna.
void Menu(string nombres[], string usuarios[], string contrasenas[], int tiposUsers[], int &cantidadUsers,
          string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
          double parcial1[], double parcial2[], double seguimiento[], int asigEstado[], int &cantidadAsig)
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
                    MenuEstudiante(asigEstudiante, asigCodigo, asigNombre, asigCreditos, parcial1, parcial2, seguimiento, asigEstado, cantidadAsig, usuarios[posusuario]);
                }
                else
                {
                    MostrarMensaje("Menu docente   ");
                    Sleep(2000);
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
