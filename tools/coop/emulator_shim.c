// Headless integration test adapter; uses mGBA's public C API.
// Build with: cc -shared -fPIC emulator_shim.c -o emulator_shim.so -lmgba
#include <mgba/core/core.h>
#include <mgba/core/config.h>
#include <mgba/core/log.h>
#include <mgba/core/scripting.h>
#include <mgba/script/context.h>
#include <mgba/internal/script/lua.h>
#include <mgba-util/vfs.h>
#include <stdlib.h>
#include <stdio.h>

struct TestEmulator { struct mCore *core; color_t pixels[240 * 160]; struct mScriptContext *script; struct mScriptEngineContext *lua; };
static void quiet_log(struct mLogger *logger, int category, enum mLogLevel level, const char *format, va_list args) {
    (void)logger;
    const char *name = mLogCategoryName(category);
    if ((level & (mLOG_FATAL | mLOG_ERROR)) || (name && !strstr(name, "GBA"))) {
        fprintf(stderr, "mGBA %s: ", name ? name : "");
        vfprintf(stderr, format, args);
        fputc('\n', stderr);
    }
}
static struct mLogger logger = { .log = quiet_log };

void *tc_open(const char *path)
{
    struct TestEmulator *e = calloc(1, sizeof(*e));
    mLogSetDefaultLogger(&logger);
    if (!e) return NULL;
    e->core = mCoreFind(path);
    if (!e->core || !e->core->init(e->core)) { free(e); return NULL; }
    mCoreInitConfig(e->core, NULL);
    mCoreConfigSetDefaultValue(&e->core->config, "idleOptimization", "remove");
    mCoreLoadConfig(e->core);
    if (!mCoreLoadFile(e->core, path)) { e->core->deinit(e->core); free(e); return NULL; }
    e->core->setVideoBuffer(e->core, e->pixels, 240);
    e->core->reset(e->core);
    return e;
}
void tc_close(struct TestEmulator *e) { if (e->script) { mScriptContextDeinit(e->script); free(e->script); } e->core->deinit(e->core); free(e); }
unsigned tc_script(struct TestEmulator *e, const char *path)
{
    if (!e->script) {
        e->script = calloc(1, sizeof(*e->script));
        mScriptContextInit(e->script);
        mScriptContextAttachStdlib(e->script);
        mScriptContextAttachLogger(e->script, &logger);
        mScriptContextAttachSocket(e->script);
        e->lua = mScriptContextRegisterEngine(e->script, mSCRIPT_ENGINE_LUA);
        mScriptContextAttachCore(e->script, e->core);
    }
    if (!mScriptContextLoadFile(e->script, path)) return 0;
    // mGBA 0.10's load API compiles but does not execute the script.
    if (!e->lua->run(e->lua)) {
        fprintf(stderr, "Lua error: %s\n", e->lua->getError(e->lua));
        return 0;
    }
    return 1;
}
void tc_frame(struct TestEmulator *e, unsigned keys) {
    e->core->setKeys(e->core, keys);
    e->core->runFrame(e->core);
    // mGBA 0.10 frontends dispatch scripting frame callbacks themselves.
    if (e->script) mScriptContextTriggerCallback(e->script, "frame");
}
unsigned tc_read(struct TestEmulator *e, unsigned addr) { return e->core->busRead8(e->core, addr); }
void tc_write(struct TestEmulator *e, unsigned addr, unsigned val) { e->core->busWrite8(e->core, addr, val); }
void *tc_pixels(struct TestEmulator *e) { return e->pixels; }
unsigned tc_save_size(struct TestEmulator *e) { void *data; size_t n = e->core->savedataClone(e->core, &data); free(data); return n; }
unsigned tc_save(struct TestEmulator *e, void *out) { void *data; size_t n = e->core->savedataClone(e->core, &data); if (n) memcpy(out, data, n); free(data); return n; }
unsigned tc_restore(struct TestEmulator *e, const void *data, unsigned size) { return e->core->savedataRestore(e->core, data, size, false); }
