# Control del laboratorio de informática – Clases y objetos en C++

**Asignatura:** Lógica de Programación

**Estudiante:** Camilo Salas Jimenez · **Matrícula:** 2025-2431

**Docente:** Gamalier Reyes del Carmen

## 1. Descripción del caso

El laboratorio de informática del **Centro Educativo Los Sabios** controla sus
computadoras en un cuaderno y a veces asigna equipos que ya están ocupados o
dañados. Este programa de consola resuelve el problema con una clase
`Computadora` que permite registrar los equipos y controlar su uso.

### Qué incluye la solución

- Clase `Computadora` con atributos **privados**: `codigo`, `marca`,
  `memoriaRAM`, `disponible` y `danada`.
- Constructor que recibe código, marca y RAM. Todo equipo inicia
  **disponible** y **sin daños**.
- Métodos `get` y `set` (el `setMemoriaRAM` valida que la RAM sea mayor que cero).
- Métodos `asignar()`, `liberar()`, `reportarDano()`, `reparar()` y
  `mostrarInformacion()`.
- Un `vector<Computadora>` donde se guardan al menos tres equipos con datos
  escritos por teclado, agregados con `push_back()`.
- Menú para elegir un equipo, ejecutar operaciones, mostrar todos los equipos y salir.
- Mensajes claros cuando una operación no puede realizarse.

### Restricciones cumplidas

Sin herencia ni polimorfismo, sin atributos públicos, sin variables globales y
sin `goto`.

## 2. Datos de entrada

| Dato | Tipo | Validación |
|------|------|-----------|
| Código del equipo | entero | mayor que cero y no repetido |
| Marca | texto | no vacía |
| Memoria RAM (GB) | entero | mayor que cero |
| Opciones de menú | entero | si no es válida, se vuelve a pedir |

## 3. Proceso

1. Al iniciar, se piden por teclado los datos de **3 equipos**; cada uno se crea
   como objeto `Computadora` y se agrega al vector con `push_back()`.
2. Se muestra el **menú principal**:
   1. Elegir un equipo (por su código) y abrir el submenú de operaciones.
   2. Mostrar todos los equipos.
   3. Registrar otro equipo.
   0. Salir.
3. Reglas de cada operación:
   - **asignar()**: solo si el equipo está disponible y sin daños.
   - **liberar()**: solo si el equipo está ocupado.
   - **reportarDano()**: marca el equipo como dañado (si estaba ocupado, lo libera).
   - **reparar()**: solo si el equipo está dañado.
   - **setMemoriaRAM()**: rechaza valores menores o iguales a cero.
4. Si una operación no se puede realizar, se muestra un mensaje que explica el motivo.

## 4. Salida

Ejemplo de ejecución:

```
=== LABORATORIO DE INFORMATICA - CENTRO EDUCATIVO LOS SABIOS ===

Registre al menos 3 equipos.

Equipo 1 de 3:
  Codigo del equipo: 101
  Marca: Dell
  Memoria RAM (GB): 8
  [OK] Equipo registrado.
...
--- LISTA DE EQUIPOS (3) ---
  Codigo: 101 | Marca: Dell | RAM: 8 GB | Estado: Disponible
  Codigo: 102 | Marca: HP | RAM: 16 GB | Estado: Disponible
  Codigo: 103 | Marca: Lenovo | RAM: 4 GB | Estado: Disponible

  [OK] Equipo 101 asignado correctamente.
  [!] No se puede asignar: el equipo 101 ya esta ocupado.
  [!] No se puede liberar: el equipo 101 no esta ocupado.
  [OK] Dano reportado en el equipo 101.
  [!] No se puede asignar: el equipo 101 esta danado.
```

### Capturas de pantalla

> Capturas del programa funcionando (carpeta `capturas/`):

**Captura 1 – Registro de los 3 equipos.** Se ve la validación de código repetido, RAM igual a cero y entrada no numérica, además del menú principal y la lista inicial de equipos.

![Captura 1 – Registro de equipos, validaciones y lista inicial](capturas/captura1.png)

**Captura 2 – Operaciones sobre el equipo 101** (en cuatro partes).

*Parte 1:* se elige el equipo 101 y se asigna correctamente; al intentar asignarlo otra vez, el programa avisa que ya está ocupado.

![Captura 2, parte 1 – Elegir equipo y asignar](capturas/captura2_parte1.png)

*Parte 2:* se reporta el daño (el equipo ocupado queda liberado), se rechaza asignar un equipo dañado y se repara correctamente.

![Captura 2, parte 2 – Reportar daño, asignar dañado y reparar](capturas/captura2_parte2.png)

*Parte 3:* mensajes de error al reparar un equipo que no está dañado y al liberar uno que no está ocupado; además, el cambio de RAM rechaza `-5` y acepta `16`.

![Captura 2, parte 3 – Errores de reparar/liberar y cambio de RAM](capturas/captura2_parte3.png)

*Parte 4:* se muestra la información del equipo (RAM en 16 GB, estado Disponible) y se vuelve al menú principal.

![Captura 2, parte 4 – Mostrar información y volver al menú](capturas/captura2_parte4.png)

**Captura 3 – Cierre del programa.** Se ve el error al elegir un código inexistente (999), la lista final con el equipo 101 en 16 GB y la salida del programa.

![Captura 3 – Código inexistente, lista final y salida](capturas/captura3.png)

## 5. Cómo ejecutarlo

1. Abrir Visual Studio y crear un proyecto de **Aplicación de consola** en C++.
2. Reemplazar el código por el contenido de `main.cpp`.
3. Compilar y ejecutar (`Ctrl + F5`).
