#include "src_frontend.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "frontend/ast/ast.h"

extern FILE *yyin;
extern int yyparse(void);
extern int parse_error;
void yyrestart(FILE *input_file);

typedef struct {
    char **items;
    size_t len;
    size_t cap;
} string_list_t;

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} text_buffer_t;

typedef struct {
    char *name;
    int param_count;
    int is_native;
    char *native_name;
} func_info_t;

typedef struct {
    func_info_t *items;
    size_t len;
    size_t cap;
} func_list_t;

typedef struct {
    string_list_t params;
    string_list_t locals;
    string_list_t break_targets;
    text_buffer_t code;
    const func_list_t *functions;
    int next_temp;
    int next_label;
    int ok;
} lower_ctx_t;

static char *dup_cstr(const char *s) {
    size_t n;
    char *copy;
    if (s == NULL) {
        return NULL;
    }
    n = strlen(s) + 1u;
    copy = (char *)malloc(n);
    if (copy != NULL) {
        memcpy(copy, s, n);
    }
    return copy;
}

static const char *after_colon(const char *label) {
    const char *colon;
    if (label == NULL) {
        return "";
    }
    colon = strchr(label, ':');
    return (colon == NULL) ? label : (colon + 1);
}

static int label_is(const ASTNode *node, const char *label) {
    return node != NULL && node->label != NULL && strcmp(node->label, label) == 0;
}

static int token_kind_is(const ASTNode *node, const char *kind) {
    size_t n;
    if (node == NULL || node->label == NULL || kind == NULL) {
        return 0;
    }
    n = strlen(kind);
    return strncmp(node->label, kind, n) == 0 && node->label[n] == ':';
}

static const char *token_value(const ASTNode *node) {
    return after_colon(node != NULL ? node->label : NULL);
}

static void sl_init(string_list_t *list) {
    memset(list, 0, sizeof(*list));
}

static void sl_free(string_list_t *list) {
    size_t i;
    if (list == NULL) {
        return;
    }
    for (i = 0; i < list->len; ++i) {
        free(list->items[i]);
    }
    free(list->items);
    memset(list, 0, sizeof(*list));
}

static int sl_find(const string_list_t *list, const char *value) {
    size_t i;
    if (list == NULL || value == NULL) {
        return -1;
    }
    for (i = 0; i < list->len; ++i) {
        if (strcmp(list->items[i], value) == 0) {
            return (int)i;
        }
    }
    return -1;
}

static int sl_push_unique(string_list_t *list, const char *value) {
    char **new_items;
    size_t new_cap;
    if (list == NULL || value == NULL) {
        return 0;
    }
    if (sl_find(list, value) >= 0) {
        return 1;
    }
    if (list->len == list->cap) {
        new_cap = (list->cap == 0u) ? 8u : list->cap * 2u;
        new_items = (char **)realloc(list->items, new_cap * sizeof(char *));
        if (new_items == NULL) {
            return 0;
        }
        list->items = new_items;
        list->cap = new_cap;
    }
    list->items[list->len] = dup_cstr(value);
    if (list->items[list->len] == NULL) {
        return 0;
    }
    list->len++;
    return 1;
}

static void tb_init(text_buffer_t *buf) {
    memset(buf, 0, sizeof(*buf));
}

static void tb_free(text_buffer_t *buf) {
    if (buf == NULL) {
        return;
    }
    free(buf->data);
    memset(buf, 0, sizeof(*buf));
}

static int tb_reserve(text_buffer_t *buf, size_t extra) {
    char *new_mem;
    size_t need;
    size_t new_cap;
    if (buf == NULL) {
        return 0;
    }
    need = buf->len + extra + 1u;
    if (need <= buf->cap) {
        return 1;
    }
    new_cap = (buf->cap == 0u) ? 256u : buf->cap;
    while (new_cap < need) {
        new_cap *= 2u;
    }
    new_mem = (char *)realloc(buf->data, new_cap);
    if (new_mem == NULL) {
        return 0;
    }
    buf->data = new_mem;
    buf->cap = new_cap;
    return 1;
}

static int tb_append(text_buffer_t *buf, const char *text) {
    size_t n;
    if (buf == NULL || text == NULL) {
        return 0;
    }
    n = strlen(text);
    if (!tb_reserve(buf, n)) {
        return 0;
    }
    memcpy(buf->data + buf->len, text, n);
    buf->len += n;
    buf->data[buf->len] = '\0';
    return 1;
}

