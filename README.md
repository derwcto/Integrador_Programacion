# Integrador_Programacion
# Prototipo de Red Social en C++ (EC3 - Lenguaje de Programación)

## Descripción del Proyecto
Aplicación de consola desarrollada en **C++** con arquitectura modular (`main.cpp`, `Usuario.h/cpp`, `RedSocial.h/cpp`) que simula las funciones esenciales de una red social. Permite gestionar usuarios, sesiones, relaciones de amistad bidireccionales y publicaciones en memoria dinámica mediante `std::vector` y estructuras (`struct`).

## Funcionalidades Principales
* **Gestión de cuentas:** Registro de nuevos usuarios (validando nombres únicos y campos no vacíos) e inicio/cierre de sesión.
* **Perfil y publicaciones:** Creación de estados con fecha y visualización cronológica del muro personal.
* **Red de amigos y feed:** Envío de solicitudes de amistad (con validación contra duplicados y auto-agregado), búsqueda de usuarios y visualización del feed consolidado con las publicaciones de amigos.
* **Estadísticas generales:** Cálculo en tiempo real del total de usuarios, total de publicaciones, promedio de posts por usuario, conexiones de amistad e identificación del usuario más activo.
* **Persistencia y reportes en archivo `.txt`:** Exportación y lectura de reportes estructurados mediante `<fstream>`.

## Mejoras Implementadas (Versión Final EC3)
1. **Persistencia de reportes con `<fstream>` (`ofstream` / `ifstream`):**
   * Se implementó `exportarReporteTXT()` para generar el archivo `reporte_redsocial.txt` con el resumen estadístico y el detalle de amigos y publicaciones por usuario (resguardando contraseñas).
   * Se implementó `leerReporteTXT()` para leer y mostrar en consola el reporte guardado, con validación de existencia (`is_open()`).
   * Se configuró una ruta directa al directorio del proyecto para garantizar una ubicación predecible del archivo generado.
2. **Validación robusta de entrada (`leerOpcion()`):**
   * Se reemplazó la lectura directa con `cin >>` por una función con limpieza de estado (`cin.clear()`) y vaciado de búfer (`cin.ignore()`), evitando bucles infinitos si el usuario ingresa caracteres no numéricos.
3. **Nuevas funcionalidades sociales y analíticas:**
   * Incorporación del **Feed de amigos** (`mostrarFeedAmigos`), **Buscador de usuarios** (`buscarUsuario`) y **Panel de estadísticas** (`mostrarEstadisticas`).
4. **Control de integridad de datos:**
   * Prevención de amistades duplicadas, bloqueo de publicaciones vacías y presentación clara del usuario activo en el encabezado del menú.

## Estructura del Proyecto
* `main.cpp` — Control de menús, flujo de sesión y validación de entradas.
* `Usuario.h` / `Usuario.cpp` — Estructuras `Usuario` y `Publicacion`, visualización de perfil y creación de posts.
* `RedSocial.h` / `RedSocial.cpp` — Lógica de registro, autenticación, amistades, feed, estadísticas y manejo de archivos `.txt`.
* `reporte_redsocial.txt` — Archivo de salida generado al exportar el reporte desde el menú.

## Compilación y Ejecución
* **Visual Studio:** Abrir `RedSocial_EC3_LenguajeProgra.slnx` y ejecutar con `Ctrl + F5`.
* **Compilador g++ (MinGW):**
  ```bash
  g++ main.cpp RedSocial.cpp Usuario.cpp -o RedSocial.exe
  ./RedSocial.exe

  ### Cómo crearlo rápido en tu carpeta
1. Abre la carpeta de tu proyecto (`C:\Users\Victor\Downloads\RedSocial_EC3_LenguajeProgra-master (2)\RedSocial_EC3_LenguajeProgra-master`).
2. Crea un archivo nuevo llamado **`README.md`** (o abre el que ya tengas si venía del repositorio), pega el contenido de arriba y guarda con **`Ctrl + S`**.
