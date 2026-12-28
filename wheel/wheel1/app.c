
// The part of a program made by 'app' that does not depend on the source. Between the program and C, a
// text is UTF-8; inside, it is a sequence of characters.

// Every call of an entry has memory of its own, which is gone when it returns.
[[maybe_unused]] static wh_memory wh_enter(void) {
    wh_memory before = wh_here;
    wh_here = (wh_memory){ .from = Wheel_Allocator__create() };
    return before;
}

[[maybe_unused]] static void wh_leave(wh_memory before) {
    Wheel_Allocator__destroy(wh_here.from);
    wh_here = before;
}

// The number of characters. A text from C that is not UTF-8 breaks the rules of the boundary.
[[maybe_unused]] static size_t wh_decode(Wheel_Text a, wh_char *out) {
    static const wh_char least[] = { 0, 0x80, 0x800, 0x10000 };
    size_t len = 0;
    for (size_t i = 0; i < a.bytes; len++) {
        wh_char c = a.data[i++];
        size_t more = c < 0x80 ? 0 : c < 0xC0 ? 4 : c < 0xE0 ? 1 : c < 0xF0 ? 2 : c < 0xF8 ? 3 : 4;
        if (more == 4 || a.bytes - i < more) wh_stop("a text from C is not UTF-8");
        if (more > 0) c &= 0x3Fu >> more;
        for (size_t k = 0; k < more; k++) {
            if ((a.data[i] & 0xC0) != 0x80) wh_stop("a text from C is not UTF-8");
            c = c << 6 | (a.data[i++] & 0x3F);
        }
        if (c < least[more] || c > 0x10FFFF || (c >= 0xD800 && c < 0xE000)) wh_stop("a text from C is not UTF-8");
        if (out != nullptr) out[len] = c;
    }
    return len;
}

[[maybe_unused]] static Wheel_Text wh_encode(Wheel_Allocator *to, const wh_char *s, size_t len) {
    size_t bytes = 0;
    for (size_t i = 0; i < len; i++) bytes += s[i] < 0x80 ? 1 : s[i] < 0x800 ? 2 : s[i] < 0x10000 ? 3 : 4;
    unsigned char *data = Wheel_Allocator__alloc(to, bytes, 1), *p = data;
    for (size_t i = 0; i < len; i++) {
        wh_char c = s[i];
        int more = c < 0x80 ? 0 : c < 0x800 ? 1 : c < 0x10000 ? 2 : 3;
        *p++ = (unsigned char)(more == 0 ? c : (0xFF00u >> (more + 1) & 0xFF) | c >> 6 * more);
        while (more-- > 0) *p++ = (unsigned char)(0x80 | (c >> 6 * more & 0x3F));
    }
    return (Wheel_Text){ bytes, data };
}

#define WH_CARRY_TEXT(N) \
    [[maybe_unused]] static wh_t##N wh_in_##N(Wheel_Text a) { \
        size_t len = wh_decode(a, nullptr); \
        wh_room *room; \
        wh_char *items = wh_items_##N(len, len, &room); \
        wh_decode(a, items); \
        return (wh_t##N){ len, items, room }; \
    } \
    [[maybe_unused]] static Wheel_Text wh_out_##N(Wheel_Allocator *to, wh_t##N a) { return wh_encode(to, a.items, a.len); }

#define WH_CARRY_TEXTS(N, K) \
    [[maybe_unused]] static wh_t##N wh_in_##N(Wheel_Texts a) { \
        wh_room *room; \
        wh_t##K *items = wh_items_##N(a.len, a.len, &room); \
        for (size_t i = 0; i < a.len; i++) items[i] = wh_in_##K(a.items[i]); \
        return (wh_t##N){ a.len, items, room }; \
    } \
    [[maybe_unused]] static Wheel_Texts wh_out_##N(Wheel_Allocator *to, wh_t##N a) { \
        Wheel_Text *items = Wheel_Allocator__alloc(to, a.len, sizeof *items); \
        for (size_t i = 0; i < a.len; i++) items[i] = wh_out_##K(to, a.items[i]); \
        return (Wheel_Texts){ a.len, items }; \
    }
