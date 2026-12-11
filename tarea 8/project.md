# OpenSpec — Contexto del proyecto

## Proyecto
Library System: sistema local de gestión de biblioteca escrito en C para Windows y Code::Blocks.

## Convenciones
- Lenguaje: C99.
- Interfaz: terminal (TUI), navegación por opciones numéricas.
- Persistencia: archivo JSON local `data/biblioteca.json`.
- Memoria: arreglos dinámicos redimensionados con `realloc`.
- Identificadores: enteros autogenerados por entidad.
- Fechas: ISO 8601 de calendario `YYYY-MM-DD`.
- Errores: mensajes comprensibles; no continuar con operaciones inválidas.

## Reglas de negocio
- Un préstamo referencia un libro, estudiante y empleado existentes.
- Solo se presta cuando `available > 0`.
- La fecha de vencimiento debe ser posterior a la fecha de préstamo.
- La devolución no puede ser anterior a la fecha de préstamo.
- Una devolución solo puede registrarse una vez.
- Un libro no se elimina si tiene un préstamo activo.
- Un estudiante no se elimina si tiene un préstamo activo.
- Un empleado que aparezca en el historial no se elimina.

## Alcance actual
Aplicación local de un solo usuario. No incluye autenticación, red, base de datos SQL ni interfaz gráfica de ventanas.
