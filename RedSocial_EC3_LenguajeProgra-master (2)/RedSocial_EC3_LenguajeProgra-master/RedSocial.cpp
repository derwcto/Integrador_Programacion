#include "RedSocial.h"

int buscarUsuario(const vector<Usuario>& usuarios, const string& username) {
    for (size_t i = 0; i < usuarios.size(); i++) {
        if (usuarios[i].username == username) {
            return (int)i;
        }
    }
    return -1;
}

bool registrarUsuario(vector<Usuario>& usuarios, const string& user, const string& pass) {
    if (user.empty() || pass.empty()) {
        return false;
    }
    if (buscarUsuario(usuarios, user) != -1) {
        return false;
    }
    Usuario nuevo;
    nuevo.username = user;
    nuevo.password = pass;
    usuarios.push_back(nuevo);
    return true;
}

int iniciarSesion(const vector<Usuario>& usuarios, const string& user, const string& pass) {
    int idx = buscarUsuario(usuarios, user);
    if (idx != -1 && usuarios[idx].password == pass) {
        return idx;
    }
    return -1;
}

void enviarSolicitudAmistad(vector<Usuario>& usuarios, int indexActual, const string& amigoUser) {
    int idxAmigo = buscarUsuario(usuarios, amigoUser);
    if (idxAmigo == -1) {
        cout << "El usuario no existe.\n";
        return;
    }
    if (idxAmigo == indexActual) {
        cout << "No puedes agregarte a ti mismo.\n";
        return;
    }

    // Evitar amigos duplicados
    for (size_t i = 0; i < usuarios[indexActual].amigos.size(); i++) {
        if (usuarios[indexActual].amigos[i] == amigoUser) {
            cout << "Ya eres amigo de " << amigoUser << ".\n";
            return;
        }
    }

    usuarios[indexActual].amigos.push_back(amigoUser);
    usuarios[idxAmigo].amigos.push_back(usuarios[indexActual].username);
    cout << "Ahora eres amigo de " << amigoUser << "!\n";
}

void mostrarFeedAmigos(const vector<Usuario>& usuarios, int indexActual) {
    cout << "\n=== FEED DE PUBLICACIONES DE AMIGOS ===\n";
    const vector<string>& amigos = usuarios[indexActual].amigos;
    if (amigos.empty()) {
        cout << "(Aun no tienes amigos agregados)\n";
        return;
    }

    bool hayPosts = false;
    for (size_t i = 0; i < amigos.size(); i++) {
        int idxAmigo = buscarUsuario(usuarios, amigos[i]);
        if (idxAmigo != -1) {
            for (int j = (int)usuarios[idxAmigo].posts.size() - 1; j >= 0; j--) {
                cout << "@" << usuarios[idxAmigo].username << ": "
                    << usuarios[idxAmigo].posts[j].contenido
                    << " (" << usuarios[idxAmigo].posts[j].fecha << ")\n";
                hayPosts = true;
            }
        }
    }

    if (!hayPosts) {
        cout << "(Tus amigos aun no tienen publicaciones)\n";
    }
}

void mostrarEstadisticas(const vector<Usuario>& usuarios) {
    cout << "\n=== ESTADISTICAS DE LA RED SOCIAL ===\n";
    if (usuarios.empty()) {
        cout << "No hay usuarios registrados.\n";
        return;
    }

    int totalPosts = 0;
    int totalAmistades = 0;
    string masActivo = usuarios[0].username;
    size_t maxPosts = usuarios[0].posts.size();

    for (size_t i = 0; i < usuarios.size(); i++) {
        totalPosts += (int)usuarios[i].posts.size();
        totalAmistades += (int)usuarios[i].amigos.size();
        if (usuarios[i].posts.size() > maxPosts) {
            maxPosts = usuarios[i].posts.size();
            masActivo = usuarios[i].username;
        }
    }

    double promedioPosts = (double)totalPosts / usuarios.size();

    cout << "Total de usuarios: " << usuarios.size() << "\n";
    cout << "Total de publicaciones: " << totalPosts << "\n";
    cout << "Promedio de posts por usuario: " << promedioPosts << "\n";
    cout << "Conexiones de amistad: " << totalAmistades / 2 << "\n";
    cout << "Usuario mas activo: " << masActivo << " (" << maxPosts << " posts)\n";
}

void exportarReporteTXT(const vector<Usuario>& usuarios, const string& nombreArchivo) {
    if (usuarios.empty()) {
        cout << "No hay datos para exportar.\n";
        return;
    }

    ofstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cout << "Error: no se pudo crear el archivo " << nombreArchivo << ".\n";
        return;
    }

    int totalPosts = 0;
    for (size_t i = 0; i < usuarios.size(); i++) {
        totalPosts += (int)usuarios[i].posts.size();
    }

    archivo << "========================================\n";
    archivo << "   REPORTE GENERAL - RED SOCIAL (C++)\n";
    archivo << "========================================\n";
    archivo << "Total de usuarios: " << usuarios.size() << "\n";
    archivo << "Total de publicaciones: " << totalPosts << "\n";
    archivo << "Promedio de posts/usuario: " << (double)totalPosts / usuarios.size() << "\n\n";

    for (size_t i = 0; i < usuarios.size(); i++) {
        archivo << "Usuario: @" << usuarios[i].username << "\n";
        archivo << "  Amigos (" << usuarios[i].amigos.size() << "): ";
        if (usuarios[i].amigos.empty()) {
            archivo << "Ninguno";
        }
        else {
            for (size_t j = 0; j < usuarios[i].amigos.size(); j++) {
                archivo << usuarios[i].amigos[j] << (j + 1 < usuarios[i].amigos.size() ? ", " : "");
            }
        }
        archivo << "\n  Publicaciones (" << usuarios[i].posts.size() << "):\n";
        if (usuarios[i].posts.empty()) {
            archivo << "    - (Sin publicaciones)\n";
        }
        else {
            for (size_t k = 0; k < usuarios[i].posts.size(); k++) {
                archivo << "    - " << usuarios[i].posts[k].contenido
                    << " [" << usuarios[i].posts[k].fecha << "]\n";
            }
        }
        archivo << "----------------------------------------\n";
    }

    archivo.close();
    cout << "Reporte exportado correctamente en '" << nombreArchivo << "'.\n";
}

void leerReporteTXT(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cout << "El archivo '" << nombreArchivo << "' aun no existe. Exportalo primero.\n";
        return;
    }

    cout << "\n";
    string linea;
    while (getline(archivo, linea)) {
        cout << linea << "\n";
    }
    archivo.close();
}