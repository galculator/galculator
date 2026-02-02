# Usamos Debian Bookworm (estable) como base
FROM debian:bookworm-slim

# Evitar preguntas interactivas durante la instalación
ENV DEBIAN_FRONTEND=noninteractive

# Instalamos las herramientas de compilación y dependencias de galculator
# - build-essential: GCC, Make, etc.
# - autotools-dev, autoconf, automake, libtool: Para generar el sistema de build
# - intltool, gettext: Para internacionalización
# - flex: Generador de analizadores léxicos (necesario para el modo fórmula)
# - libgtk-3-dev: Headers de desarrollo para GTK3
# - pkg-config: Para encontrar las librerías instaladas
RUN apt-get update && apt-get install -y \
    build-essential \
    autoconf \
    automake \
    libtool \
    intltool \
    gettext \
    flex \
    libgtk-3-dev \
    pkg-config \
    && rm -rf /var/lib/apt/lists/*

# Directorio de trabajo dentro del contenedor
WORKDIR /app

# Comando por defecto: compilar el proyecto
# Asume que el código fuente se montará en /app
CMD ["/bin/bash", "-c", "./autogen.sh && ./configure && make"]
