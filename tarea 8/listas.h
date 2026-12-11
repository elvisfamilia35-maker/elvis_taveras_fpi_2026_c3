#ifndef LISTAS_H
#define LISTAS_H
#include <stddef.h>
#include "modelos.h"

typedef struct { Libro *datos; size_t cantidad, capacidad; } ListaLibros;
typedef struct { Estudiante *datos; size_t cantidad, capacidad; } ListaEstudiantes;
typedef struct { Empleado *datos; size_t cantidad, capacidad; } ListaEmpleados;
typedef struct { Prestamo *datos; size_t cantidad, capacidad; } ListaPrestamos;

void iniciar_listas(ListaLibros*, ListaEstudiantes*, ListaEmpleados*, ListaPrestamos*);
void liberar_listas(ListaLibros*, ListaEstudiantes*, ListaEmpleados*, ListaPrestamos*);
int agregar_libro(ListaLibros*, Libro);
int agregar_estudiante(ListaEstudiantes*, Estudiante);
int agregar_empleado(ListaEmpleados*, Empleado);
int agregar_prestamo(ListaPrestamos*, Prestamo);
Libro *buscar_libro(ListaLibros*, int);
Estudiante *buscar_estudiante(ListaEstudiantes*, int);
Empleado *buscar_empleado(ListaEmpleados*, int);
Prestamo *buscar_prestamo(ListaPrestamos*, int);
#endif