static int tb_appendf(text_buffer_t *buf, const char *fmt, ...) {
    va_list ap;
    va_list copy;
    int needed;
    if (buf == NULL || fmt == NULL) {
        return 0;
    }
    va_start(ap, fmt);
    va_copy(copy, ap);
    needed = vsnprintf(NULL, 0, fmt, copy);
    va_end(copy);
    if (needed < 0 || !tb_reserve(buf, (size_t)needed)) {
        va_end(ap);
        return 0;
    }
    vsnprintf(buf->data + buf->len, buf->cap - buf->len, fmt, ap);
    buf->len += (size_t)needed;
    va_end(ap);
    return 1;
}

static void fl_init(func_list_t *list) {
    memset(list, 0, sizeof(*list));
}

static void fl_free(func_list_t *list) {
    size_t i;
    if (list == NULL) {
        return;
    }
    for (i = 0; i < list->len; ++i) {
        free(list->items[i].name);
        free(list->items[i].native_name);
    }
    free(list->items);
    memset(list, 0, sizeof(*list));
}

static func_info_t *fl_find(func_list_t *list, const char *name) {
    size_t i;
    if (list == NULL || name == NULL) {
        return NULL;
    }
    for (i = 0; i < list->len; ++i) {
        if (strcmp(list->items[i].name, name) == 0) {
            return &list->items[i];
        }
    }
    return NULL;
}

static const func_info_t *fl_find_const(const func_list_t *list, const char *name) {
    return fl_find((func_list_t *)list, name);
}

static int fl_push(func_list_t *list, const char *name, int param_count, int is_native, const char *native_name) {
    func_info_t *new_items;
    size_t new_cap;
    func_info_t *item;
    if (list == NULL || name == NULL) {
        return 0;
    }
    if (fl_find(list, name) != NULL) {
        return 1;
    }
    if (list->len == list->cap) {
        new_cap = (list->cap == 0u) ? 8u : list->cap * 2u;
        new_items = (func_info_t *)realloc(list->items, new_cap * sizeof(func_info_t));
        if (new_items == NULL) {
            return 0;
        }
        list->items = new_items;
        list->cap = new_cap;
    }
    item = &list->items[list->len];
    memset(item, 0, sizeof(*item));
    item->name = dup_cstr(name);
    item->native_name = dup_cstr((native_name != NULL) ? native_name : name);
    item->param_count = param_count;
    item->is_native = is_native;
    if (item->name == NULL || item->native_name == NULL) {
        free(item->name);
        free(item->native_name);
        memset(item, 0, sizeof(*item));
        return 0;
    }
    list->len++;
    return 1;
}

static void lower_ctx_init(lower_ctx_t *ctx, const func_list_t *functions) {
    memset(ctx, 0, sizeof(*ctx));
    sl_init(&ctx->params);
    sl_init(&ctx->locals);
    sl_init(&ctx->break_targets);
    tb_init(&ctx->code);
    ctx->functions = functions;
    ctx->next_temp = 0;
    ctx->next_label = 0;
    ctx->ok = 1;
}

static void lower_ctx_free(lower_ctx_t *ctx) {
    sl_free(&ctx->params);
    sl_free(&ctx->locals);
    sl_free(&ctx->break_targets);
    tb_free(&ctx->code);
}

static int ctx_emit(lower_ctx_t *ctx, const char *fmt, ...) {
    va_list ap;
    va_list copy;
    int needed;
    if (ctx == NULL || !ctx->ok) {
        return 0;
    }
    va_start(ap, fmt);
    va_copy(copy, ap);
    needed = vsnprintf(NULL, 0, fmt, copy);
    va_end(copy);
    if (needed < 0 || !tb_reserve(&ctx->code, (size_t)needed + 1u)) {
        ctx->ok = 0;
        va_end(ap);
        return 0;
    }
    vsnprintf(ctx->code.data + ctx->code.len, ctx->code.cap - ctx->code.len, fmt, ap);
    ctx->code.len += (size_t)needed;
    ctx->code.data[ctx->code.len++] = '\n';
    ctx->code.data[ctx->code.len] = '\0';
    va_end(ap);
    return 1;
}

static int ctx_add_param(lower_ctx_t *ctx, const char *name) {
    if (!sl_push_unique(&ctx->params, name)) {
        ctx->ok = 0;
        return 0;
    }
    return 1;
}

