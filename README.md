# Sonic Mania DS – v0.1 (pantalla inicial)

Este proyecto es un prototipo mínimo de homebrew para Nintendo DS/DSi.

## Qué hace
- Muestra una pantalla de título de prueba.
- El texto `PRESS START` parpadea.
- Al pulsar **START** o **A**, cambia a una pantalla `READY`.
- No incluye todavía gráficos originales, música ni código del juego.

## Requisitos
- devkitPro instalado.
- Paquetes `devkitARM` y `libnds`.
- Entorno de compilación devkitPro con `DEVKITARM` configurado.
- El `Makefile` utiliza las reglas oficiales de Nintendo DS: `$(DEVKITARM)/ds_rules`.

## Compilar
Desde esta carpeta, ejecutar:

```sh
make
```

Si la compilación termina correctamente, se genera `sonic_mania_ds_v01.nds`.

## Probar
Copiar el `.nds` generado a una tarjeta SD compatible o abrirlo en un emulador de Nintendo DS.

## Controles
- `START` o `A`: salir de la pantalla de título y mostrar `READY`.

## Próximo paso
Sustituir el texto provisional por los gráficos de título originales ya preparados para la resolución de Nintendo DS (256×192).
