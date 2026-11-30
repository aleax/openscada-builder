# openscada-builder:win64 — крос-тулчейн OpenSCADA під Windows x64 (MinGW-w64).
#
# Debian не пакує Qt5 і бібліотеки під MinGW, тому їх збирає MXE
# (https://github.com/mxe/mxe) з вихідних кодів: довго (години), тому образ
# збирається в CI і публікується готовим. Ціль — x86_64-w64-mingw32.shared
# (DLL, posix-потоки). wine — для smoke-тестів .exe.
ARG DEBIAN_RELEASE=trixie

# ---- stage 1: MXE build ----------------------------------------------------
FROM debian:${DEBIAN_RELEASE}-slim AS mxe

ARG DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
      ca-certificates git wget make patch perl python3 python3-mako python3-packaging \
      ruby sed bash autoconf automake autopoint libtool libtool-bin libltdl-dev \
      bison flex gperf intltool gettext g++ pkg-config libssl-dev libxml-parser-perl \
      bzip2 lzip p7zip-full unzip xz-utils \
      libgdk-pixbuf2.0-bin python3-yaml openssl python-is-python3 \
 && rm -rf /var/lib/apt/lists/*

# Закріплений коміт MXE — відтворювані збірки; оновлювати свідомо.
ARG MXE_COMMIT=b738c9dca199b68ee6581fcbf54f37119e6b8f1a
ARG MXE_TARGET=x86_64-w64-mingw32.shared
ARG JOBS=4
RUN git clone https://github.com/mxe/mxe /opt/mxe \
 && git -C /opt/mxe checkout -q ${MXE_COMMIT}

# Залежності OpenSCADA, які є в MXE. Немає: qtwebengine (не існує під MinGW),
# net-snmp, firebird, openldap — ці модулі на Windows вимикаються.
# Три шари (компілятор → бібліотеки → Qt): кожен кешується окремо, тож
# обрив або таймаут CI не губить уже зібране.
ARG MXE_MAKE="make MXE_TARGETS=${MXE_TARGET} JOBS=${JOBS} -j2"
RUN cd /opt/mxe && ${MXE_MAKE} cc && make clean-junk
RUN cd /opt/mxe && ${MXE_MAKE} pcre libiconv gettext dlfcn-win32 openssl sqlite \
      libxml2 zlib fftw gd portaudio postgresql mariadb-connector-c \
 && make clean-junk
RUN cd /opt/mxe && ${MXE_MAKE} qtbase qtsvg qtmultimedia qttools && make clean-junk
# Нові пакети — окремими шарами нижче, щоб не інвалідувати кеш попередніх.
# PCRE2: trunk OpenSCADA (>= r3077) бере його замість PCRE1.
RUN cd /opt/mxe && ${MXE_MAKE} pcre2 && make clean-junk

# ---- stage 2: runtime image ---------------------------------------------
FROM debian:${DEBIAN_RELEASE}-slim

ARG DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
      ca-certificates git make file xz-utils \
      autoconf automake libtool pkg-config gettext bison \
      wine wine64 \
 && rm -rf /var/lib/apt/lists/*

ARG MXE_TARGET=x86_64-w64-mingw32.shared
# MXE не переміщуваний — той самий шлях, що й при збірці.
COPY --from=mxe /opt/mxe/usr /opt/mxe/usr

ENV MXE_TARGET=${MXE_TARGET} \
    PATH=/opt/mxe/usr/bin:${PATH} \
    WINEDEBUG=-all \
    LANG=C.UTF-8
# DLL для запуску під wine: рантайм MinGW, бібліотеки, Qt5.
ENV WINEPATH="/opt/mxe/usr/${MXE_TARGET}/bin;/opt/mxe/usr/${MXE_TARGET}/qt5/bin"

COPY smoke /opt/smoke
WORKDIR /src
