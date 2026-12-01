# openscada-builder:win64 — крос-тулчейн OpenSCADA під Windows x64 (MinGW-w64).
#
# Debian не пакує Qt5 і бібліотеки під MinGW, тому їх збирає MXE
# (https://github.com/mxe/mxe) з вихідних кодів: довго (години), тому образ
# збирається в CI і публікується готовим. Ціль — x86_64-w64-mingw32.shared
# (DLL, posix-потоки). wine — для smoke-тестів .exe.
ARG DEBIAN_RELEASE=trixie

# MXE збирається кількома стадіями (база → компілятор → бібліотеки → Qt →
# додаткові), а CI збирає їх послідовними кроками з окремим експортом кешу:
# buildx зберігає кеш лише після успішної збірки, тож без цього збій на
# бібліотеках чи Qt губив би й уже зібраний компілятор. Нові пакети — в
# останню стадію, щоб не інвалідувати кеш попередніх.
ARG MXE_TARGET=x86_64-w64-mingw32.shared
ARG JOBS=4

# ---- MXE: base ---------------------------------------------------------------
FROM debian:${DEBIAN_RELEASE}-slim AS mxe-base

ARG DEBIAN_FRONTEND=noninteractive
# Останній рядок — хост-залежності glib, яку MXE збирає для build-машини:
# без системного PCRE2 meson пробує завантажити його з wrapdb і падає.
RUN apt-get update && apt-get install -y --no-install-recommends \
      ca-certificates git wget make patch perl python3 python3-mako python3-packaging \
      ruby sed bash autoconf automake autopoint libtool libtool-bin libltdl-dev \
      bison flex gperf intltool gettext g++ pkg-config libssl-dev libxml-parser-perl \
      bzip2 lzip p7zip-full unzip xz-utils \
      libgdk-pixbuf2.0-bin python3-yaml openssl python-is-python3 \
      libpcre2-dev libffi-dev zlib1g-dev \
 && rm -rf /var/lib/apt/lists/*

# Закріплений коміт MXE — відтворювані збірки; оновлювати свідомо.
ARG MXE_COMMIT=b738c9dca199b68ee6581fcbf54f37119e6b8f1a
RUN git clone https://github.com/mxe/mxe /opt/mxe \
 && git -C /opt/mxe checkout -q ${MXE_COMMIT}

# ---- MXE: cross compiler -----------------------------------------------------
FROM mxe-base AS mxe-cc
ARG MXE_TARGET
ARG JOBS
RUN cd /opt/mxe && make MXE_TARGETS=${MXE_TARGET} JOBS=${JOBS} -j2 cc && make clean-junk

# ---- MXE: libraries ----------------------------------------------------------
# Немає в MXE: qtwebengine (не існує під MinGW), net-snmp, firebird, openldap —
# ці модулі на Windows вимикаються.
FROM mxe-cc AS mxe-libs
ARG MXE_TARGET
ARG JOBS
RUN cd /opt/mxe && make MXE_TARGETS=${MXE_TARGET} JOBS=${JOBS} -j2 \
      pcre pcre2 libiconv gettext dlfcn-win32 openssl sqlite libxml2 zlib fftw gd \
      portaudio postgresql mariadb-connector-c \
 && make clean-junk

# ---- MXE: Qt5 ----------------------------------------------------------------
FROM mxe-libs AS mxe-qt
ARG MXE_TARGET
ARG JOBS
RUN cd /opt/mxe && make MXE_TARGETS=${MXE_TARGET} JOBS=${JOBS} -j2 \
      qtbase qtsvg qtmultimedia qttools \
 && make clean-junk

# ---- MXE: additions (append new packages here) -------------------------------
FROM mxe-qt AS mxe

# ---- stage 2: runtime image ---------------------------------------------
FROM debian:${DEBIAN_RELEASE}-slim

ARG DEBIAN_FRONTEND=noninteractive
# sqlite3 — make install OpenSCADA генерує демо-БД з SQL-дампів; procps — pgrep/kill;
# socat — віртуальні пари послідовних портів (pty) для тестів Transport.Serial;
# xvfb, x11-apps (xwd), netpbm, шрифти — Qt-UI під wine на віртуальному дисплеї і скриншоти
# для керування станцією під wine.
RUN apt-get update && apt-get install -y --no-install-recommends \
      ca-certificates git make file xz-utils \
      autoconf automake libtool pkg-config gettext bison \
      sqlite3 procps socat \
      xvfb x11-apps netpbm fonts-wine fonts-dejavu-core \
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
