
#include "asignaturas.h"

const int MAX_CATALOGO = 10;

// Carga dos usuarios de prueba (un docente y un estudiante) para poder iniciar sesion.
// Recibe: los vectores de usuarios y la cantidad (por referencia). No retorna.
void LlenarUsuariosDefault(string nombres[], string usuarios[], string contrasenas[], int tiposUsers[], int &cantidadUsers)
{
    nombres[cantidadUsers] = "Docente";
    usuarios[cantidadUsers] = "docente";
    contrasenas[cantidadUsers] = "Claves123.";
    tiposUsers[cantidadUsers] = 1;
    nombres[cantidadUsers + 1] = "Estudiante";
    usuarios[cantidadUsers + 1] = "estudiante";
    contrasenas[cantidadUsers + 1] = "Claves123.";
    tiposUsers[cantidadUsers + 1] = 2;

    cantidadUsers += 2;
}

// Llena el catalogo con las asignaturas de primer semestre del plan 110A.
// Recibe: los vectores del catalogo y la cantidad (por referencia). No retorna.
void LlenarCatalogoDefault(string catCodigo[], string catNombre[], int catCreditos[],
                           string catDocente[], int &cantidadCat)
{
    catCodigo[0] = "CBS00501";
    catNombre[0] = "Matematicas";
    catCreditos[0] = 3;
    catDocente[0] = "docente";
    catCodigo[1] = "CBS00505";
    catNombre[1] = "Hab Comunicativas I";
    catCreditos[1] = 2;
    catDocente[1] = "docente";
    catCodigo[2] = "CBS00506";
    catNombre[2] = "Humanidades I";
    catCreditos[2] = 2;
    catDocente[2] = "docente";
    catCodigo[3] = "ING01179";
    catNombre[3] = "Algoritmos y Prog 1";
    catCreditos[3] = 4;
    catDocente[3] = "docente";
    catCodigo[4] = "ING01180";
    catNombre[4] = "Mat Discretas 1";
    catCreditos[4] = 4;
    catDocente[4] = "docente";
    catCodigo[5] = "ING01435";
    catNombre[5] = "Intro Ingenieria";
    catCreditos[5] = 2;
    catDocente[5] = "docente";
    cantidadCat += 6;
}