static int ctx_add_local(lower_ctx_t *ctx, const char *name) {
    if (sl_find(&ctx->params, name) >= 0) {
        return 1;
    }
    if (!sl_push_unique(&ctx->locals, name)) {
        ctx->ok = 0;
        return 0;
    }
    return 1;
}

static char *ctx_new_temp(lower_ctx_t *ctx) {
    char name[64];
    snprintf(name, sizeof(name), "t%d", ctx->next_temp++);
    if (!ctx_add_local(ctx, name)) {
        return NULL;
    }
    return dup_cstr(name);
}

static char *ctx_new_label(lower_ctx_t *ctx, const char *prefix) {
    char name[64];
    snprintf(name, sizeof(name), "%s_%d", prefix, ctx->next_label++);
    return dup_cstr(name);
}

static int parse_escape_char(const char *text, size_t *index, int *out_value) {
    int value;
    if (text[*index] != '\\') {
        *out_value = (unsigned char)text[*index];
        (*index)++;
        return 1;
    }
    (*index)++;
    switch (text[*index]) {
    case 'n':
        value = '\n';
        break;
    case 'r':
        value = '\r';
        break;
    case 't':
        value = '\t';
        break;
    case '\\':
        value = '\\';
        break;
    case '\'':
        value = '\'';
        break;
    case '"':
        value = '"';
        break;
    case '0':
        value = '\0';
        break;
    default:
        value = (unsigned char)text[*index];
        break;
    }
    (*index)++;
    *out_value = value;
    return 1;
}

static int parse_char_literal(const char *lexeme, int64_t *out_value) {
    size_t index = 1u;
    int value = 0;
    if (lexeme == NULL || out_value == NULL) {
        return 0;
    }
    if (strlen(lexeme) < 3u || lexeme[0] != '\'' || lexeme[strlen(lexeme) - 1u] != '\'') {
        return 0;
    }
    if (!parse_escape_char(lexeme, &index, &value)) {
        return 0;
    }
    *out_value = (int64_t)value;
    return 1;
}

static char *decode_string_literal(const char *lexeme, size_t *out_len) {
    size_t src_len;
    size_t i;
    size_t out_index = 0u;
    char *decoded;
    if (lexeme == NULL || out_len == NULL) {
        return NULL;
    }
    src_len = strlen(lexeme);
    if (src_len < 2u || lexeme[0] != '"' || lexeme[src_len - 1u] != '"') {
        return NULL;
    }
    decoded = (char *)malloc(src_len);
    if (decoded == NULL) {
        return NULL;
    }
    i = 1u;
    while (i + 1u < src_len) {
        int value = 0;
        if (!parse_escape_char(lexeme, &i, &value)) {
            free(decoded);
            return NULL;
        }
        decoded[out_index++] = (char)value;
    }
    *out_len = out_index;
    return decoded;
}

static char *hex_encode_bytes(const unsigned char *data, size_t len) {
    static const char digits[] = "0123456789abcdef";
    char *hex;
    size_t i;
    if (data == NULL) {
        return NULL;
    }
    hex = (char *)malloc(len * 2u + 1u);
    if (hex == NULL) {
        return NULL;
    }
    for (i = 0; i < len; ++i) {
        hex[i * 2u] = digits[data[i] >> 4];
        hex[i * 2u + 1u] = digits[data[i] & 0x0Fu];
    }
    hex[len * 2u] = '\0';
    return hex;
}

