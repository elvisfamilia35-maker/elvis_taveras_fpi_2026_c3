# Propuesta: Gestión de biblioteca

## Problema
La biblioteca necesita una herramienta sencilla para mantener el catálogo, los datos de estudiantes y empleados y el historial de préstamos y devoluciones.

## Objetivo
Crear una aplicación TUI en C que administre el ciclo de vida básico de los préstamos y persista la información en JSON.

## Alcance
- Catálogo de libros.
- Registro de estudiantes y empleados.
- Préstamos con fecha inicial y fecha límite.
- Devoluciones con fecha efectiva.
- Consultas e historial.
- Persistencia JSON y memoria dinámica.
- Validación de entradas y pruebas.

## Fuera de alcance
- Autenticación y roles de usuario.
- Aplicación web o GUI.
- Operación multiusuario concurrente.
- Notificaciones por correo o multas automáticas.

## Criterios de éxito
El programa compila en Code::Blocks/MinGW, ejecuta los flujos de registro y préstamo, y conserva los datos al reiniciarse.
