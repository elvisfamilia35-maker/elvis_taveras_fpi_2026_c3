# Planificación de la interfaz TUI

## Objetivo
Diseñar una interfaz de terminal sencilla, consistente y usable con teclado.

## Convenciones visuales
- Encabezado fijo: nombre del sistema y nombre del módulo.
- Color cian: títulos y bordes.
- Color amarillo: nombre de la pantalla.
- Menús numerados: selección por teclado.
- Mensajes claros: confirmación, error o advertencia.
- Entrada de datos: una pregunta por línea.

## Boceto 1 — Menú principal

```text
+------------------------------------------------------------+
|                 LIBRARY SYSTEM - BIBLIOTECA                |
+------------------------------------------------------------+
  MENU PRINCIPAL

  1. Gestion de libros
  2. Gestion de estudiantes
  3. Gestion de empleados
  4. Prestamos y devoluciones
  5. Consultas y reportes
  6. Guardar datos
  0. Salir

  Seleccione una opcion: _
```

## Boceto 2 — Registro de libros

```text
+------------------------------------------------------------+
|                     GESTION DE LIBROS                      |
+------------------------------------------------------------+
  1. Registrar libro
  2. Listar libros
  3. Buscar libro
  4. Eliminar libro
  0. Volver

  Titulo:       ______________________
  Autor:        ______________________
  Editorial:    ______________________
  Anio:         ______
  Ejemplares:   ______
```

## Boceto 3 — Estudiantes

```text
+------------------------------------------------------------+
|                  GESTION DE ESTUDIANTES                    |
+------------------------------------------------------------+
  1. Registrar estudiante
  2. Listar estudiantes
  3. Eliminar estudiante
  0. Volver

  Nombre:       ______________________
  Correo:       ______________________
  Telefono:     ______________________
```

## Boceto 4 — Empleados

```text
+------------------------------------------------------------+
|                   GESTION DE EMPLEADOS                     |
+------------------------------------------------------------+
  1. Registrar empleado
  2. Listar empleados
  3. Eliminar empleado
  0. Volver

  Nombre:       ______________________
  Cargo:        ______________________
  Correo:       ______________________
```

## Boceto 5 — Préstamo y devolución

```text
+------------------------------------------------------------+
|                 PRESTAMOS Y DEVOLUCIONES                   |
+------------------------------------------------------------+
  1. Registrar prestamo
  2. Registrar devolucion
  3. Historial de prestamos
  0. Volver

  Libro ID:       ______
  Estudiante ID:  ______
  Empleado ID:    ______
  Fecha prestamo: AAAA-MM-DD
  Fecha limite:   AAAA-MM-DD
```

## Recomendaciones para los dibujos en papel
Dibujar cada pantalla en una hoja distinta. Mantener proporciones, título, menú, campos y zona de mensajes. Debajo de cada boceto escribir el propósito de la pantalla y qué acción realiza cada opción.
