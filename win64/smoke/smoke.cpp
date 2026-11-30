// Smoke test for openscada-builder:win64: links the libraries the OpenSCADA
// core needs on Windows (PCRE, dlfcn-win32, iconv, Qt5Core, winpthreads) and
// runs under wine.
#include <cstdio>
#include <pthread.h>
#include <dlfcn.h>
#include <iconv.h>
#include <pcre.h>
#include <QString>

static void *worker(void *arg) { *static_cast<int *>(arg) = 42; return nullptr; }

int main()
{
    const char *err; int erroff;
    pcre *re = pcre_compile("^open(scada)$", 0, &err, &erroff, nullptr);
    int ov[6];
    int rc = re ? pcre_exec(re, nullptr, "openscada", 9, 0, 0, ov, 6) : -100;

    void *h = dlopen("kernel32.dll", RTLD_NOW);
    void *sym = h ? dlsym(h, "GetTickCount") : nullptr;

    iconv_t cd = iconv_open("UTF-8", "CP1251");
    bool iconvOk = cd != (iconv_t)-1;
    if (iconvOk) iconv_close(cd);

    int val = 0; pthread_t th;
    pthread_create(&th, nullptr, worker, &val);
    pthread_join(th, nullptr);

    QString q = QString::fromUtf8("OpenSCADA");

    std::printf("pcre=%d dlsym=%s iconv=%s pthread=%d qt=%s\n", rc, sym ? "ok" : "FAIL",
                iconvOk ? "ok" : "FAIL", val, q.toUtf8().constData());
    return (rc == 2 && sym && iconvOk && val == 42 && q.size() == 9) ? 0 : 1;
}
