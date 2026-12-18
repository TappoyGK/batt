#include "eff_env.h"

#include <stdlib.h>
#include <string.h>

struct batt_env_Env {
    int unused;
};

static char *env_text_to_cstr(batt_text t) {
    char *buf = (char *)malloc(t.len + 1);
    if (buf == nullptr) {
        return nullptr;
    }
    if (t.len > 0) {
        memcpy(buf, t.ptr, t.len);
    }
    buf[t.len] = '\0';
    return buf;
}

batt_env_Env *batt_env_create() {
    batt_env_Env *env = (batt_env_Env *)calloc(1, sizeof(batt_env_Env));
    if (env == nullptr) {
        abort();
    }
    return env;
}

void batt_env_destroy(batt_env_Env *env) {
    free(env);
}

batt_env_EnvResult batt_env_Env_get(batt_arena *arena, const batt_env_Env *, batt_text name) {
    char *cname = env_text_to_cstr(name);
    if (cname == nullptr) {
        return (batt_env_EnvResult){ .tag = batt_env_EnvResult_tag_NotFound };
    }
    const char *val = getenv(cname);
    free(cname);
    if (val == nullptr) {
        return (batt_env_EnvResult){ .tag = batt_env_EnvResult_tag_NotFound };
    }
    batt_text res = batt_arena_copy_text(arena, val, strlen(val));
    return (batt_env_EnvResult){
        .tag = batt_env_EnvResult_tag_Found,
        .data = { .Found = res },
    };
}

batt_text batt_env_Env_os_name(batt_arena *, const batt_env_Env *) {
#ifdef __APPLE__
    return BATT_TEXT("darwin");
#elifdef __linux__
    return BATT_TEXT("linux");
#elifdef _WIN32
    return BATT_TEXT("windows");
#else
    return BATT_TEXT("other");
#endif
}
