#include <iostream>
#include <vector>
#include "Usuario.h"
#include "RedSocial.h"

using namespace std;

int leerOpcion() {
    int op;
    while (!(cin >> op)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Entrada invalida. Ingresa un numero: ";
    }
    cin.ignore(10000, '\n');
    return op;
}

void menuUsuario(vector<Usuario>& usuarios, int sesionActiva) {
    const string ARCHIVO_REPORTE = "C:\\Users\\Victor\\Downloads\\RedSocial_EC3_LenguajeProgra-master (2)\\RedSocial_EC3_LenguajeProgra-master\\reporte_redsocial.txt";
    int opc;
    do {
        cout << "\n--- MENU DE RED SOCIAL (@" << usuarios[sesionActiva].username << ") ---\n";
        cout << "1. Ver mi perfil\n";
        cout << "2. Publicar estado\n";
        cout << "3. Agregar amigo\n";
        cout << "4. Ver feed de amigos\n";
        cout << "5. Buscar usuario\n";
        cout << "6. Ver estadisticas de la red\n";
        cout << "7. Exportar reporte a TXT\n";
        cout << "8. Ver reporte TXT guardado\n";
        cout << "9. Cerrar sesion\n";
        cout << "Elige una opcion: ";
        opc = leerOpcion();

        if (opc == 1) {
            mostrarPerfil(usuarios[sesionActiva]);
        }
        else if (opc == 2) {
            string texto;
            cout << "Escribe tu publicacion: ";
            getline(cin, texto);
            agregarPublicacion(usuarios[sesionActiva], texto);
        }
        else if (opc == 3) {
            string amigo;
            cout << "Ingresa el username de tu amigo: ";
            cin >> amigo;
            cin.ignore(10000, '\n');
            enviarSolicitudAmistad(usuarios, sesionActiva, amigo);
        }
        else if (opc == 4) {
            mostrarFeedAmigos(usuarios, sesionActiva);
        }
        else if (opc == 5) {
            string buscado;
            cout << "Username a buscar: ";
            cin >> buscado;
            cin.ignore(10000, '\n');
            int idx = buscarUsuario(usuarios, buscado);
            if (idx != -1) {
                cout << "Usuario encontrado: @" << usuarios[idx].username
                    << " | Amigos: " << usuarios[idx].amigos.size()
                    << " | Publicaciones: " << usuarios[idx].posts.size() << "\n";
            }
            else {
                cout << "El usuario '" << buscado << "' no existe.\n";
            }
        }
        else if (opc == 6) {
            mostrarEstadisticas(usuarios);
        }
        else if (opc == 7) {
            exportarReporteTXT(usuarios, ARCHIVO_REPORTE);
        }
        else if (opc == 8) {
            leerReporteTXT(ARCHIVO_REPORTE);
        }
        else if (opc != 9) {
            cout << "Opcion fuera de rango.\n";
        }
    } while (opc != 9);
}

int main() {
    vector<Usuario> usuarios;
    int opcion;

    do {
        cout << "\n=== PROTOTIPO RED SOCIAL (C++) ===\n";
        cout << "1. Registrarse\n";
        cout << "2. Iniciar Sesion\n";
        cout << "3. Salir\n";
        cout << "Seleccione una opcion: ";
        opcion = leerOpcion();

        if (opcion == 1) {
            string u, p;
            cout << "Nuevo usuario: ";
            cin >> u;
            cout << "Contrasena: ";
            cin >> p;
            cin.ignore(10000, '\n');
            if (registrarUsuario(usuarios, u, p)) {
                cout << "Registro exitoso!\n";
            }
            else {
                cout << "No se pudo registrar (usuario ya existe o campo vacio).\n";
            }
        }
        else if (opcion == 2) {
            if (usuarios.empty()) {
                cout << "Aun no hay usuarios registrados.\n";
                continue;
            }
            string u, p;
            cout << "Usuario: ";
            cin >> u;
            cout << "Contrasena: ";
            cin >> p;
            cin.ignore(10000, '\n');
            int index = iniciarSesion(usuarios, u, p);
            if (index != -1) {
                cout << "Bienvenido, " << u << "!\n";
                menuUsuario(usuarios, index);
            }
            else {
                cout << "Usuario o contrasena incorrectos.\n";
            }
        }
        else if (opcion != 3) {
            cout << "Opcion fuera de rango.\n";
        }
    } while (opcion != 3);

    cout << "Saliendo del programa...\n";
    return 0;
}