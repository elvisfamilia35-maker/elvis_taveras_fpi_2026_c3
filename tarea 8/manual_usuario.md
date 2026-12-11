# Manual de usuario

## 1. Iniciar el sistema
Ejecute `LibrarySystem.exe` desde la carpeta raíz del proyecto. La aplicación carga los datos guardados en `data/biblioteca.json`.

## 2. Registrar datos antes de prestar
Para crear un préstamo deben existir:
1. Un libro con ejemplares disponibles.
2. Un estudiante.
3. Un empleado.

Registre cada elemento desde su módulo correspondiente.

## 3. Registrar un libro
Menú principal > Gestión de libros > Registrar libro. Complete título, autor, editorial, año y cantidad. El identificador se genera automáticamente.

## 4. Registrar estudiante
Menú principal > Gestión de estudiantes > Registrar estudiante. El nombre y un correo con formato básico válido son obligatorios.

## 5. Registrar empleado
Menú principal > Gestión de empleados > Registrar empleado. Nombre, cargo y correo válido son obligatorios.

## 6. Registrar préstamo
Menú principal > Préstamos y devoluciones > Registrar préstamo. Seleccione IDs existentes y escriba las fechas con formato `AAAA-MM-DD`. El sistema descuenta un ejemplar disponible.

## 7. Registrar devolución
Menú principal > Préstamos y devoluciones > Registrar devolución. Indique el ID del préstamo y la fecha real de devolución. El sistema aumenta la disponibilidad del libro.

## 8. Consultar historial
Use la opción Historial de préstamos para revisar préstamos activos y devueltos.

## 9. Guardar y salir
Los cambios se guardan en JSON al realizar operaciones. La opción Guardar datos permite guardar manualmente. Al salir se intenta guardar una vez más.