static char *lower_literal_expr(lower_ctx_t *ctx, const ASTNode *node) {
    char *dst;
    int64_t value = 0;
    const char *lexeme = token_value(node);
    if (token_kind_is(node, "dec")) {
        value = strtoll(lexeme, NULL, 10);
        dst = ctx_new_temp(ctx);
        if (dst != NULL) {
            ctx_emit(ctx, "const %s %lld", dst, (long long)value);
        }
        return dst;
    }
    if (token_kind_is(node, "hex")) {
        value = strtoll(lexeme, NULL, 16);
        dst = ctx_new_temp(ctx);
        if (dst != NULL) {
            ctx_emit(ctx, "const %s %lld", dst, (long long)value);
        }
        return dst;
    }
    if (token_kind_is(node, "bits")) {
        value = strtoll(lexeme + 2, NULL, 2);
        dst = ctx_new_temp(ctx);
        if (dst != NULL) {
            ctx_emit(ctx, "const %s %lld", dst, (long long)value);
        }
        return dst;
    }
    if (token_kind_is(node, "bool")) {
        value = (strcmp(lexeme, "true") == 0) ? 1 : 0;
        dst = ctx_new_temp(ctx);
        if (dst != NULL) {
            ctx_emit(ctx, "const %s %lld", dst, (long long)value);
        }
        return dst;
    }
    if (token_kind_is(node, "char")) {
        if (!parse_char_literal(lexeme, &value)) {
            fprintf(stderr, "Unsupported char literal: %s\n", lexeme);
            ctx->ok = 0;
            return NULL;
        }
        dst = ctx_new_temp(ctx);
        if (dst != NULL) {
            ctx_emit(ctx, "const %s %lld", dst, (long long)value);
        }
        return dst;
    }
    if (token_kind_is(node, "string")) {
        size_t text_len = 0u;
        char *decoded = decode_string_literal(lexeme, &text_len);
        char *hex = NULL;
        if (decoded == NULL) {
            fprintf(stderr, "Unsupported string literal: %s\n", lexeme);
            ctx->ok = 0;
            return NULL;
        }
        hex = hex_encode_bytes((const unsigned char *)decoded, text_len);
        free(decoded);
        if (hex == NULL) {
            ctx->ok = 0;
            return NULL;
        }
        dst = ctx_new_temp(ctx);
        if (dst != NULL) {
            ctx_emit(ctx, "sconst %s %s", dst, hex);
        }
        free(hex);
        return dst;
    }
    fprintf(stderr, "Unsupported literal node: %s\n", node->label);
    ctx->ok = 0;
    return NULL;
}

static char *lower_expr(lower_ctx_t *ctx, const ASTNode *node);

static char *emit_binary_op(lower_ctx_t *ctx, const char *op_name, const ASTNode *lhs_node, const ASTNode *rhs_node) {
    char *lhs = lower_expr(ctx, lhs_node);
    char *rhs = lower_expr(ctx, rhs_node);
    char *dst = NULL;
    if (lhs == NULL || rhs == NULL) {
        free(lhs);
        free(rhs);
        return NULL;
    }
    dst = ctx_new_temp(ctx);
    if (dst != NULL) {
        ctx_emit(ctx, "%s %s %s %s", op_name, dst, lhs, rhs);
    }
    free(lhs);
    free(rhs);
    return dst;
}

static char *lower_call_expr(lower_ctx_t *ctx, const ASTNode *node) {
    const char *name;
    const func_info_t *info;
    const ASTNode *args_node;
    const ASTNode *list_node = NULL;
    char *arg_regs[3] = {NULL, NULL, NULL};
    int argc = 0;
    char *dst;
    int i;
    if (node == NULL || node->numChildren < 2) {
        ctx->ok = 0;
        return NULL;
    }
    name = token_value(node->children[0]);
    info = fl_find_const(ctx->functions, name);
    args_node = node->children[1];
    if (args_node->numChildren > 0) {
        list_node = args_node->children[0];
        argc = list_node->numChildren;
    }
    if (argc > 2) {
        fprintf(stderr, "Only up to 2 arguments are supported for '%s'\n", name);
        ctx->ok = 0;
        return NULL;
    }
    for (i = 0; i < argc; ++i) {
        arg_regs[i] = lower_expr(ctx, list_node->children[i]);
        if (arg_regs[i] == NULL) {
            while (--i >= 0) {
                free(arg_regs[i]);
            }
            return NULL;
        }
    }
    dst = ctx_new_temp(ctx);
    if (dst == NULL) {
        for (i = 0; i < argc; ++i) {
            free(arg_regs[i]);
        }
        return NULL;
    }
    if (info != NULL && info->is_native) {
        if (argc == 0) {
            ctx_emit(ctx, "ncall0 %s %s", dst, info->native_name);
        } else if (argc == 1) {
            ctx_emit(ctx, "ncall1 %s %s %s", dst, info->native_name, arg_regs[0]);
        } else {
            ctx_emit(ctx, "ncall2 %s %s %s %s", dst, info->native_name, arg_regs[0], arg_regs[1]);
        }
    } else {
        if (argc == 0) {
            ctx_emit(ctx, "call0 %s %s", dst, name);
        } else if (argc == 1) {
            ctx_emit(ctx, "call1 %s %s %s", dst, name, arg_regs[0]);
        } else {
            ctx_emit(ctx, "call2 %s %s %s %s", dst, name, arg_regs[0], arg_regs[1]);
        }
    }
    for (i = 0; i < argc; ++i) {
        free(arg_regs[i]);
    }
    return dst;
}

