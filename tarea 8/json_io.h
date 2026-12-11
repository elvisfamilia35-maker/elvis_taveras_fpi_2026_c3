#ifndef JSON_IO_H
#define JSON_IO_H
#include "listas.h"
int guardar_json(const char*, const ListaLibros*, const ListaEstudiantes*, const ListaEmpleados*, const ListaPrestamos*);
int cargar_json(const char*, ListaLibros*, ListaEstudiantes*, ListaEmpleados*, ListaPrestamos*);
#endif
