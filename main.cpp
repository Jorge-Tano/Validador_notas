#include "menus.h"
using namespace std;

int main()
{
    ConfigurarConsola();

    // ===== 1. USUARIOS (vectores paralelos: fila i = un usuario) =====
    int cantidadUsers = 0;
    string nombres[MAX_USUARIOS];
    string usuarios[MAX_USUARIOS];
    string contrasenas[MAX_USUARIOS];
    int tiposUsers[MAX_USUARIOS]; // 1 = docente, 2 = estudiante

    // ===== 2. CATALOGO (vectores paralelos: fila i = una materia que ofrece el Poli) =====
    int cantidadCat = 0;
    string catCodigo[MAX_CATALOGO];
    string catNombre[MAX_CATALOGO];
    int catCreditos[MAX_CATALOGO];
    string catDocente[MAX_CATALOGO]; // usuario del docente que la dicta

    // ===== 3. INSCRIPCIONES (vectores paralelos + matriz: fila i = una materia de un estudiante) =====
    int cantidadAsig = 0;
    string asigEstudiante[MAX_ASIGNATURAS]; // usuario del estudiante
    string asigCodigo[MAX_ASIGNATURAS];
    string asigNombre[MAX_ASIGNATURAS];
    int asigCreditos[MAX_ASIGNATURAS];
    string asigDocente[MAX_ASIGNATURAS];   // copiado del catalogo al inscribir
    double notas[MAX_ASIGNATURAS][CORTES]; // col 0 = P1, 1 = P2, 2 = Seguimiento
    int asigEstado[MAX_ASIGNATURAS];       // 0 = pendiente, 1 = validada

    LlenarUsuariosDefault(nombres, usuarios, contrasenas, tiposUsers, cantidadUsers);
    LlenarCatalogoDefault(catCodigo, catNombre, catCreditos, catDocente, cantidadCat);
    LlenarInscripcionesDefault(asigEstudiante, asigCodigo, asigNombre, asigCreditos, asigDocente, notas, asigEstado, cantidadAsig);
    // Menu principal: iniciar sesion, registrarse o salir.
    // Despues del login abre el menu segun el tipo de usuario.
    Menu(nombres, usuarios, contrasenas, tiposUsers, cantidadUsers,
         asigEstudiante, asigCodigo, asigNombre, asigCreditos,
         notas, asigEstado, cantidadAsig,
         catCodigo, catNombre, catCreditos, catDocente, cantidadCat,
         asigDocente);
    return 0;
}