static char *lower_expr(lower_ctx_t *ctx, const ASTNode *node) {
    if (node == NULL || !ctx->ok) {
        return NULL;
    }
    if (token_kind_is(node, "id")) {
        if (sl_find(&ctx->params, token_value(node)) < 0 && sl_find(&ctx->locals, token_value(node)) < 0) {
            fprintf(stderr, "Use of undeclared variable '%s'\n", token_value(node));
            ctx->ok = 0;
            return NULL;
        }
        return dup_cstr(token_value(node));
    }
    if (token_kind_is(node, "dec") || token_kind_is(node, "hex") || token_kind_is(node, "bits") ||
        token_kind_is(node, "bool") || token_kind_is(node, "char") || token_kind_is(node, "string")) {
        return lower_literal_expr(ctx, node);
    }
    if (label_is(node, "assign")) {
        char *rhs;
        const char *target;
        if (node->numChildren == 2 && token_kind_is(node->children[0], "id")) {
            target = token_value(node->children[0]);
            rhs = lower_expr(ctx, node->children[1]);
        } else {
            ctx->ok = 0;
            return NULL;
        }
        if (rhs == NULL) {
            return NULL;
        }
        ctx_emit(ctx, "mov %s %s", target, rhs);
        free(rhs);
        return dup_cstr(target);
    }
    if (label_is(node, "compound_assign")) {
        const char *target = token_value(node->children[0]);
        const char *op = token_value(node->children[1]);
        char *rhs = lower_expr(ctx, node->children[2]);
        char *tmp = NULL;
        const char *ir_op = NULL;
        if (rhs == NULL) {
            return NULL;
        }
        if (strcmp(op, "+=") == 0) {
            ir_op = "add";
        } else if (strcmp(op, "-=") == 0) {
            ir_op = "sub";
        } else if (strcmp(op, "*=") == 0) {
            ir_op = "mul";
        } else if (strcmp(op, "/=") == 0) {
            ir_op = "div";
        } else if (strcmp(op, "%=") == 0) {
            ir_op = "mod";
        } else {
            fprintf(stderr, "Unsupported compound operator '%s'\n", op);
            ctx->ok = 0;
        }
        tmp = ctx_new_temp(ctx);
        if (ctx->ok && tmp != NULL) {
            ctx_emit(ctx, "%s %s %s %s", ir_op, tmp, target, rhs);
            ctx_emit(ctx, "mov %s %s", target, tmp);
        }
        free(rhs);
        return tmp;
    }
    if (label_is(node, "binop")) {
        const char *op = token_value(node->children[1]);
        if (strcmp(op, "+") == 0) {
            return emit_binary_op(ctx, "add", node->children[0], node->children[2]);
        }
        if (strcmp(op, "-") == 0) {
            return emit_binary_op(ctx, "sub", node->children[0], node->children[2]);
        }
        if (strcmp(op, "*") == 0) {
            return emit_binary_op(ctx, "mul", node->children[0], node->children[2]);
        }
        if (strcmp(op, "/") == 0) {
            return emit_binary_op(ctx, "div", node->children[0], node->children[2]);
        }
        if (strcmp(op, "%") == 0) {
            return emit_binary_op(ctx, "mod", node->children[0], node->children[2]);
        }
        if (strcmp(op, "==") == 0) {
            return emit_binary_op(ctx, "cmpeq", node->children[0], node->children[2]);
        }
        if (strcmp(op, "!=") == 0) {
            return emit_binary_op(ctx, "cmpne", node->children[0], node->children[2]);
        }
        if (strcmp(op, "<") == 0) {
            return emit_binary_op(ctx, "cmplt", node->children[0], node->children[2]);
        }
        if (strcmp(op, "<=") == 0) {
            return emit_binary_op(ctx, "cmple", node->children[0], node->children[2]);
        }
        if (strcmp(op, ">") == 0) {
            return emit_binary_op(ctx, "cmpgt", node->children[0], node->children[2]);
        }
        if (strcmp(op, ">=") == 0) {
            return emit_binary_op(ctx, "cmpge", node->children[0], node->children[2]);
        }
        fprintf(stderr, "Unsupported binary operator '%s'\n", op);
        ctx->ok = 0;
        return NULL;
    }
    if (label_is(node, "unop")) {
        const char *op = token_value(node->children[0]);
        if (strcmp(op, "+") == 0) {
            return lower_expr(ctx, node->children[1]);
        }
        if (strcmp(op, "-") == 0) {
            char *zero = ctx_new_temp(ctx);
            char *expr = lower_expr(ctx, node->children[1]);
            char *dst = ctx_new_temp(ctx);
            if (zero != NULL) {
                ctx_emit(ctx, "const %s 0", zero);
            }
            if (zero != NULL && expr != NULL && dst != NULL) {
                ctx_emit(ctx, "sub %s %s %s", dst, zero, expr);
            }
            free(zero);
            free(expr);
            return dst;
        }
        fprintf(stderr, "Unsupported unary operator '%s'\n", op);
        ctx->ok = 0;
        return NULL;
    }
    if (label_is(node, "call")) {
        return lower_call_expr(ctx, node);
    }
    fprintf(stderr, "Unsupported expression node '%s'\n", node->label);
    ctx->ok = 0;
    return NULL;
}

