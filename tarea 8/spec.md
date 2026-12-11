# Especificación: Gestión de biblioteca

## Requisito: Catálogo de libros
El sistema DEBE permitir registrar, listar, buscar y eliminar libros.
- El título y el autor son obligatorios.
- La cantidad total debe ser positiva.
- La cantidad disponible debe iniciar igual a la cantidad total.
- No se debe eliminar un libro con préstamos activos.

## Requisito: Estudiantes
El sistema DEBE permitir registrar, listar y eliminar estudiantes.
- El nombre es obligatorio.
- El correo debe contener `@` y un punto.
- No se debe eliminar un estudiante con préstamos activos.

## Requisito: Empleados
El sistema DEBE permitir registrar, listar y eliminar empleados.
- Nombre, cargo y correo son obligatorios.
- No se debe eliminar un empleado referenciado por el historial.

## Requisito: Préstamos
El sistema DEBE registrar un préstamo vinculado a libro, estudiante y empleado.
- Los tres IDs deben existir.
- Debe existir al menos un ejemplar disponible.
- La fecha límite debe ser posterior a la fecha del préstamo.
- Al confirmar, la disponibilidad disminuye en uno.

## Requisito: Devoluciones
El sistema DEBE registrar la fecha efectiva de devolución.
- Solo se permite cerrar préstamos activos.
- La devolución no puede ser anterior al préstamo.
- Al confirmar, la disponibilidad aumenta en uno, sin superar el total.

## Requisito: Persistencia
El sistema DEBE almacenar los datos en JSON y recuperarlos al iniciar.
- El documento contiene arreglos de libros, estudiantes, empleados y préstamos.
- Las operaciones de escritura deben guardar los datos.
- El usuario debe recibir un mensaje si el guardado falla.

## Requisito: Validación
El sistema DEBE rechazar entradas inválidas y mostrar mensajes comprensibles.
