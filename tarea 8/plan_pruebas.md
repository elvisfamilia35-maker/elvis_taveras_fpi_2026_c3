# Estrategia de validación y pruebas

## Objetivo
Verificar que el sistema protege la integridad de los datos, aplica las reglas de préstamo y conserva la información.

## Niveles de prueba
1. **Pruebas unitarias básicas:** validación de fechas, correo y comparación de fechas.
2. **Pruebas funcionales:** registro, búsqueda, eliminación, préstamo y devolución desde TUI.
3. **Pruebas de integración:** guardar y volver a cargar datos JSON.
4. **Pruebas negativas:** entradas inválidas, IDs inexistentes y acciones prohibidas.
5. **Pruebas de memoria:** ejecución con advertencias del compilador y, cuando esté disponible, AddressSanitizer o Valgrind.

## Ejecución
Compilar con `-Wall -Wextra` y ejecutar `LibrarySystem.exe --test`. La batería integrada comprueba validaciones de fecha y correo. Los casos funcionales se ejecutan manualmente siguiendo `casos_prueba.csv`.

## Criterios de aceptación
- Todas las pruebas básicas deben mostrar PASS.
- No debe permitirse préstamo sin libro, estudiante o empleado válido.
- No debe permitirse préstamo sin disponibilidad.
- Una devolución debe restituir exactamente un ejemplar.
- Los datos deben sobrevivir al cierre y reapertura.
- Los registros vinculados a préstamos activos no deben poder eliminarse.