static void lower_statement(lower_ctx_t *ctx, const ASTNode *node);

static void lower_statement_list(lower_ctx_t *ctx, const ASTNode *stmts) {
    int i;
    if (stmts == NULL) {
        return;
    }
    for (i = 0; i < stmts->numChildren; ++i) {
        lower_statement(ctx, stmts->children[i]);
        if (!ctx->ok) {
            return;
        }
    }
}

static void lower_statement(lower_ctx_t *ctx, const ASTNode *node) {
    if (node == NULL || !ctx->ok) {
        return;
    }
    if (label_is(node, "block")) {
        if (node->numChildren > 0) {
            lower_statement_list(ctx, node->children[0]);
        }
        return;
    }
    if (label_is(node, "exprstmt")) {
        char *tmp = lower_expr(ctx, node->children[0]);
        free(tmp);
        return;
    }
    if (label_is(node, "return")) {
        char *value = NULL;
        if (node->numChildren == 0) {
            value = ctx_new_temp(ctx);
            if (value != NULL) {
                ctx_emit(ctx, "const %s 0", value);
            }
        } else {
            value = lower_expr(ctx, node->children[0]);
        }
        if (value != NULL) {
            ctx_emit(ctx, "ret %s", value);
        }
        free(value);
        return;
    }
    if (label_is(node, "vardecl")) {
        const ASTNode *vars = node->children[1];
        int i;
        for (i = 0; i + 1 < vars->numChildren; i += 2) {
            const ASTNode *id = vars->children[i];
            const ASTNode *init = vars->children[i + 1];
            char *rhs = NULL;
            ctx_add_local(ctx, token_value(id));
            if (label_is(init, "assign") && init->numChildren > 0) {
                rhs = lower_expr(ctx, init->children[0]);
                if (rhs != NULL) {
                    ctx_emit(ctx, "mov %s %s", token_value(id), rhs);
                }
                free(rhs);
            }
        }
        return;
    }
    if (label_is(node, "if")) {
        char *then_label = ctx_new_label(ctx, "if_then");
        char *else_label = ctx_new_label(ctx, "if_else");
        char *end_label = ctx_new_label(ctx, "if_end");
        char *cond = lower_expr(ctx, node->children[0]);
        if (cond != NULL) {
            ctx_emit(ctx, "brnz %s %s", cond, then_label);
            ctx_emit(ctx, "goto %s", else_label);
            ctx_emit(ctx, "block %s", then_label);
            lower_statement(ctx, node->children[1]);
            ctx_emit(ctx, "goto %s", end_label);
            ctx_emit(ctx, "block %s", else_label);
            if (!label_is(node->children[2], "noelse") && node->children[2]->numChildren > 0) {
                lower_statement(ctx, node->children[2]->children[0]);
            }
            ctx_emit(ctx, "block %s", end_label);
        }
        free(cond);
        free(then_label);
        free(else_label);
        free(end_label);
        return;
    }
    if (label_is(node, "while")) {
        char *cond_label = ctx_new_label(ctx, "while_cond");
        char *body_label = ctx_new_label(ctx, "while_body");
        char *end_label = ctx_new_label(ctx, "while_end");
        char *cond = NULL;
        if (!sl_push_unique(&ctx->break_targets, end_label)) {
            ctx->ok = 0;
        }
        ctx_emit(ctx, "block %s", cond_label);
        cond = lower_expr(ctx, node->children[0]);
        if (cond != NULL) {
            ctx_emit(ctx, "brnz %s %s", cond, body_label);
            ctx_emit(ctx, "goto %s", end_label);
            ctx_emit(ctx, "block %s", body_label);
            lower_statement(ctx, node->children[1]);
            ctx_emit(ctx, "goto %s", cond_label);
            ctx_emit(ctx, "block %s", end_label);
        }
        if (ctx->break_targets.len > 0) {
            free(ctx->break_targets.items[ctx->break_targets.len - 1u]);
            ctx->break_targets.items[ctx->break_targets.len - 1u] = NULL;
            ctx->break_targets.len--;
        }
        free(cond);
        free(cond_label);
        free(body_label);
        free(end_label);
        return;
    }
    if (label_is(node, "doWhile")) {
        char *body_label = ctx_new_label(ctx, "do_body");
        char *cond_label = ctx_new_label(ctx, "do_cond");
        char *end_label = ctx_new_label(ctx, "do_end");
        char *cond = NULL;
        if (!sl_push_unique(&ctx->break_targets, end_label)) {
            ctx->ok = 0;
        }
        ctx_emit(ctx, "block %s", body_label);
        lower_statement(ctx, node->children[0]);
        ctx_emit(ctx, "block %s", cond_label);
        cond = lower_expr(ctx, node->children[1]);
        if (cond != NULL) {
            ctx_emit(ctx, "brnz %s %s", cond, body_label);
            ctx_emit(ctx, "goto %s", end_label);
            ctx_emit(ctx, "block %s", end_label);
        }
        if (ctx->break_targets.len > 0) {
            free(ctx->break_targets.items[ctx->break_targets.len - 1u]);
            ctx->break_targets.items[ctx->break_targets.len - 1u] = NULL;
            ctx->break_targets.len--;
        }
        free(cond);
        free(body_label);
        free(cond_label);
        free(end_label);
        return;
    }
    if (label_is(node, "break")) {
        if (ctx->break_targets.len == 0u) {
            fprintf(stderr, "'break' is used outside a loop\n");
            ctx->ok = 0;
            return;
        }
        ctx_emit(ctx, "goto %s", ctx->break_targets.items[ctx->break_targets.len - 1u]);
        return;
    }
    fprintf(stderr, "Unsupported statement node '%s'\n", node->label);
    ctx->ok = 0;
}

