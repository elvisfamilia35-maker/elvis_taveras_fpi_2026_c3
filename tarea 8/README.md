# Library System — Sistema de Gestión de Biblioteca

Proyecto académico en lenguaje C, preparado para Code::Blocks en Windows 10/11.

## Funcionalidades

- Gestión de libros: registrar, listar, buscar y eliminar.
- Gestión de estudiantes: registrar, listar y eliminar.
- Gestión de empleados: registrar, listar y eliminar.
- Préstamos: asociación de libro, estudiante y empleado; fecha de préstamo y vencimiento.
- Devoluciones: fecha efectiva, actualización de ejemplares disponibles.
- Persistencia en JSON.
- Memoria dinámica con `malloc`, `realloc` y `free`.
- Validaciones de campos, correo, fechas y reglas de negocio.

## Requisitos

- Code::Blocks con compilador MinGW/GCC.
- C99 o posterior.
- No requiere instalar bibliotecas externas: incluye una biblioteca JSON pequeña en `src/json.c`.

## Abrir y compilar en Code::Blocks

**Opción recomendada:** descomprima el ZIP y abra directamente `LibrarySystem.cbp` desde Code::Blocks con **File > Open**. Luego use **Build > Build and run**. El proyecto ya incluye las rutas de `src/main.c`, `src/json.c` y `include`.

Si desea crear el proyecto manualmente:

1. Descomprima `LibrarySystem_C_OpenSpec.zip` en una carpeta donde tenga permisos de escritura.
2. Abra Code::Blocks.
3. Seleccione **File > New > Project > Console application**.
4. Seleccione lenguaje **C** y nombre el proyecto `LibrarySystem`.
5. Guarde el proyecto dentro de la carpeta raíz `LibrarySystem_C_OpenSpec`.
6. En el panel **Projects**, elimine el `main.c` de ejemplo si Code::Blocks lo creó.
7. Añada `src/main.c` y `src/json.c` al proyecto: clic derecho sobre el proyecto > **Add files...**.
8. En **Project > Build options > Search directories > Compiler**, agregue `include`.
9. En **Project > Build options > Compiler settings**, asegúrese de usar estándar GNU C99 o GNU C11 si aparece la opción.
10. Compile con **Build > Build and run**.

También puede crear un proyecto vacío y agregar ambos `.c` y la carpeta `include`.

## Importante: carpeta de datos

El programa usa la ruta relativa `data/biblioteca.json`. Ejecútelo desde la carpeta raíz del proyecto para que encuentre la carpeta `data`. Si no existe el archivo, el programa comenzará con listas vacías. La carpeta `data` ya incluye un JSON inicial.

## Pruebas rápidas

Desde una terminal abierta en la carpeta raíz, compile:

```bash
gcc -std=c99 -Wall -Wextra -Iinclude src/main.c src/json.c -o LibrarySystem.exe
```

Ejecute la batería básica:

```bash
LibrarySystem.exe --test
```

Ejecute la aplicación:

```bash
LibrarySystem.exe
```

En Code::Blocks, para ejecutar `--test`, configure **Project > Set programs' arguments...** con `--test`.

## Formato de fechas

Se utiliza `AAAA-MM-DD`, por ejemplo `2026-12-10`. La fecha debe existir en el calendario y la fecha de vencimiento debe ser posterior a la fecha de préstamo.

## Reglas de negocio implementadas

- No se presta un libro si no hay ejemplares disponibles.
- Un préstamo requiere libro, estudiante y empleado previamente registrados.
- No se elimina un libro o estudiante si tiene préstamos activos.
- No se elimina un empleado que figure en el historial de préstamos.
- No se registra dos veces la devolución del mismo préstamo.
- La devolución no puede ser anterior a la fecha del préstamo.

## Limitaciones conocidas de esta versión

- La interfaz es TUI, no una interfaz gráfica de ventanas.
- La búsqueda de libros distingue mayúsculas/minúsculas.
- Las fechas se validan como fechas reales y se comparan en formato ISO, pero no se consulta automáticamente la fecha del sistema para impedir préstamos futuros.
- La aplicación está pensada para un usuario local; no implementa autenticación ni concurrencia entre varios equipos.
- Para un entorno real se recomienda añadir copias de seguridad automáticas, bitácora, edición de registros y bloqueo de archivos.

## Estructura

```text
LibrarySystem_C_OpenSpec/
├── src/
│   ├── main.c
│   └── json.c
├── include/
│   └── json.h
├── data/
│   └── biblioteca.json
├── tests/
│   ├── plan_pruebas.md
│   └── casos_prueba.csv
├── docs/
│   ├── plan_interfaz.md
│   └── manual_usuario.md
└── openspec/
    ├── project.md
    └── changes/library-management/
        ├── proposal.md
        ├── design.md
        ├── tasks.md
        └── specs/library/spec.md
```
