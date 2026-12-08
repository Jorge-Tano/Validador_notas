#include "asignaturas.h"

const int MAX_CATALOGO = 10;

// Carga cuatro usuarios de prueba (dos docentes y dos estudiantes) para poder iniciar sesion.
// Recibe: los vectores de usuarios y la cantidad (por referencia). No retorna.
void LlenarUsuariosDefault(string nombres[], string usuarios[], string contrasenas[], int tiposUsers[], int &cantidadUsers)
{
    nombres[cantidadUsers] = "Ana Torres";
    usuarios[cantidadUsers] = "ana.torres";
    contrasenas[cantidadUsers] = "Claves123.";
    tiposUsers[cantidadUsers] = 1;
    nombres[cantidadUsers + 1] = "Luis Mejia";
    usuarios[cantidadUsers + 1] = "luis.mejia";
    contrasenas[cantidadUsers + 1] = "Claves123.";
    tiposUsers[cantidadUsers + 1] = 1;
    nombres[cantidadUsers + 2] = "Maria Lopez";
    usuarios[cantidadUsers + 2] = "maria.lopez";
    contrasenas[cantidadUsers + 2] = "Claves123.";
    tiposUsers[cantidadUsers + 2] = 2;
    nombres[cantidadUsers + 3] = "Carlos Ruiz";
    usuarios[cantidadUsers + 3] = "carlos.ruiz";
    contrasenas[cantidadUsers + 3] = "Claves123.";
    tiposUsers[cantidadUsers + 3] = 2;

    cantidadUsers += 4;
}

// Llena el catalogo con las asignaturas de primer semestre del plan 110A.
// ana.torres dicta las de ingenieria y matematicas; luis.mejia, las de humanidades.
// Recibe: los vectores del catalogo y la cantidad (por referencia). No retorna.
void LlenarCatalogoDefault(string catCodigo[], string catNombre[], int catCreditos[],
                           string catDocente[], int &cantidadCat)
{
    catCodigo[0] = "CBS00501";
    catNombre[0] = "Matematicas";
    catCreditos[0] = 3;
    catDocente[0] = "ana.torres";
    catCodigo[1] = "CBS00505";
    catNombre[1] = "Hab Comunicativas I";
    catCreditos[1] = 2;
    catDocente[1] = "luis.mejia";
    catCodigo[2] = "CBS00506";
    catNombre[2] = "Humanidades I";
    catCreditos[2] = 2;
    catDocente[2] = "luis.mejia";
    catCodigo[3] = "ING01179";
    catNombre[3] = "Algoritmos y Prog 1";
    catCreditos[3] = 4;
    catDocente[3] = "ana.torres";
    catCodigo[4] = "ING01180";
    catNombre[4] = "Mat Discretas 1";
    catCreditos[4] = 4;
    catDocente[4] = "ana.torres";
    catCodigo[5] = "ING01435";
    catNombre[5] = "Intro Ingenieria";
    catCreditos[5] = 2;
    catDocente[5] = "ana.torres";
    cantidadCat += 6;
}



// Carga inscripciones de prueba para mostrar todas las opciones del sistema.
// Columnas de notas: 0 = Parcial 1, 1 = Parcial 2, 2 = Seguimiento (-1 = sin nota).
// Recibe: los vectores de inscripciones, la matriz y la cantidad (por referencia). No retorna.
void LlenarInscripcionesDefault(string asigEstudiante[], string asigCodigo[], string asigNombre[], int asigCreditos[],
                                string asigDocente[], double notas[][CORTES], int asigEstado[], int &cantidadAsig)
{
    // maria.lopez - Excelente, validada
    asigEstudiante[0] = "maria.lopez";
    asigCodigo[0] = "ING01179";
    asigNombre[0] = "Algoritmos y Prog 1";
    asigCreditos[0] = 4;
    asigDocente[0] = "ana.torres";
    notas[0][0] = 4.8;
    notas[0][1] = 4.5;
    notas[0][2] = 4.7;
    asigEstado[0] = 1;

    // maria.lopez - Aprobada, pendiente: el docente la valida en vivo
    asigEstudiante[1] = "maria.lopez";
    asigCodigo[1] = "CBS00501";
    asigNombre[1] = "Matematicas";
    asigCreditos[1] = 3;
    asigDocente[1] = "ana.torres";
    notas[1][0] = 3.5;
    notas[1][1] = 3.0;
    notas[1][2] = 3.8;
    asigEstado[1] = 0;

    // maria.lopez - 25% evaluado: muestra "Para ganar" y se puede cancelar
    asigEstudiante[2] = "maria.lopez";
    asigCodigo[2] = "ING01180";
    asigNombre[2] = "Mat Discretas 1";
    asigCreditos[2] = 4;
    asigDocente[2] = "ana.torres";
    notas[2][0] = 3.2;
    notas[2][1] = -1;
    notas[2][2] = -1;
    asigEstado[2] = 0;

    // maria.lopez - Reprobada, 100% evaluado: NO se puede cancelar
    asigEstudiante[3] = "maria.lopez";
    asigCodigo[3] = "CBS00506";
    asigNombre[3] = "Humanidades I";
    asigCreditos[3] = 2;
    asigDocente[3] = "luis.mejia";
    notas[3][0] = 2.0;
    notas[3][1] = 2.5;
    notas[3][2] = 2.2;
    asigEstado[3] = 0;

    // maria.lopez - 50% evaluado: "No alcanza"
    asigEstudiante[4] = "maria.lopez";
    asigCodigo[4] = "CBS00505";
    asigNombre[4] = "Hab Comunicativas I";
    asigCreditos[4] = 2;
    asigDocente[4] = "luis.mejia";
    notas[4][0] = 0.5;
    notas[4][1] = 1.0;
    notas[4][2] = -1;
    asigEstado[4] = 0;

    // carlos.ruiz - Aprobada, validada
    asigEstudiante[5] = "carlos.ruiz";
    asigCodigo[5] = "ING01179";
    asigNombre[5] = "Algoritmos y Prog 1";
    asigCreditos[5] = 4;
    asigDocente[5] = "ana.torres";
    notas[5][0] = 3.0;
    notas[5][1] = 3.5;
    notas[5][2] = 4.0;
    asigEstado[5] = 1;

    // carlos.ruiz - Buena, validada
    asigEstudiante[6] = "carlos.ruiz";
    asigCodigo[6] = "CBS00501";
    asigNombre[6] = "Matematicas";
    asigCreditos[6] = 3;
    asigDocente[6] = "ana.torres";
    notas[6][0] = 4.2;
    notas[6][1] = 4.0;
    notas[6][2] = 4.4;
    asigEstado[6] = 1;

    // carlos.ruiz - 75% evaluado: "Ya gano"
    asigEstudiante[7] = "carlos.ruiz";
    asigCodigo[7] = "ING01435";
    asigNombre[7] = "Intro Ingenieria";
    asigCreditos[7] = 2;
    asigDocente[7] = "ana.torres";
    notas[7][0] = 4.5;
    notas[7][1] = -1;
    notas[7][2] = 5.0;
    asigEstado[7] = 0;

    cantidadAsig += 8;
}