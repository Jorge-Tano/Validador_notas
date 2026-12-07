    #include "componentes.h"

    const int MAX_USUARIOS = 20;

    // Carga dos usuarios de prueba (un docente y un estudiante) para poder iniciar sesion.
    // Recibe: los vectores de usuarios y la cantidad (por referencia). No retorna.
    void LlenarUsuariosDefault(string nombres[], string usuarios[], string contrasenas[], int tiposUsers[], int &cantidadUsers)
    {
        nombres[cantidadUsers] = "Docente";
        usuarios[cantidadUsers] = "docente";
        contrasenas[cantidadUsers] = "123456";
        tiposUsers[cantidadUsers] = 1;
        nombres[cantidadUsers + 1] = "Estudiante";
        usuarios[cantidadUsers + 1] = "estudiante";
        contrasenas[cantidadUsers + 1] = "123456";
        tiposUsers[cantidadUsers + 1] = 2;

        cantidadUsers += 2;
    }

    // Busca un texto en un vector con busqueda secuencial y bandera.
    // Recibe: el vector donde buscar, la cantidad de datos y el texto a buscar.
    // Retorna: la posicion donde esta, o -1 si no esta.
    int BuscarDato(string datos[], int cantidadUsers, string buscar)
    {
        int i = 0;
        int pos = -1;
        while (i < cantidadUsers && pos == -1)
        {
            if (datos[i] == buscar)
            {
                pos = i;
            }
            i += 1;
        }
        return pos;
    }

    // Registra un docente o un estudiante en la primera posicion libre.
    // Valida que haya espacio y que el usuario no exista.
    // Recibe: los vectores de usuarios, la cantidad (por referencia) y el tipo (1 o 2). No retorna.
    void Registrar(string nombres[], string usuarios[], string contrasenas[], int tiposUsers[], int &cantidadUsers, int tipo)
    {
        int pos;
        if (tipo == 1)
        {
            MostrarTitulo("  NUEVO DOCENTE   ");
        }
        else
        {
            MostrarTitulo(" NUEVO ESTUDIANTE ");
        }
        if (cantidadUsers == MAX_USUARIOS)
        {
            MostrarMensaje("[ERROR] Limite de usuarios permitidos");
            Sleep(4000);
        }
        else
        {
            IngresarDatos("Nombre: ", nombres[cantidadUsers]);
            do
            {
                IngresarDatos("Usuario: ", usuarios[cantidadUsers]);
                pos = BuscarDato(usuarios, cantidadUsers, usuarios[cantidadUsers]);
                if (pos != -1)
                {
                    cout << "==========================================" << endl;
                    cout << "|   [ERROR] Usuario ya esta registrado   |" << endl;
                    cout << "|      Ingrese un usuario diferente      |" << endl;
                    cout << "==========================================" << endl;
                    Sleep(4000);
                }
            } while (pos != -1);

            IngresarDatos("Contrasena: ", contrasenas[cantidadUsers]);
            tiposUsers[cantidadUsers] = tipo;
            cantidadUsers += 1;
            system("cls");
            cout << "==========================================" << endl;
            cout << "|        [OK] USUARIO REGISTRADO         |" << endl;
            cout << "|        Ya puede iniciar sesion         |" << endl;
            cout << "|      con su usuario y contrasena       |" << endl;
            cout << "==========================================" << endl;
            Sleep(5000);
        }
    }

    // Pide usuario y contrasena, con 3 intentos. Escribiendo 0 se vuelve al menu.
    // La contrasena se compara en la misma fila del usuario encontrado.
    // Recibe: los vectores de usuarios y contrasenas, la cantidad y la posicion (por referencia).
    // Retorna: 0 si volvio, 1 si entro, 2 si se bloqueo la cuenta.
    int IniciarSesion(string usuarios[], string contrasenas[], int cantidadUsers, int &posusuario)
    {
        string usuario, contrasena;
        int intento = 0;
        int resultadoSesion = 2;
        while (intento < 3 && resultadoSesion == 2)
        {

            if (intento > 0)
            {
                system("cls");
                MostrarMensajeConNumero("[ERROR] Datos incorrectos", "Intentos restantes: ", 3 - intento);
            }
            MostrarTitulo("  INICIAR SESION  ");
            cout << "|  (Escriba 0 en usuario para volver)    |" << endl;
            cout << "------------------------------------------" << endl;
            IngresarDatos("Usuario: ", usuario);
            if (usuario == "0")
            {
                resultadoSesion = 0;
            }
            else
            {
                posusuario = BuscarDato(usuarios, cantidadUsers, usuario);
                IngresarDatos("Contrasena: ", contrasena);
                intento = intento + 1;
                if (posusuario != -1 && contrasena == contrasenas[posusuario])
                {
                    resultadoSesion = 1;
                }
            }
        }
        return resultadoSesion;
    }
