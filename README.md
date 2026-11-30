# Portafolio — Josefa Pinedo Devia

Sitio estático (HTML, CSS y JS) listo para publicar en GitHub Pages.

## Estructura

- `index.html`: inicio, grilla de proyectos, sobre mí y contacto
- `proyectos/`: una página por proyecto
- `img/<proyecto>/`: imágenes optimizadas (`cover.jpg` es la portada de la grilla; `t_` son miniaturas)
- `video/`: videos comprimidos
- `codigo/`: archivos `.ino` descargables
- `css/style.css` y `js/main.js`: estilo e interacción

## Publicar en GitHub Pages

1. En GitHub, crea un repositorio nuevo y público. Si lo llamas `TU-USUARIO.github.io`, la dirección queda en la raíz; con otro nombre queda en `TU-USUARIO.github.io/nombre-del-repo`.
2. Entra al repositorio, elige **Add file → Upload files** y arrastra **el contenido** de esta carpeta (no la carpeta misma), de modo que `index.html` quede en la raíz. Confirma con **Commit changes**.
3. Ve a **Settings → Pages**, y en *Source* elige **Deploy from a branch**, rama `main`, carpeta `/ (root)`. Guarda.
4. En uno o dos minutos el sitio aparece en la dirección que muestra esa misma página.

## Tipografía (PP Neue Montreal)

El sitio usa PP Neue Montreal. La licencia no permite incluir los archivos de la fuente en este paquete, así que tienes que descargarla gratis en https://pangrampangram.com/products/neue-montreal (versión free to try, que sirve para uso personal y portafolios). Después copia `PPNeueMontreal-Book.otf`, `PPNeueMontreal-Medium.otf` y `PPNeueMontreal-Italic.otf` a la carpeta `fonts/`. Mientras no estén ahí, el sitio se ve con Helvetica o Arial.

## Editar textos

Los textos de cada proyecto están directamente en `proyectos/<proyecto>.html`, dentro de `<div class="p-text">`. Los de inicio están en `index.html`.
