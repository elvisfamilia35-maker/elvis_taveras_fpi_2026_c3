# Diseño técnico

## Arquitectura
La versión inicial usa `src/main.c` para lógica de negocio y TUI, y `src/json.c` / `include/json.h` para el manejo de JSON. Esta separación reduce dependencias externas y facilita la compilación en Code::Blocks.

## Modelo de datos
- Book: id, title, author, publisher, year, total, available.
- Student: id, name, email, phone.
- Employee: id, name, role, email.
- Loan: id, bookId, studentId, employeeId, loanDate, dueDate, returnDate, returned.

## Persistencia
Un documento JSON raíz contiene cuatro arreglos: `books`, `students`, `employees`, `loans`. Al iniciar se carga el documento; después de cada operación de escritura se serializan las estructuras actuales.

## Memoria
Cada entidad se mantiene en un arreglo dinámico. `realloc` amplía al insertar; al eliminar se compacta el arreglo y se intenta reducir; `free` libera toda la memoria al terminar.

## Validaciones
- Campos obligatorios.
- Correo con comprobación básica de `@` y punto.
- Fecha calendario real en formato YYYY-MM-DD.
- Existencia de IDs relacionados.
- Disponibilidad antes de prestar.
- Integridad de las relaciones al eliminar.
- Estado del préstamo antes de devolver.

## Riesgos y mitigaciones
- JSON dañado: mostrar advertencia y no interpretar el documento.
- Falta de permisos de escritura: informar que no se pudo guardar.
- Ruta relativa: ejecutar desde la carpeta raíz del proyecto.
- Corte durante guardado: para una versión de producción, escribir primero a archivo temporal y reemplazar atómicamente.
