#include "Usuario.h"

void mostrarPerfil(const Usuario& u) {
    cout << "\n==============================\n";
    cout << " PERFIL: " << u.username << "\n";
    cout << " Amigos (" << u.amigos.size() << "): ";
    if (u.amigos.empty()) {
        cout << "Ninguno";
    }
    else {
        for (size_t i = 0; i < u.amigos.size(); i++) {
            cout << u.amigos[i] << (i + 1 < u.amigos.size() ? ", " : "");
        }
    }
    cout << "\n Publicaciones: " << u.posts.size() << "\n";
    cout << "==============================\n";
    cout << "Ultimos Posts:\n";
    if (u.posts.empty()) {
        cout << "(No hay publicaciones aun)\n";
    }
    else {
        for (int i = (int)u.posts.size() - 1; i >= 0; i--) {
            cout << "- " << u.posts[i].contenido << " (" << u.posts[i].fecha << ")\n";
        }
    }
    cout << "------------------------------\n";
}

void agregarPublicacion(Usuario& u, const string& texto) {
    if (texto.empty()) {
        cout << "La publicacion no puede estar vacia.\n";
        return;
    }
    Publicacion p;
    p.contenido = texto;
    p.fecha = "Hoy";
    u.posts.push_back(p);
    cout << "Publicado con exito!\n";
}