# Guía rápida de CMake para `mllib`

Esta guía se usa desde la terminal, **situada en la raíz del proyecto**:

```bash
cd /home/nicolas/mllib
```

## Qué hay en este proyecto

- `CMakeLists.txt`: le dice a CMake cómo construir el programa y registrar la prueba.
- `include/Matrix2D.hpp`: implementación de la clase plantilla `Matrix2D`.
- `tests/test.cpp`: contiene `main()` y genera el ejecutable `matrix2d_tests`.
- `build/`: archivos generados por CMake y el ejecutable compilado.

Por ahora `main.cpp` está vacío y **no forma parte** de ningún ejecutable definido en `CMakeLists.txt`.

## Flujo habitual

### 1. Configurar

```bash
cmake -S . -B build
```

`-S .` indica que el código fuente y `CMakeLists.txt` están en el directorio actual. `-B build` indica dónde guardar los archivos de compilación. Hazlo la primera vez y cuando cambies la configuración del proyecto.

### 2. Compilar

```bash
cmake --build build
```

Compila `tests/test.cpp` y crea `build/matrix2d_tests`. Vuelve a ejecutar este comando después de cambiar el código. Si hay errores de C++, aparecerán aquí; CTest no puede ejecutar una compilación fallida.

### 3. Ejecutar el programa de prueba directamente

```bash
./build/matrix2d_tests
```

Este comando muestra las matrices y demás mensajes que imprime `tests/test.cpp`.

### 4. Ejecutar la prueba con CTest

```bash
ctest --test-dir build --output-on-failure
```

CTest ejecuta las pruebas registradas mediante `add_test()` en `CMakeLists.txt`. `--output-on-failure` muestra la salida del programa si la prueba falla. Si quieres ver la salida incluso cuando pasa:

```bash
ctest --test-dir build -V
```

**Importante:** CTest no compila por sí solo. Compila primero con `cmake --build build`. Además, la línea `All test passed 5/5.` de `test.cpp` es solo un mensaje: actualmente el programa no compara resultados esperados ni usa aserciones. CTest marcará la prueba como aprobada mientras el programa termine con código `0`.

## Comandos útiles

Ver las pruebas registradas, sin ejecutarlas:

```bash
ctest --test-dir build -N
```

Compilar únicamente el ejecutable de pruebas:

```bash
cmake --build build --target matrix2d_tests
```

Compilar en paralelo:

```bash
cmake --build build --parallel
```

Limpiar los archivos compilados y conservar la configuración de CMake:

```bash
cmake --build build --target clean
```

Después de limpiar, usa `cmake --build build` para compilar de nuevo.

## Si algo falla

- **`CMakeLists.txt` no encontrado:** asegúrate de estar en `/home/nicolas/mllib` antes de ejecutar `cmake -S . -B build`.
- **Error durante `cmake --build build`:** lee la primera línea que mencione un archivo `.cpp` o `.hpp` y una línea de código; corrige ese error y vuelve a compilar.
- **`No tests were found`:** configura con `cmake -S . -B build` y comprueba que ejecutas `ctest --test-dir build`, no `ctest` desde la raíz.
- **Modificaste `test.cpp` pero CTest muestra resultados anteriores:** ejecuta `cmake --build build` antes de `ctest`.

## Resumen para copiar

```bash
cd /home/nicolas/mllib
cmake -S . -B build
cmake --build build
./build/matrix2d_tests
ctest --test-dir build --output-on-failure
```
