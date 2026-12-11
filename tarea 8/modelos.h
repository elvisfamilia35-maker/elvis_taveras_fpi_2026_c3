#ifndef MODELOS_H
#define MODELOS_H

#define MAX_TEXTO 100
#define MAX_FECHA 11

typedef struct {
    int id;
    char titulo[MAX_TEXTO];
    char autor[MAX_TEXTO];
    int anio;
    int disponible;
} Libro;

typedef struct {
    int id;
    char nombre[MAX_TEXTO];
    char correo[MAX_TEXTO];
} Estudiante;

typedef struct {
    int id;
    char nombre[MAX_TEXTO];
    char cargo[MAX_TEXTO];
} Empleado;

typedef struct {
    int id;
    int libro_id;
    int estudiante_id;
    int empleado_id;
    char fecha_prestamo[MAX_FECHA];
    char fecha_devolucion[MAX_FECHA];
    int activo;
} Prestamo;

#endif