static int collect_signature_info(const ASTNode *sig, char **out_name, int *out_param_count) {
    const ASTNode *args;
    const ASTNode *list = NULL;
    if (sig == NULL || sig->numChildren < 3 || out_name == NULL || out_param_count == NULL) {
        return 0;
    }
    *out_name = dup_cstr(token_value(sig->children[1]));
    if (*out_name == NULL) {
        return 0;
    }
    args = sig->children[2];
    if (args->numChildren > 0) {
        list = args->children[0];
        *out_param_count = list->numChildren;
    } else {
        *out_param_count = 0;
    }
    return 1;
}

static int collect_functions(const ASTNode *root, func_list_t *functions) {
    const ASTNode *items;
    int i;
    if (root == NULL || root->numChildren == 0) {
        return 0;
    }
    items = root->children[0];
    for (i = 0; i < items->numChildren; ++i) {
        const ASTNode *node = items->children[i];
        const ASTNode *sig = NULL;
        const ASTNode *import = NULL;
        char *name = NULL;
        int param_count = 0;
        int is_native = 0;
        const char *native_name = NULL;
        if (!label_is(node, "funcDef") && !label_is(node, "funcDecl")) {
            continue;
        }
        if (node->numChildren > 0 && label_is(node->children[0], "import")) {
            import = node->children[0];
            sig = node->children[1];
        } else {
            sig = node->children[0];
        }
        if (!collect_signature_info(sig, &name, &param_count)) {
            return 0;
        }
        if (import != NULL || label_is(node, "funcDecl")) {
            is_native = 1;
            if (import != NULL && import->numChildren >= 2) {
                native_name = token_value(import->children[1]);
            } else {
                native_name = name;
            }
        }
        if (!fl_push(functions, name, param_count, is_native, native_name)) {
            free(name);
            return 0;
        }
        free(name);
    }
    return 1;
}

static char *sanitize_program_name(const char *path) {
    const char *base = path;
    const char *dot = NULL;
    size_t len;
    size_t i;
    char *name;
    const char *p = strrchr(path, '/');
    if (p != NULL) {
        base = p + 1;
    }
    p = strrchr(base, '\\');
    if (p != NULL) {
        base = p + 1;
    }
    dot = strrchr(base, '.');
    len = (dot != NULL) ? (size_t)(dot - base) : strlen(base);
    name = (char *)malloc(len + 6u);
    if (name == NULL) {
        return NULL;
    }
    memcpy(name, "src_", 4u);
    for (i = 0; i < len; ++i) {
        unsigned char ch = (unsigned char)base[i];
        name[4u + i] = (char)(isalnum(ch) ? ch : '_');
    }
    name[4u + len] = '\0';
    return name;
}

