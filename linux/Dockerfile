# openscada-builder:linux — тулчейн збірки OpenSCADA під Linux (Qt5 desktop).
#
# Набір пакетів — Build-Depends з апстрімного data/debian/control (Debian —
# рідна платформа для нього). Код OpenSCADA в образ не входить: монтується
# при запуску (див. README).
ARG DEBIAN_RELEASE=trixie
FROM debian:${DEBIAN_RELEASE}-slim

ARG DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
      ca-certificates curl bzip2 git make file xz-utils socat procps \
      build-essential autoconf automake libtool pkg-config gettext bison \
      sqlite3 libsqlite3-dev libxml2-dev libssl-dev libgd-dev zlib1g-dev libpcre2-dev \
      default-libmysqlclient-dev libpq-dev firebird-dev libldap-dev \
      libsensors-dev portaudio19-dev libcomedi-dev libfftw3-dev libsnmp-dev \
      qtbase5-dev qttools5-dev qttools5-dev-tools libqt5svg5-dev libqt5x11extras5-dev \
      qtwebengine5-dev qtmultimedia5-dev \
 && rm -rf /var/lib/apt/lists/*

# PCRE: trunk OpenSCADA >= r3077 бере PCRE2 (libpcre2-dev вище); старіший код
# (r3012 і раніше, гілки 0.8/0.9) вимагає PCRE1 — pcre.h, pcre16, pcre32, —
# а з Debian 13 libpcre3-dev прибрано. Остання версія PCRE1 — 8.45; URL і
# SHA256 як у MXE.
ARG PCRE_VERSION=8.45
ARG PCRE_SHA256=4dae6fdcd2bb0bb6c37b5f97c33c2be954da743985369cddac3546e3218bffb8
RUN set -e; cd /tmp \
 && curl -fsSL -o pcre.tar.bz2 \
      "https://downloads.sourceforge.net/project/pcre/pcre/${PCRE_VERSION}/pcre-${PCRE_VERSION}.tar.bz2" \
 && echo "${PCRE_SHA256}  pcre.tar.bz2" | sha256sum -c - \
 && tar xjf pcre.tar.bz2 && cd "pcre-${PCRE_VERSION}" \
 && ./configure --prefix=/usr/local --disable-static --disable-cpp \
      --enable-utf --enable-unicode-properties --enable-pcre16 --enable-pcre32 --enable-jit \
 && make -j"$(nproc)" && make install && ldconfig \
 && cd / && rm -rf /tmp/pcre*

ENV LANG=C.UTF-8
WORKDIR /src
