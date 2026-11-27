#pragma once
#ifndef REDSOCIAL_H
#define REDSOCIAL_H

#include <fstream>
#include "Usuario.h"

int buscarUsuario(const vector<Usuario>& usuarios, const string& username);
bool registrarUsuario(vector<Usuario>& usuarios, const string& user, const string& pass);
int iniciarSesion(const vector<Usuario>& usuarios, const string& user, const string& pass);
void enviarSolicitudAmistad(vector<Usuario>& usuarios, int indexActual, const string& amigoUser);

// Funciones nuevas para EC3 (estadisticas, feed y archivos .txt)
void mostrarFeedAmigos(const vector<Usuario>& usuarios, int indexActual);
void mostrarEstadisticas(const vector<Usuario>& usuarios);
void exportarReporteTXT(const vector<Usuario>& usuarios, const string& nombreArchivo);
void leerReporteTXT(const string& nombreArchivo);

#endif