static int lower_function(text_buffer_t *out, const ASTNode *node, const func_list_t *functions) {
    const ASTNode *sig;
    const ASTNode *body;
    const ASTNode *args;
    const ASTNode *arglist = NULL;
    char *func_name = NULL;
    int param_count = 0;
    int i;
    lower_ctx_t ctx;
    if (node == NULL || !label_is(node, "funcDef")) {
        return 1;
    }
    sig = (node->numChildren > 0 && label_is(node->children[0], "import")) ? node->children[1] : node->children[0];
    body = node->children[node->numChildren - 1];
    if (!collect_signature_info(sig, &func_name, &param_count)) {
        return 0;
    }
    lower_ctx_init(&ctx, functions);
    args = sig->children[2];
    if (args->numChildren > 0) {
        arglist = args->children[0];
        for (i = 0; i < arglist->numChildren; ++i) {
            ctx_add_param(&ctx, token_value(arglist->children[i]->children[1]));
        }
    }
    ctx_emit(&ctx, "block entry");
    lower_statement(&ctx, body);
    if (ctx.ok) {
        char *zero = ctx_new_temp(&ctx);
        if (zero != NULL) {
            ctx_emit(&ctx, "const %s 0", zero);
            ctx_emit(&ctx, "ret %s", zero);
            free(zero);
        }
    }
    if (!ctx.ok) {
        lower_ctx_free(&ctx);
        free(func_name);
        return 0;
    }
    tb_appendf(out, "function %s\n", func_name);
    tb_append(out, "params");
    for (i = 0; i < (int)ctx.params.len; ++i) {
        tb_appendf(out, " %s:i64", ctx.params.items[i]);
    }
    tb_append(out, "\n");
    tb_append(out, "locals");
    for (i = 0; i < (int)ctx.locals.len; ++i) {
        tb_appendf(out, " %s:i64", ctx.locals.items[i]);
    }
    tb_append(out, "\n");
    tb_append(out, ctx.code.data != NULL ? ctx.code.data : "");
    tb_append(out, "endfunction\n");
    lower_ctx_free(&ctx);
    free(func_name);
    return 1;
}

int lower_src_to_hlir(const char *src_path, const char *hlir_path) {
    FILE *in;
    FILE *out;
    ASTNode *root;
    func_list_t functions;
    text_buffer_t ir;
    char *program_name;
    const ASTNode *items;
    int i;

    in = fopen(src_path, "r");
    if (in == NULL) {
        fprintf(stderr, "Cannot open source file: %s\n", src_path);
        return 0;
    }
    ast_set_root(NULL);
    parse_error = 0;
    yyin = in;
    yyrestart(in);
    if (yyparse() != 0 || parse_error) {
        fclose(in);
        return 0;
    }
    fclose(in);

    root = ast_get_root();
    if (root == NULL) {
        fprintf(stderr, "Source parser produced no AST for %s\n", src_path);
        return 0;
    }

    fl_init(&functions);
    tb_init(&ir);
    program_name = sanitize_program_name(src_path);
    if (program_name == NULL || !collect_functions(root, &functions)) {
        free(program_name);
        fl_free(&functions);
        tb_free(&ir);
        ast_free(root);
        ast_set_root(NULL);
        return 0;
    }

    tb_appendf(&ir, "program %s\n", program_name);
    items = root->children[0];
    for (i = 0; i < items->numChildren; ++i) {
        if (!lower_function(&ir, items->children[i], &functions)) {
            free(program_name);
            fl_free(&functions);
            tb_free(&ir);
            ast_free(root);
            ast_set_root(NULL);
            return 0;
        }
    }

    out = fopen(hlir_path, "w");
    if (out == NULL) {
        fprintf(stderr, "Cannot open lowered IR file: %s\n", hlir_path);
        free(program_name);
        fl_free(&functions);
        tb_free(&ir);
        ast_free(root);
        ast_set_root(NULL);
        return 0;
    }
    fwrite(ir.data, 1u, ir.len, out);
    fclose(out);

    free(program_name);
    fl_free(&functions);
    tb_free(&ir);
    ast_free(root);
    ast_set_root(NULL);
    return 1;
}
