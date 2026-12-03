# openscada-builder

Docker-образи з тулчейном для збірки [OpenSCADA](https://oscada.org).
Основа — `debian:trixie-slim`. Код OpenSCADA в образи не входить — монтується
при запуску.

| Тег | Для чого | Що всередині |
|---|---|---|
| `linux` | збірка під Linux (Qt5 desktop) | `Build-Depends` з апстрімного `data/debian/control`; PCRE2 (`libpcre2-dev`, для trunk ≥ r3077) і PCRE1 8.45 з вихідних кодів для старішого коду (з Debian 13 `libpcre3-dev` прибрано) |
| `win64` | крос-збірка під Windows x64 | [MXE](https://github.com/mxe/mxe), ціль `x86_64-w64-mingw32.shared`: gcc, Qt5 (base, svg, multimedia, tools), pcre, pcre2, libiconv, gettext, dlfcn-win32, OpenSSL, sqlite, libxml2, zlib, fftw, gd, portaudio, libpq, mariadb-connector-c, libarchive і `bsdtar.exe` (резервні копії проєктів OpenSCADA); wine для тестів |

Образи публікуються у два реєстри з однаковими тегами:
`ghcr.io/aleax/openscada-builder` (основний для автоматики: без жорсткого
ліміту анонімних завантажень) і `docker.io/<DOCKERHUB_USERNAME>/openscada-builder`.

Кожен тег також публікується з датою (`linux-20261130`) і коротким SHA
коміту (`linux-1a2b3c4`). Для відтворюваності закріплюйтеся на датованому тегу.

## Використання

```sh
# Linux
docker run --rm -v "$PWD:/src" -u "$(id -u):$(id -g)" <namespace>/openscada-builder:linux \
  sh -c 'autoreconf -if && ./configure --disable-static && make -j"$(nproc)"'

# Windows (крос), запуск під wine
docker run --rm -v "$PWD:/src" <namespace>/openscada-builder:win64 \
  sh -c './configure --host=$MXE_TARGET ... && make && wine src_call/.libs/openscada.exe --help'
```

Для `linux`: gcc 14 у Debian 13 вважає деякі C-діагностики помилками за
замовчуванням, а trunk OpenSCADA їх ще містить (напр. `DAQ.Siemens`,
`nodave.c`). Поки код не виправлено, передавайте в `configure`:
`CFLAGS="-g -O2 -Wno-error=implicit-function-declaration -Wno-error=incompatible-pointer-types -Wno-error=int-conversion"`.

У win64 немає (модулі на Windows вимикаються): Qt WebEngine (під MinGW не
існує), net-snmp, Firebird, OpenLDAP.

## CI

`.github/workflows/build.yml`: збірка обох образів, smoke-тести (linux — повна
збірка trunk OpenSCADA з приватного дзеркала `aleax/openscada-private` через
read-only deploy key, секрет `OPENSCADA_PRIVATE_DEPLOY_KEY`; без нього — з
публічного дзеркала; win64 — крос-компіляція тестової
програми з Qt5/PCRE/dlfcn/iconv і запуск під wine), публікація на Docker Hub.
Шари MXE кешуються в GHCR (`:buildcache-win64`; кешу GitHub Actions у 10 ГБ
на них не вистачає), щоб не перезбирати Qt щоразу.

`.github/workflows/svn-sync.yml`: щоденна синхронізація SVN апстріму
(`http://oscada.org/svn`, `git svn` з `rewriteRoot svn://oscada.org` — ті самі
хеші, що й в історії дзеркал) у публічне дзеркало `aleax/openscada`:
`trunk/OpenSCADA` → `master`, `tags/openscada_0.9` → `openscada_0.9`,
`tags/openscada_0.8.0` → `openscada_0.8.0` (список — `BRANCHES` у workflow), лише
перемотування. Пушить лише із секретом `OPENSCADA_PUBLIC_DEPLOY_KEY` (deploy key
із записом у `aleax/openscada`); перед пушем звіряє коміти з приватним
дзеркалом; без секрету або при зміні workflow — пробний прогін зі звітом.

Публікація: GHCR — через вбудований `GITHUB_TOKEN`, нічого налаштовувати не
треба. Docker Hub вимагає:
- змінна репо `DOCKERHUB_USERNAME` — namespace на Docker Hub;
- секрет репо `DOCKERHUB_TOKEN` — Docker Hub access token (Read & Write).

Без них Docker Hub пропускається (з попередженням у лозі). Пушить лише
`main` (push, розклад, ручний запуск), не PR.
