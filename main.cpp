#include "menus.h"
using namespace std;

int main()
{
    int cantidadUsers = 0;
    int cantidadAsig = 0;
    string nombres[MAX_USUARIOS];
    string usuarios[MAX_USUARIOS];
    string contrasenas[MAX_USUARIOS];
    int tiposUsers[MAX_USUARIOS];
    string asigEstudiante[MAX_ASIGNATURAS];
    string asigCodigo[MAX_ASIGNATURAS];
    string asigNombre[MAX_ASIGNATURAS];
    int asigCreditos[MAX_ASIGNATURAS];
    double parcial1[MAX_ASIGNATURAS];
    double parcial2[MAX_ASIGNATURAS];
    double seguimiento[MAX_ASIGNATURAS];
    int asigEstado[MAX_ASIGNATURAS];


    LlenarUsuariosDefault(nombres, usuarios, contrasenas, tiposUsers, cantidadUsers);
    Menu(nombres, usuarios, contrasenas, tiposUsers, cantidadUsers,
         asigEstudiante, asigCodigo, asigNombre, asigCreditos,
         parcial1, parcial2, seguimiento, asigEstado, cantidadAsig);

    return 0;
}