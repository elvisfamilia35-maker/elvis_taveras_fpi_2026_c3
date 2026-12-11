#ifndef GESTION_H
#define GESTION_H
#include "listas.h"
int registrar_libro(ListaLibros*, int, const char*, const char*, int);
int registrar_estudiante(ListaEstudiantes*, int, const char*, const char*);
int registrar_empleado(ListaEmpleados*, int, const char*, const char*);
int realizar_prestamo(ListaLibros*, ListaEstudiantes*, ListaEmpleados*, ListaPrestamos*,
                      int, int, int, int, const char*, const char*);
int devolver_libro(ListaLibros*, ListaPrestamos*, int, const char*);
void mostrar_libros(const ListaLibros*);
void mostrar_estudiantes(const ListaEstudiantes*);
void mostrar_empleados(const ListaEmpleados*);
void mostrar_prestamos(const ListaPrestamos*);
#endif
