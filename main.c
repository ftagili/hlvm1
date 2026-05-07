#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "src_frontend.h"

#define NAME_MAX_LEN 512
#define LINE_MAX_LEN 4096

typedef enum {
    IR_OP_CONST = 0,
    IR_OP_SCONST,
    IR_OP_MOV,
    IR_OP_ADD,
    IR_OP_SUB,
    IR_OP_MUL,
    IR_OP_DIV,
    IR_OP_MOD,
    IR_OP_CMPEQ,
    IR_OP_CMPNE,
    IR_OP_CMPLT,
    IR_OP_CMPLE,
    IR_OP_CMPGT,
    IR_OP_CMPGE,
    IR_OP_PRINT,
    IR_OP_GOTO,
    IR_OP_BRNZ,
    IR_OP_CALL0,
    IR_OP_CALL1,
    IR_OP_CALL2,
    IR_OP_NCALL0,
    IR_OP_NCALL1,
    IR_OP_NCALL2,
    IR_OP_RET
} ir_opcode_t;

typedef enum {
    BC_OP_CONST = 0,
    BC_OP_SCONST,
    BC_OP_MOV,
    BC_OP_ADD,
    BC_OP_SUB,
    BC_OP_MUL,
    BC_OP_DIV,
    BC_OP_MOD,
    BC_OP_CMPEQ,
    BC_OP_CMPNE,
    BC_OP_CMPLT,
    BC_OP_CMPLE,
    BC_OP_CMPGT,
    BC_OP_CMPGE,
    BC_OP_PRINT,
    BC_OP_GOTO,
    BC_OP_BRNZ,
    BC_OP_CALL0,
    BC_OP_CALL1,
    BC_OP_CALL2,
    BC_OP_NCALL0,
    BC_OP_NCALL1,
    BC_OP_NCALL2,
    BC_OP_RET
} bc_opcode_t;

typedef struct {
    char name[NAME_MAX_LEN];
    int index;
} reg_symbol_t;

typedef struct {
    char name[NAME_MAX_LEN];
    int instr_index;
} label_symbol_t;

typedef struct {
    ir_opcode_t op;
    int a;
    int b;
    int c;
    int64_t imm;
    int line_no;
    char ref_name[NAME_MAX_LEN];
} ir_instr_t;

typedef struct {
    char name[NAME_MAX_LEN];
    int param_count;
    reg_symbol_t *regs;
    size_t regs_len;
    size_t regs_cap;
    label_symbol_t *labels;
    size_t labels_len;
    size_t labels_cap;
    ir_instr_t *code;
    size_t code_len;
    size_t code_cap;
} ir_function_t;

typedef struct {
    char program_name[NAME_MAX_LEN];
    ir_function_t *funcs;
    size_t funcs_len;
    size_t funcs_cap;
} ir_program_t;

typedef struct {
    uint8_t op;
    int32_t a;
    int32_t b;
    int32_t c;
    int64_t imm;
} bc_instr_t;

typedef struct {
    char name[NAME_MAX_LEN];
    int32_t reg_count;
    int32_t param_count;
    bc_instr_t *code;
    int32_t code_len;
} bc_function_t;

typedef struct {
    uint32_t len;
    char *bytes;
} bc_string_t;

typedef struct {
    char program_name[NAME_MAX_LEN];
    bc_function_t *funcs;
    bc_string_t *strings;
    int32_t strings_len;
    int32_t funcs_len;
    int32_t entry_index;
} bc_program_t;

static void trim_right(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r' || isspace((unsigned char)s[n - 1]))) {
        s[n - 1] = '\0';
        n--;
    }
}

static char *trim_left(char *s) {
    while (*s != '\0' && isspace((unsigned char)*s)) {
        s++;
    }
    return s;
}

static void trim(char **s) {
    *s = trim_left(*s);
    trim_right(*s);
}

static void strip_utf8_bom(char **s) {
    unsigned char *p;
    if (s == NULL || *s == NULL) {
        return;
    }
    p = (unsigned char *)(*s);
    if (p[0] == 0xEFu && p[1] == 0xBBu && p[2] == 0xBFu) {
        *s = (char *)(p + 3);
    }
}

static void remove_comment(char *s) {
    char *p = strchr(s, '#');
    if (p != NULL) {
        *p = '\0';
    }
}

static int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *tok = strtok(line, " \t");
    while (tok != NULL && count < max_tokens) {
        tokens[count++] = tok;
        tok = strtok(NULL, " \t");
    }
    return count;
}

static int parse_int64(const char *s, int64_t *out) {
    char *endptr = NULL;
    long long v;
    errno = 0;
    v = strtoll(s, &endptr, 10);
    if (errno != 0 || endptr == s || *endptr != '\0') {
        return 0;
    }
    *out = (int64_t)v;
    return 1;
}

static int hex_value(char ch) {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if (ch >= 'a' && ch <= 'f') {
        return 10 + (ch - 'a');
    }
    if (ch >= 'A' && ch <= 'F') {
        return 10 + (ch - 'A');
    }
    return -1;
}

static int decode_hex_string(const char *hex, char **out_bytes, uint32_t *out_len) {
    size_t hex_len;
    size_t i;
    char *bytes;
    if (hex == NULL || out_bytes == NULL || out_len == NULL) {
        return 0;
    }
    hex_len = strlen(hex);
    if ((hex_len % 2u) != 0u) {
        return 0;
    }
    bytes = (char *)malloc(hex_len / 2u + 1u);
    if (bytes == NULL) {
        return 0;
    }
    for (i = 0; i < hex_len; i += 2u) {
        int hi = hex_value(hex[i]);
        int lo = hex_value(hex[i + 1u]);
        if (hi < 0 || lo < 0) {
            free(bytes);
            return 0;
        }
        bytes[i / 2u] = (char)((hi << 4) | lo);
    }
    bytes[hex_len / 2u] = '\0';
    *out_bytes = bytes;
    *out_len = (uint32_t)(hex_len / 2u);
    return 1;
}

static void copy_name(char *dst, const char *src) {
    size_t i = 0u;
    if (dst == NULL) {
        return;
    }
    if (src == NULL) {
        dst[0] = '\0';
        return;
    }
    while (i + 1u < NAME_MAX_LEN && src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

static int push_reg(ir_function_t *f, const char *name) {
    reg_symbol_t *new_mem;
    size_t new_cap;
    size_t i;
    for (i = 0; i < f->regs_len; ++i) {
        if (strcmp(f->regs[i].name, name) == 0) {
            return f->regs[i].index;
        }
    }
    if (f->regs_len == f->regs_cap) {
        new_cap = (f->regs_cap == 0) ? 16u : f->regs_cap * 2u;
        new_mem = (reg_symbol_t *)realloc(f->regs, new_cap * sizeof(reg_symbol_t));
        if (new_mem == NULL) {
            return -1;
        }
        f->regs = new_mem;
        f->regs_cap = new_cap;
    }
    copy_name(f->regs[f->regs_len].name, name);
    f->regs[f->regs_len].index = (int)f->regs_len;
    f->regs_len++;
    return (int)(f->regs_len - 1u);
}

static int find_reg(const ir_function_t *f, const char *name) {
    size_t i;
    for (i = 0; i < f->regs_len; ++i) {
        if (strcmp(f->regs[i].name, name) == 0) {
            return f->regs[i].index;
        }
    }
    return -1;
}

static int add_label(ir_function_t *f, const char *name, int instr_index) {
    label_symbol_t *new_mem;
    size_t new_cap;
    size_t i;
    for (i = 0; i < f->labels_len; ++i) {
        if (strcmp(f->labels[i].name, name) == 0) {
            f->labels[i].instr_index = instr_index;
            return 1;
        }
    }
    if (f->labels_len == f->labels_cap) {
        new_cap = (f->labels_cap == 0) ? 16u : f->labels_cap * 2u;
        new_mem = (label_symbol_t *)realloc(f->labels, new_cap * sizeof(label_symbol_t));
        if (new_mem == NULL) {
            return 0;
        }
        f->labels = new_mem;
        f->labels_cap = new_cap;
    }
    copy_name(f->labels[f->labels_len].name, name);
    f->labels[f->labels_len].instr_index = instr_index;
    f->labels_len++;
    return 1;
}

static int find_label(const ir_function_t *f, const char *name) {
    size_t i;
    for (i = 0; i < f->labels_len; ++i) {
        if (strcmp(f->labels[i].name, name) == 0) {
            return f->labels[i].instr_index;
        }
    }
    return -1;
}

static int push_instr(ir_function_t *f, const ir_instr_t *instr) {
    ir_instr_t *new_mem;
    size_t new_cap;
    if (f->code_len == f->code_cap) {
        new_cap = (f->code_cap == 0) ? 32u : f->code_cap * 2u;
        new_mem = (ir_instr_t *)realloc(f->code, new_cap * sizeof(ir_instr_t));
        if (new_mem == NULL) {
            return 0;
        }
        f->code = new_mem;
        f->code_cap = new_cap;
    }
    f->code[f->code_len++] = *instr;
    return 1;
}

static int push_function(ir_program_t *p, const char *name) {
    ir_function_t *new_mem;
    size_t new_cap;
    ir_function_t *f;

    if (p->funcs_len == p->funcs_cap) {
        new_cap = (p->funcs_cap == 0) ? 8u : p->funcs_cap * 2u;
        new_mem = (ir_function_t *)realloc(p->funcs, new_cap * sizeof(ir_function_t));
        if (new_mem == NULL) {
            return -1;
        }
        p->funcs = new_mem;
        p->funcs_cap = new_cap;
    }
    f = &p->funcs[p->funcs_len];
    memset(f, 0, sizeof(*f));
    copy_name(f->name, name);
    p->funcs_len++;
    return (int)(p->funcs_len - 1u);
}

static int find_function_index(const ir_program_t *p, const char *name) {
    size_t i;
    for (i = 0; i < p->funcs_len; ++i) {
        if (strcmp(p->funcs[i].name, name) == 0) {
            return (int)i;
        }
    }
    return -1;
}

static void free_ir_program(ir_program_t *p) {
    size_t i;
    if (p == NULL) {
        return;
    }
    for (i = 0; i < p->funcs_len; ++i) {
        free(p->funcs[i].regs);
        free(p->funcs[i].labels);
        free(p->funcs[i].code);
    }
    free(p->funcs);
    p->funcs = NULL;
    p->funcs_len = 0u;
    p->funcs_cap = 0u;
}

static int parse_decls(ir_function_t *f, char **tokens, int count, int line_no, const char *kind) {
    int i;
    for (i = 1; i < count; ++i) {
        char *sep = strchr(tokens[i], ':');
        char name_buf[NAME_MAX_LEN];
        if (sep == NULL) {
            fprintf(stderr, "Line %d: malformed %s declaration '%s'\n", line_no, kind, tokens[i]);
            return 0;
        }
        *sep = '\0';
        copy_name(name_buf, tokens[i]);
        if (push_reg(f, name_buf) < 0) {
            fprintf(stderr, "Line %d: failed to allocate register for '%s'\n", line_no, name_buf);
            return 0;
        }
    }
    return 1;
}

static int parse_ir_file(const char *path, ir_program_t *out_program) {
    FILE *f;
    char line[LINE_MAX_LEN];
    int line_no = 0;
    int current_func = -1;

    memset(out_program, 0, sizeof(*out_program));
    copy_name(out_program->program_name, "hlvm_task1_v6");

    f = fopen(path, "r");
    if (f == NULL) {
        fprintf(stderr, "Cannot open IR file: %s\n", path);
        return 0;
    }

    while (fgets(line, sizeof(line), f) != NULL) {
        char *tokens[512];
        char *p = line;
        int n;
        ir_function_t *func = NULL;
        ir_instr_t instr;

        line_no++;
        remove_comment(p);
        trim(&p);
        strip_utf8_bom(&p);
        if (*p == '\0') {
            continue;
        }

        n = split_tokens(p, tokens, 512);
        if (n == 0) {
            continue;
        }

        if (strcmp(tokens[0], "program") == 0) {
            if (n < 2) {
                fprintf(stderr, "Line %d: program name expected\n", line_no);
                fclose(f);
                return 0;
            }
            copy_name(out_program->program_name, tokens[1]);
            continue;
        }

        if (strcmp(tokens[0], "function") == 0) {
            if (n < 2) {
                fprintf(stderr, "Line %d: function name expected\n", line_no);
                fclose(f);
                return 0;
            }
            current_func = push_function(out_program, tokens[1]);
            if (current_func < 0) {
                fprintf(stderr, "Line %d: out of memory while adding function\n", line_no);
                fclose(f);
                return 0;
            }
            continue;
        }

        if (strcmp(tokens[0], "endfunction") == 0) {
            current_func = -1;
            continue;
        }

        if (current_func < 0) {
            fprintf(stderr, "Line %d: instruction outside function\n", line_no);
            fclose(f);
            return 0;
        }

        func = &out_program->funcs[(size_t)current_func];

        if (strcmp(tokens[0], "params") == 0) {
            size_t before = func->regs_len;
            if (!parse_decls(func, tokens, n, line_no, "params")) {
                fclose(f);
                return 0;
            }
            func->param_count += (int)(func->regs_len - before);
            continue;
        }
        if (strcmp(tokens[0], "locals") == 0) {
            if (!parse_decls(func, tokens, n, line_no, "locals")) {
                fclose(f);
                return 0;
            }
            continue;
        }
        if (strcmp(tokens[0], "block") == 0) {
            if (n < 2) {
                fprintf(stderr, "Line %d: block label expected\n", line_no);
                fclose(f);
                return 0;
            }
            if (!add_label(func, tokens[1], (int)func->code_len)) {
                fprintf(stderr, "Line %d: failed to add label\n", line_no);
                fclose(f);
                return 0;
            }
            continue;
        }

        memset(&instr, 0, sizeof(instr));
        instr.a = -1;
        instr.b = -1;
        instr.c = -1;
        instr.line_no = line_no;

        if (strcmp(tokens[0], "const") == 0) {
            int64_t imm;
            if (n < 3) {
                fprintf(stderr, "Line %d: const dst imm expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_CONST;
            instr.a = find_reg(func, tokens[1]);
            if (instr.a < 0) {
                fprintf(stderr, "Line %d: unknown register '%s'\n", line_no, tokens[1]);
                fclose(f);
                return 0;
            }
            if (!parse_int64(tokens[2], &imm)) {
                fprintf(stderr, "Line %d: invalid integer '%s'\n", line_no, tokens[2]);
                fclose(f);
                return 0;
            }
            instr.imm = imm;
        } else if (strcmp(tokens[0], "sconst") == 0) {
            if (n < 3) {
                fprintf(stderr, "Line %d: sconst dst hex expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_SCONST;
            instr.a = find_reg(func, tokens[1]);
            copy_name(instr.ref_name, tokens[2]);
        } else if (strcmp(tokens[0], "mov") == 0) {
            if (n < 3) {
                fprintf(stderr, "Line %d: mov dst src expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_MOV;
            instr.a = find_reg(func, tokens[1]);
            instr.b = find_reg(func, tokens[2]);
        } else if (strcmp(tokens[0], "add") == 0 || strcmp(tokens[0], "sub") == 0 ||
                   strcmp(tokens[0], "mul") == 0 || strcmp(tokens[0], "div") == 0 ||
                   strcmp(tokens[0], "mod") == 0 || strcmp(tokens[0], "cmpeq") == 0 ||
                   strcmp(tokens[0], "cmpne") == 0 || strcmp(tokens[0], "cmplt") == 0 ||
                   strcmp(tokens[0], "cmple") == 0 || strcmp(tokens[0], "cmpgt") == 0 ||
                   strcmp(tokens[0], "cmpge") == 0) {
            if (n < 4) {
                fprintf(stderr, "Line %d: %s dst lhs rhs expected\n", line_no, tokens[0]);
                fclose(f);
                return 0;
            }
            if (strcmp(tokens[0], "add") == 0) {
                instr.op = IR_OP_ADD;
            } else if (strcmp(tokens[0], "sub") == 0) {
                instr.op = IR_OP_SUB;
            } else if (strcmp(tokens[0], "mul") == 0) {
                instr.op = IR_OP_MUL;
            } else if (strcmp(tokens[0], "div") == 0) {
                instr.op = IR_OP_DIV;
            } else if (strcmp(tokens[0], "mod") == 0) {
                instr.op = IR_OP_MOD;
            } else if (strcmp(tokens[0], "cmpeq") == 0) {
                instr.op = IR_OP_CMPEQ;
            } else if (strcmp(tokens[0], "cmpne") == 0) {
                instr.op = IR_OP_CMPNE;
            } else if (strcmp(tokens[0], "cmplt") == 0) {
                instr.op = IR_OP_CMPLT;
            } else if (strcmp(tokens[0], "cmple") == 0) {
                instr.op = IR_OP_CMPLE;
            } else if (strcmp(tokens[0], "cmpgt") == 0) {
                instr.op = IR_OP_CMPGT;
            } else {
                instr.op = IR_OP_CMPGE;
            }
            instr.a = find_reg(func, tokens[1]);
            instr.b = find_reg(func, tokens[2]);
            instr.c = find_reg(func, tokens[3]);
        } else if (strcmp(tokens[0], "print") == 0) {
            if (n < 2) {
                fprintf(stderr, "Line %d: print src expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_PRINT;
            instr.a = find_reg(func, tokens[1]);
        } else if (strcmp(tokens[0], "goto") == 0) {
            if (n < 2) {
                fprintf(stderr, "Line %d: goto label expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_GOTO;
            copy_name(instr.ref_name, tokens[1]);
        } else if (strcmp(tokens[0], "brnz") == 0) {
            if (n < 3) {
                fprintf(stderr, "Line %d: brnz src label expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_BRNZ;
            instr.a = find_reg(func, tokens[1]);
            copy_name(instr.ref_name, tokens[2]);
        } else if (strcmp(tokens[0], "call0") == 0) {
            if (n < 3) {
                fprintf(stderr, "Line %d: call0 dst func expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_CALL0;
            instr.a = find_reg(func, tokens[1]);
            copy_name(instr.ref_name, tokens[2]);
        } else if (strcmp(tokens[0], "call1") == 0) {
            if (n < 4) {
                fprintf(stderr, "Line %d: call1 dst func arg expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_CALL1;
            instr.a = find_reg(func, tokens[1]);
            instr.c = find_reg(func, tokens[3]);
            copy_name(instr.ref_name, tokens[2]);
        } else if (strcmp(tokens[0], "call2") == 0 || strcmp(tokens[0], "ncall2") == 0) {
            if (n < 5) {
                fprintf(stderr, "Line %d: %s dst func arg0 arg1 expected\n", line_no, tokens[0]);
                fclose(f);
                return 0;
            }
            instr.op = (strcmp(tokens[0], "call2") == 0) ? IR_OP_CALL2 : IR_OP_NCALL2;
            instr.a = find_reg(func, tokens[1]);
            instr.c = find_reg(func, tokens[3]);
            instr.imm = find_reg(func, tokens[4]);
            copy_name(instr.ref_name, tokens[2]);
        } else if (strcmp(tokens[0], "ncall0") == 0) {
            if (n < 3) {
                fprintf(stderr, "Line %d: ncall0 dst func expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_NCALL0;
            instr.a = find_reg(func, tokens[1]);
            copy_name(instr.ref_name, tokens[2]);
        } else if (strcmp(tokens[0], "ncall1") == 0) {
            if (n < 4) {
                fprintf(stderr, "Line %d: ncall1 dst func arg expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_NCALL1;
            instr.a = find_reg(func, tokens[1]);
            instr.c = find_reg(func, tokens[3]);
            copy_name(instr.ref_name, tokens[2]);
        } else if (strcmp(tokens[0], "ret") == 0) {
            if (n < 2) {
                fprintf(stderr, "Line %d: ret src expected\n", line_no);
                fclose(f);
                return 0;
            }
            instr.op = IR_OP_RET;
            instr.a = find_reg(func, tokens[1]);
        } else {
            fprintf(stderr, "Line %d: unknown command '%s'\n", line_no, tokens[0]);
            fclose(f);
            return 0;
        }

        if ((instr.op == IR_OP_SCONST || instr.op == IR_OP_MOV || instr.op == IR_OP_ADD || instr.op == IR_OP_SUB ||
             instr.op == IR_OP_MUL || instr.op == IR_OP_DIV || instr.op == IR_OP_MOD ||
             instr.op == IR_OP_CMPEQ || instr.op == IR_OP_CMPNE || instr.op == IR_OP_CMPLT ||
             instr.op == IR_OP_CMPLE || instr.op == IR_OP_CMPGT || instr.op == IR_OP_CMPGE ||
             instr.op == IR_OP_PRINT || instr.op == IR_OP_BRNZ || instr.op == IR_OP_CALL0 ||
             instr.op == IR_OP_CALL1 || instr.op == IR_OP_CALL2 || instr.op == IR_OP_NCALL0 ||
             instr.op == IR_OP_NCALL1 || instr.op == IR_OP_NCALL2 || instr.op == IR_OP_RET) &&
            instr.a < 0) {
            fprintf(stderr, "Line %d: unresolved register in operand A\n", line_no);
            fclose(f);
            return 0;
        }
        if ((instr.op == IR_OP_MOV || instr.op == IR_OP_ADD || instr.op == IR_OP_SUB ||
             instr.op == IR_OP_MUL || instr.op == IR_OP_DIV || instr.op == IR_OP_MOD ||
             instr.op == IR_OP_CMPEQ || instr.op == IR_OP_CMPNE || instr.op == IR_OP_CMPLT ||
             instr.op == IR_OP_CMPLE || instr.op == IR_OP_CMPGT || instr.op == IR_OP_CMPGE) &&
            instr.b < 0) {
            fprintf(stderr, "Line %d: unresolved register in operand B\n", line_no);
            fclose(f);
            return 0;
        }
        if ((instr.op == IR_OP_ADD || instr.op == IR_OP_SUB || instr.op == IR_OP_MUL ||
             instr.op == IR_OP_DIV || instr.op == IR_OP_MOD || instr.op == IR_OP_CMPEQ ||
             instr.op == IR_OP_CMPNE || instr.op == IR_OP_CMPLT || instr.op == IR_OP_CMPLE ||
             instr.op == IR_OP_CMPGT || instr.op == IR_OP_CMPGE || instr.op == IR_OP_CALL1 ||
             instr.op == IR_OP_CALL2 || instr.op == IR_OP_NCALL1 || instr.op == IR_OP_NCALL2) &&
            instr.c < 0) {
            fprintf(stderr, "Line %d: unresolved register in operand C\n", line_no);
            fclose(f);
            return 0;
        }
        if ((instr.op == IR_OP_CALL2 || instr.op == IR_OP_NCALL2) && instr.imm < 0) {
            fprintf(stderr, "Line %d: unresolved register in operand D\n", line_no);
            fclose(f);
            return 0;
        }

        if (!push_instr(func, &instr)) {
            fprintf(stderr, "Line %d: out of memory while adding instruction\n", line_no);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return 1;
}

static void free_bc_program(bc_program_t *p) {
    int i;
    if (p == NULL) {
        return;
    }
    for (i = 0; i < p->funcs_len; ++i) {
        free(p->funcs[i].code);
    }
    for (i = 0; i < p->strings_len; ++i) {
        free(p->strings[i].bytes);
    }
    free(p->funcs);
    free(p->strings);
    p->funcs = NULL;
    p->strings = NULL;
    p->funcs_len = 0;
    p->strings_len = 0;
}

static int push_bc_string(bc_program_t *p, const char *bytes, uint32_t len) {
    bc_string_t *new_mem;
    bc_string_t *slot;
    int32_t i;
    for (i = 0; i < p->strings_len; ++i) {
        if (p->strings[i].len == len && memcmp(p->strings[i].bytes, bytes, len) == 0) {
            return i;
        }
    }
    new_mem = (bc_string_t *)realloc(p->strings, (size_t)(p->strings_len + 1) * sizeof(bc_string_t));
    if (new_mem == NULL) {
        return -1;
    }
    p->strings = new_mem;
    slot = &p->strings[p->strings_len];
    slot->bytes = (char *)malloc((size_t)len + 1u);
    if (slot->bytes == NULL) {
        return -1;
    }
    memcpy(slot->bytes, bytes, len);
    slot->bytes[len] = '\0';
    slot->len = len;
    p->strings_len++;
    return p->strings_len - 1;
}

static int resolve_native_name(const char *name) {
    if (strcmp(name, "puts") == 0) {
        return 1;
    }
    if (strcmp(name, "putchar") == 0) {
        return 2;
    }
    if (strcmp(name, "readint") == 0) {
        return 3;
    }
    if (strcmp(name, "readchar") == 0) {
        return 4;
    }
    if (strcmp(name, "printint") == 0) {
        return 5;
    }
    return 0;
}

static int compile_ir_to_bc(const ir_program_t *ir, bc_program_t *out) {
    int fi;
    memset(out, 0, sizeof(*out));
    copy_name(out->program_name, ir->program_name);
    out->funcs_len = (int32_t)ir->funcs_len;
    out->funcs = (bc_function_t *)calloc(ir->funcs_len, sizeof(bc_function_t));
    if (out->funcs == NULL) {
        return 0;
    }
    out->entry_index = find_function_index(ir, "main");
    if (out->entry_index < 0) {
        out->entry_index = 0;
    }

    for (fi = 0; fi < (int)ir->funcs_len; ++fi) {
        const ir_function_t *src = &ir->funcs[fi];
        bc_function_t *dst = &out->funcs[fi];
        size_t i;
        copy_name(dst->name, src->name);
        dst->reg_count = (int32_t)src->regs_len;
        dst->param_count = src->param_count;
        dst->code_len = (int32_t)src->code_len;
        dst->code = (bc_instr_t *)calloc(src->code_len, sizeof(bc_instr_t));
        if (dst->code == NULL) {
            return 0;
        }
        for (i = 0; i < src->code_len; ++i) {
            const ir_instr_t *si = &src->code[i];
            bc_instr_t *di = &dst->code[i];
            di->op = (uint8_t)si->op;
            di->a = si->a;
            di->b = si->b;
            di->c = si->c;
            di->imm = si->imm;
            if (si->op == IR_OP_SCONST) {
                char *bytes = NULL;
                uint32_t len = 0;
                int string_index;
                if (!decode_hex_string(si->ref_name, &bytes, &len)) {
                    fprintf(stderr, "Function '%s' line %d: invalid string literal '%s'\n", src->name, si->line_no,
                            si->ref_name);
                    return 0;
                }
                string_index = push_bc_string(out, bytes, len);
                free(bytes);
                if (string_index < 0) {
                    return 0;
                }
                di->imm = string_index;
            } else if (si->op == IR_OP_GOTO) {
                int target = find_label(src, si->ref_name);
                if (target < 0) {
                    fprintf(stderr, "Function '%s' line %d: unknown label '%s'\n", src->name, si->line_no,
                            si->ref_name);
                    return 0;
                }
                di->a = target;
            } else if (si->op == IR_OP_BRNZ) {
                int target = find_label(src, si->ref_name);
                if (target < 0) {
                    fprintf(stderr, "Function '%s' line %d: unknown label '%s'\n", src->name, si->line_no,
                            si->ref_name);
                    return 0;
                }
                di->b = target;
            } else if (si->op == IR_OP_CALL0 || si->op == IR_OP_CALL1 || si->op == IR_OP_CALL2) {
                int callee = find_function_index(ir, si->ref_name);
                if (callee < 0) {
                    fprintf(stderr, "Function '%s' line %d: unknown function '%s'\n", src->name, si->line_no,
                            si->ref_name);
                    return 0;
                }
                if (si->op == IR_OP_CALL0 && ir->funcs[callee].param_count != 0) {
                    fprintf(stderr, "Function '%s' line %d: call0 to '%s' but callee has %d params\n", src->name,
                            si->line_no, si->ref_name, ir->funcs[callee].param_count);
                    return 0;
                }
                if (si->op == IR_OP_CALL1 && ir->funcs[callee].param_count != 1) {
                    fprintf(stderr, "Function '%s' line %d: call1 to '%s' but callee has %d params\n", src->name,
                            si->line_no, si->ref_name, ir->funcs[callee].param_count);
                    return 0;
                }
                if (si->op == IR_OP_CALL2 && ir->funcs[callee].param_count != 2) {
                    fprintf(stderr, "Function '%s' line %d: call2 to '%s' but callee has %d params\n", src->name,
                            si->line_no, si->ref_name, ir->funcs[callee].param_count);
                    return 0;
                }
                di->b = callee;
            } else if (si->op == IR_OP_NCALL0 || si->op == IR_OP_NCALL1 || si->op == IR_OP_NCALL2) {
                int native_id = resolve_native_name(si->ref_name);
                if (native_id == 0) {
                    fprintf(stderr, "Function '%s' line %d: unknown native '%s'\n", src->name, si->line_no,
                            si->ref_name);
                    return 0;
                }
                di->b = native_id;
            }
        }
    }
    return 1;
}

static int write_u32(FILE *f, uint32_t v) {
    return fwrite(&v, sizeof(v), 1u, f) == 1u;
}

static int write_i32(FILE *f, int32_t v) {
    return fwrite(&v, sizeof(v), 1u, f) == 1u;
}

static int write_i64(FILE *f, int64_t v) {
    return fwrite(&v, sizeof(v), 1u, f) == 1u;
}

static int serialize_bc(const bc_program_t *p, const char *path) {
    FILE *f = fopen(path, "wb");
    int i;
    if (f == NULL) {
        fprintf(stderr, "Cannot open output binary: %s\n", path);
        return 0;
    }
    if (fwrite("M6BC", 1u, 4u, f) != 4u) {
        fclose(f);
        return 0;
    }
    if (!write_u32(f, 2u) || !write_i32(f, p->funcs_len) || !write_i32(f, p->entry_index) ||
        !write_i32(f, p->strings_len) ||
        !write_u32(f, (uint32_t)strlen(p->program_name)) ||
        fwrite(p->program_name, 1u, strlen(p->program_name), f) != strlen(p->program_name)) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < p->strings_len; ++i) {
        if (!write_u32(f, p->strings[i].len) ||
            fwrite(p->strings[i].bytes, 1u, p->strings[i].len, f) != p->strings[i].len) {
            fclose(f);
            return 0;
        }
    }
    for (i = 0; i < p->funcs_len; ++i) {
        const bc_function_t *fn = &p->funcs[i];
        int j;
        size_t name_len = strlen(fn->name);
        if (!write_u32(f, (uint32_t)name_len) || fwrite(fn->name, 1u, name_len, f) != name_len ||
            !write_i32(f, fn->reg_count) || !write_i32(f, fn->param_count) || !write_i32(f, fn->code_len)) {
            fclose(f);
            return 0;
        }
        for (j = 0; j < fn->code_len; ++j) {
            const bc_instr_t *ins = &fn->code[j];
            if (fwrite(&ins->op, 1u, 1u, f) != 1u || !write_i32(f, ins->a) || !write_i32(f, ins->b) ||
                !write_i32(f, ins->c) || !write_i64(f, ins->imm)) {
                fclose(f);
                return 0;
            }
        }
    }
    fclose(f);
    return 1;
}

static int read_u32(FILE *f, uint32_t *out) {
    return fread(out, sizeof(*out), 1u, f) == 1u;
}

static int read_i32(FILE *f, int32_t *out) {
    return fread(out, sizeof(*out), 1u, f) == 1u;
}

static int read_i64(FILE *f, int64_t *out) {
    return fread(out, sizeof(*out), 1u, f) == 1u;
}

static int load_bc(const char *path, bc_program_t *out) {
    FILE *f = fopen(path, "rb");
    uint8_t magic[4];
    uint32_t version;
    uint32_t pname_len;
    int32_t strings_len = 0;
    int i;

    memset(out, 0, sizeof(*out));
    if (f == NULL) {
        fprintf(stderr, "Cannot open bytecode file: %s\n", path);
        return 0;
    }
    if (fread(magic, 1u, 4u, f) != 4u || memcmp(magic, "M6BC", 4u) != 0) {
        fclose(f);
        fprintf(stderr, "Invalid bytecode magic in %s\n", path);
        return 0;
    }
    if (!read_u32(f, &version) || version != 2u || !read_i32(f, &out->funcs_len) ||
        !read_i32(f, &out->entry_index) || !read_i32(f, &strings_len) || !read_u32(f, &pname_len)) {
        fclose(f);
        return 0;
    }
    if (pname_len >= NAME_MAX_LEN) {
        fclose(f);
        fprintf(stderr, "Program name too long\n");
        return 0;
    }
    if (fread(out->program_name, 1u, pname_len, f) != pname_len) {
        fclose(f);
        return 0;
    }
    out->program_name[pname_len] = '\0';
    out->strings_len = strings_len;
    if (out->strings_len > 0) {
        out->strings = (bc_string_t *)calloc((size_t)out->strings_len, sizeof(bc_string_t));
        if (out->strings == NULL) {
            fclose(f);
            return 0;
        }
        for (i = 0; i < out->strings_len; ++i) {
            uint32_t len = 0;
            if (!read_u32(f, &len)) {
                fclose(f);
                return 0;
            }
            out->strings[i].bytes = (char *)malloc((size_t)len + 1u);
            if (out->strings[i].bytes == NULL) {
                fclose(f);
                return 0;
            }
            if (fread(out->strings[i].bytes, 1u, len, f) != len) {
                fclose(f);
                return 0;
            }
            out->strings[i].bytes[len] = '\0';
            out->strings[i].len = len;
        }
    }
    out->funcs = (bc_function_t *)calloc((size_t)out->funcs_len, sizeof(bc_function_t));
    if (out->funcs == NULL) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < out->funcs_len; ++i) {
        uint32_t name_len;
        int j;
        bc_function_t *fn = &out->funcs[i];
        if (!read_u32(f, &name_len) || name_len >= NAME_MAX_LEN ||
            fread(fn->name, 1u, name_len, f) != name_len || !read_i32(f, &fn->reg_count) ||
            !read_i32(f, &fn->param_count) || !read_i32(f, &fn->code_len)) {
            fclose(f);
            return 0;
        }
        fn->name[name_len] = '\0';
        fn->code = (bc_instr_t *)calloc((size_t)fn->code_len, sizeof(bc_instr_t));
        if (fn->code == NULL) {
            fclose(f);
            return 0;
        }
        for (j = 0; j < fn->code_len; ++j) {
            bc_instr_t *ins = &fn->code[j];
            if (fread(&ins->op, 1u, 1u, f) != 1u || !read_i32(f, &ins->a) || !read_i32(f, &ins->b) ||
                !read_i32(f, &ins->c) || !read_i64(f, &ins->imm)) {
                fclose(f);
                return 0;
            }
        }
    }
    fclose(f);
    return 1;
}

static const char *op_name(uint8_t op) {
    switch (op) {
    case BC_OP_CONST:
        return "const";
    case BC_OP_SCONST:
        return "sconst";
    case BC_OP_MOV:
        return "mov";
    case BC_OP_ADD:
        return "add";
    case BC_OP_SUB:
        return "sub";
    case BC_OP_MUL:
        return "mul";
    case BC_OP_DIV:
        return "div";
    case BC_OP_MOD:
        return "mod";
    case BC_OP_CMPEQ:
        return "cmpeq";
    case BC_OP_CMPNE:
        return "cmpne";
    case BC_OP_CMPLT:
        return "cmplt";
    case BC_OP_CMPLE:
        return "cmple";
    case BC_OP_CMPGT:
        return "cmpgt";
    case BC_OP_CMPGE:
        return "cmpge";
    case BC_OP_PRINT:
        return "print";
    case BC_OP_GOTO:
        return "goto";
    case BC_OP_BRNZ:
        return "brnz";
    case BC_OP_CALL0:
        return "call0";
    case BC_OP_CALL1:
        return "call1";
    case BC_OP_CALL2:
        return "call2";
    case BC_OP_NCALL0:
        return "ncall0";
    case BC_OP_NCALL1:
        return "ncall1";
    case BC_OP_NCALL2:
        return "ncall2";
    case BC_OP_RET:
        return "ret";
    default:
        return "unknown";
    }
}

static int dump_json(const bc_program_t *p, const char *path) {
    FILE *f = fopen(path, "w");
    int i;
    if (f == NULL) {
        fprintf(stderr, "Cannot open json output: %s\n", path);
        return 0;
    }
    fprintf(f, "{\n");
    fprintf(f, "  \"program\": \"%s\",\n", p->program_name);
    fprintf(f, "  \"entry\": %d,\n", p->entry_index);
    fprintf(f, "  \"strings\": %d,\n", p->strings_len);
    fprintf(f, "  \"functions\": [\n");
    for (i = 0; i < p->funcs_len; ++i) {
        const bc_function_t *fn = &p->funcs[i];
        int j;
        fprintf(f, "    {\n");
        fprintf(f, "      \"name\": \"%s\",\n", fn->name);
        fprintf(f, "      \"reg_count\": %d,\n", fn->reg_count);
        fprintf(f, "      \"param_count\": %d,\n", fn->param_count);
        fprintf(f, "      \"code\": [\n");
        for (j = 0; j < fn->code_len; ++j) {
            const bc_instr_t *in = &fn->code[j];
            fprintf(f, "        {\"op\":\"%s\",\"a\":%d,\"b\":%d,\"c\":%d,\"imm\":%lld}%s\n", op_name(in->op),
                    in->a, in->b, in->c, (long long)in->imm, (j + 1 < fn->code_len) ? "," : "");
        }
        fprintf(f, "      ]\n");
        fprintf(f, "    }%s\n", (i + 1 < p->funcs_len) ? "," : "");
    }
    fprintf(f, "  ]\n");
    fprintf(f, "}\n");
    fclose(f);
    return 1;
}

static int emit_raku_string_expr(FILE *f, const bc_string_t *str) {
    uint32_t i;
    if (fprintf(f, "Buf.new(") < 0) {
        return 0;
    }
    for (i = 0; i < str->len; ++i) {
        if (i > 0 && fprintf(f, ", ") < 0) {
            return 0;
        }
        if (fprintf(f, "0x%02X", (unsigned char)str->bytes[i]) < 0) {
            return 0;
        }
    }
    if (fprintf(f, ").decode('utf8')") < 0) {
        return 0;
    }
    return 1;
}

static int emit_raku_program(const bc_program_t *p, const char *path) {
    FILE *f;
    int i;

    f = fopen(path, "w");
    if (f == NULL) {
        fprintf(stderr, "Cannot open Raku output: %s\n", path);
        return 0;
    }

    if (fprintf(f, "use v6;\n\n") < 0 ||
        fprintf(f, "# Generated by hlvm_moar6 from program '%s'.\n", p->program_name) < 0 ||
        fprintf(f, "# Compile to MoarVM bytecode with:\n") < 0 ||
        fprintf(f, "#   raku --target=mbc %s > output.mbc\n\n", path) < 0 ||
        fprintf(f, "constant $ENTRY_INDEX = %d;\n", p->entry_index) < 0 ||
        fprintf(f, "constant $OP_CONST = %d;\n", BC_OP_CONST) < 0 ||
        fprintf(f, "constant $OP_SCONST = %d;\n", BC_OP_SCONST) < 0 ||
        fprintf(f, "constant $OP_MOV = %d;\n", BC_OP_MOV) < 0 ||
        fprintf(f, "constant $OP_ADD = %d;\n", BC_OP_ADD) < 0 ||
        fprintf(f, "constant $OP_SUB = %d;\n", BC_OP_SUB) < 0 ||
        fprintf(f, "constant $OP_MUL = %d;\n", BC_OP_MUL) < 0 ||
        fprintf(f, "constant $OP_DIV = %d;\n", BC_OP_DIV) < 0 ||
        fprintf(f, "constant $OP_MOD = %d;\n", BC_OP_MOD) < 0 ||
        fprintf(f, "constant $OP_CMPEQ = %d;\n", BC_OP_CMPEQ) < 0 ||
        fprintf(f, "constant $OP_CMPNE = %d;\n", BC_OP_CMPNE) < 0 ||
        fprintf(f, "constant $OP_CMPLT = %d;\n", BC_OP_CMPLT) < 0 ||
        fprintf(f, "constant $OP_CMPLE = %d;\n", BC_OP_CMPLE) < 0 ||
        fprintf(f, "constant $OP_CMPGT = %d;\n", BC_OP_CMPGT) < 0 ||
        fprintf(f, "constant $OP_CMPGE = %d;\n", BC_OP_CMPGE) < 0 ||
        fprintf(f, "constant $OP_PRINT = %d;\n", BC_OP_PRINT) < 0 ||
        fprintf(f, "constant $OP_GOTO = %d;\n", BC_OP_GOTO) < 0 ||
        fprintf(f, "constant $OP_BRNZ = %d;\n", BC_OP_BRNZ) < 0 ||
        fprintf(f, "constant $OP_CALL0 = %d;\n", BC_OP_CALL0) < 0 ||
        fprintf(f, "constant $OP_CALL1 = %d;\n", BC_OP_CALL1) < 0 ||
        fprintf(f, "constant $OP_CALL2 = %d;\n", BC_OP_CALL2) < 0 ||
        fprintf(f, "constant $OP_NCALL0 = %d;\n", BC_OP_NCALL0) < 0 ||
        fprintf(f, "constant $OP_NCALL1 = %d;\n", BC_OP_NCALL1) < 0 ||
        fprintf(f, "constant $OP_NCALL2 = %d;\n", BC_OP_NCALL2) < 0 ||
        fprintf(f, "constant $OP_RET = %d;\n\n", BC_OP_RET) < 0) {
        fclose(f);
        return 0;
    }

    if (fprintf(f, "my @STRING_BYTES = (\n") < 0) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < p->strings_len; ++i) {
        if (fprintf(f, "    %u%s\n", p->strings[i].len, (i + 1 < p->strings_len) ? "," : "") < 0) {
            fclose(f);
            return 0;
        }
    }
    if (fprintf(f, ");\n\n") < 0) {
        fclose(f);
        return 0;
    }

    if (fprintf(f, "my @STRINGS = (\n") < 0) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < p->strings_len; ++i) {
        if (fprintf(f, "    ") < 0 || !emit_raku_string_expr(f, &p->strings[i]) ||
            fprintf(f, "%s\n", (i + 1 < p->strings_len) ? "," : "") < 0) {
            fclose(f);
            return 0;
        }
    }
    if (fprintf(f, ");\n\n") < 0) {
        fclose(f);
        return 0;
    }

    if (fprintf(f, "my @FUNCS = (\n") < 0) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < p->funcs_len; ++i) {
        const bc_function_t *fn = &p->funcs[i];
        int j;
        if (fprintf(f, "    {\n") < 0 ||
            fprintf(f, "        name => '%s',\n", fn->name) < 0 ||
            fprintf(f, "        reg_count => %d,\n", fn->reg_count) < 0 ||
            fprintf(f, "        param_count => %d,\n", fn->param_count) < 0 ||
            fprintf(f, "        code => [\n") < 0) {
            fclose(f);
            return 0;
        }
        for (j = 0; j < fn->code_len; ++j) {
            const bc_instr_t *in = &fn->code[j];
            if (fprintf(f, "            { op => %u, a => %d, b => %d, c => %d, imm => %lld }%s\n",
                        (unsigned)in->op, in->a, in->b, in->c, (long long)in->imm,
                        (j + 1 < fn->code_len) ? "," : "") < 0) {
                fclose(f);
                return 0;
            }
        }
        if (fprintf(f, "        ],\n") < 0 ||
            fprintf(f, "    }%s\n", (i + 1 < p->funcs_len) ? "," : "") < 0) {
            fclose(f);
            return 0;
        }
    }
    if (fprintf(f, ");\n\n") < 0) {
        fclose(f);
        return 0;
    }

    if (fputs("my @TOKEN_QUEUE = ();\n\n"
              "sub next_token(--> Str) {\n"
              "    loop {\n"
              "        if @TOKEN_QUEUE.elems > 0 {\n"
              "            return @TOKEN_QUEUE.shift.Str;\n"
              "        }\n"
              "        my $line = $*IN.get;\n"
              "        return '' unless $line.defined;\n"
              "        @TOKEN_QUEUE = $line.words.Array;\n"
              "    }\n"
              "}\n\n"
              "sub int_div(Int $lhs, Int $rhs --> Int) {\n"
              "    die 'division by zero' if $rhs == 0;\n"
              "    my Int $q = abs($lhs) div abs($rhs);\n"
              "    if ($lhs < 0) != ($rhs < 0) {\n"
              "        $q = -$q;\n"
              "    }\n"
              "    return $q;\n"
              "}\n\n"
              "sub int_mod(Int $lhs, Int $rhs --> Int) {\n"
              "    return $lhs - int_div($lhs, $rhs) * $rhs;\n"
              "}\n\n"
              "sub exec_native(Int $native_id, Int $arg0, Int $arg1, Int $argc --> Int) {\n"
              "    if $native_id == 1 {\n"
              "        die 'puts expects one string argument' unless $argc == 1 && $arg0 >= 0 && $arg0 < @STRINGS.elems;\n"
              "        print @STRINGS[$arg0];\n"
              "        return @STRING_BYTES[$arg0].Int;\n"
              "    }\n"
              "    elsif $native_id == 2 {\n"
              "        die 'putchar expects one argument' unless $argc == 1;\n"
              "        print chr($arg0);\n"
              "        return $arg0;\n"
              "    }\n"
              "    elsif $native_id == 3 {\n"
              "        die 'readint expects no arguments' unless $argc == 0;\n"
              "        my $tok = next_token();\n"
              "        return -1 if $tok eq '';\n"
              "        return $tok.Int;\n"
              "    }\n"
              "    elsif $native_id == 4 {\n"
              "        die 'readchar expects no arguments' unless $argc == 0;\n"
              "        my $tok = next_token();\n"
              "        return -1 if $tok eq '';\n"
              "        return ord($tok.substr(0, 1));\n"
              "    }\n"
              "    elsif $native_id == 5 {\n"
              "        die 'printint expects one argument' unless $argc == 1;\n"
              "        print $arg0;\n"
              "        return $arg0;\n"
              "    }\n"
              "    die 'Unknown native id ' ~ $native_id;\n"
              "}\n\n", f) == EOF ||
        fputs("sub exec_function(Int $func_idx, @args, Int :$depth = 0 --> Int) {\n"
              "    die 'Max call depth exceeded' if $depth > 64;\n"
              "    die 'Invalid function index ' ~ $func_idx if $func_idx < 0 || $func_idx >= @FUNCS.elems;\n"
              "    my %fn = @FUNCS[$func_idx].Hash;\n"
              "    my Int $reg_count = %fn<reg_count>.Int;\n"
              "    my Int $param_count = %fn<param_count>.Int;\n"
              "    my @code = %fn<code>.Array;\n"
              "    my @regs = 0 xx $reg_count;\n"
              "    my Int $copy_count = @args.elems < $param_count ?? @args.elems !! $param_count;\n"
              "    for ^$copy_count -> $i {\n"
              "        @regs[$i] = @args[$i].Int;\n"
              "    }\n"
              "    my Int $pc = 0;\n"
              "    loop {\n"
              "        die 'Function ' ~ %fn<name> ~ ' exited without RET' if $pc < 0 || $pc >= @code.elems;\n"
              "        my %ins = @code[$pc].Hash;\n"
              "        my Int $op = %ins<op>.Int;\n"
              "        if $op == $OP_CONST {\n"
              "            @regs[%ins<a>.Int] = %ins<imm>.Int;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_SCONST {\n"
              "            @regs[%ins<a>.Int] = %ins<imm>.Int;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_MOV {\n"
              "            @regs[%ins<a>.Int] = @regs[%ins<b>.Int].Int;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_ADD {\n"
              "            @regs[%ins<a>.Int] = @regs[%ins<b>.Int].Int + @regs[%ins<c>.Int].Int;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_SUB {\n"
              "            @regs[%ins<a>.Int] = @regs[%ins<b>.Int].Int - @regs[%ins<c>.Int].Int;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_MUL {\n"
              "            @regs[%ins<a>.Int] = @regs[%ins<b>.Int].Int * @regs[%ins<c>.Int].Int;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_DIV {\n"
              "            my Int $rhs = @regs[%ins<c>.Int].Int;\n"
              "            die 'Division by zero in function ' ~ %fn<name> ~ ' at pc=' ~ $pc if $rhs == 0;\n"
              "            @regs[%ins<a>.Int] = int_div(@regs[%ins<b>.Int].Int, $rhs);\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_MOD {\n"
              "            my Int $rhs = @regs[%ins<c>.Int].Int;\n"
              "            die 'Modulo by zero in function ' ~ %fn<name> ~ ' at pc=' ~ $pc if $rhs == 0;\n"
              "            @regs[%ins<a>.Int] = int_mod(@regs[%ins<b>.Int].Int, $rhs);\n"
              "            $pc = $pc + 1;\n"
              "        }\n", f) == EOF ||
        fputs("        elsif $op == $OP_CMPEQ {\n"
              "            @regs[%ins<a>.Int] = (@regs[%ins<b>.Int].Int == @regs[%ins<c>.Int].Int) ?? 1 !! 0;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_CMPNE {\n"
              "            @regs[%ins<a>.Int] = (@regs[%ins<b>.Int].Int != @regs[%ins<c>.Int].Int) ?? 1 !! 0;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_CMPLT {\n"
              "            @regs[%ins<a>.Int] = (@regs[%ins<b>.Int].Int < @regs[%ins<c>.Int].Int) ?? 1 !! 0;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_CMPLE {\n"
              "            @regs[%ins<a>.Int] = (@regs[%ins<b>.Int].Int <= @regs[%ins<c>.Int].Int) ?? 1 !! 0;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_CMPGT {\n"
              "            @regs[%ins<a>.Int] = (@regs[%ins<b>.Int].Int > @regs[%ins<c>.Int].Int) ?? 1 !! 0;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_CMPGE {\n"
              "            @regs[%ins<a>.Int] = (@regs[%ins<b>.Int].Int >= @regs[%ins<c>.Int].Int) ?? 1 !! 0;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_PRINT {\n"
              "            say @regs[%ins<a>.Int].Int;\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_GOTO {\n"
              "            $pc = %ins<a>.Int;\n"
              "        }\n"
              "        elsif $op == $OP_BRNZ {\n"
              "            if @regs[%ins<a>.Int].Int != 0 {\n"
              "                $pc = %ins<b>.Int;\n"
              "            }\n"
              "            else {\n"
              "                $pc = $pc + 1;\n"
              "            }\n"
              "        }\n"
              "        elsif $op == $OP_CALL0 {\n"
              "            @regs[%ins<a>.Int] = exec_function(%ins<b>.Int, [], :depth($depth + 1));\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_CALL1 {\n"
              "            my Int $arg0 = @regs[%ins<c>.Int].Int;\n"
              "            @regs[%ins<a>.Int] = exec_function(%ins<b>.Int, [$arg0], :depth($depth + 1));\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_CALL2 {\n"
              "            my Int $arg0 = @regs[%ins<c>.Int].Int;\n"
              "            my Int $arg1 = @regs[%ins<imm>.Int].Int;\n"
              "            @regs[%ins<a>.Int] = exec_function(%ins<b>.Int, [$arg0, $arg1], :depth($depth + 1));\n"
              "            $pc = $pc + 1;\n"
              "        }\n", f) == EOF ||
        fputs("        elsif $op == $OP_NCALL0 {\n"
              "            @regs[%ins<a>.Int] = exec_native(%ins<b>.Int, 0, 0, 0);\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_NCALL1 {\n"
              "            my Int $arg0 = @regs[%ins<c>.Int].Int;\n"
              "            @regs[%ins<a>.Int] = exec_native(%ins<b>.Int, $arg0, 0, 1);\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_NCALL2 {\n"
              "            my Int $arg0 = @regs[%ins<c>.Int].Int;\n"
              "            my Int $arg1 = @regs[%ins<imm>.Int].Int;\n"
              "            @regs[%ins<a>.Int] = exec_native(%ins<b>.Int, $arg0, $arg1, 2);\n"
              "            $pc = $pc + 1;\n"
              "        }\n"
              "        elsif $op == $OP_RET {\n"
              "            return @regs[%ins<a>.Int].Int;\n"
              "        }\n"
              "        else {\n"
              "            die 'Unknown opcode ' ~ $op ~ ' in function ' ~ %fn<name> ~ ' at pc=' ~ $pc;\n"
              "        }\n"
              "    }\n"
              "}\n\n"
              "exec_function($ENTRY_INDEX, []);\n", f) == EOF) {
        fclose(f);
        return 0;
    }

    fclose(f);
    return 1;
}

static int emit_nqp_make_string_sub(FILE *f, int index, const bc_string_t *str) {
    uint32_t i;
    if (fprintf(f, "sub string_%d() {\n", index) < 0 ||
        fprintf(f, "    my $buf := nqp::create(create_buf());\n") < 0) {
        return 0;
    }
    for (i = 0; i < str->len; ++i) {
        if (fprintf(f, "    nqp::push_i($buf, %u);\n", (unsigned)(unsigned char)str->bytes[i]) < 0) {
            return 0;
        }
    }
    if (fprintf(f, "    nqp::decode($buf, 'utf8')\n") < 0 ||
        fprintf(f, "}\n\n") < 0) {
        return 0;
    }
    return 1;
}

static int emit_nqp_program(const bc_program_t *p, const char *path) {
    FILE *f;
    int i;

    f = fopen(path, "w");
    if (f == NULL) {
        fprintf(stderr, "Cannot open NQP output: %s\n", path);
        return 0;
    }

    if (fprintf(f, "#!nqp\n\n") < 0 ||
        fprintf(f, "# Generated by hlvm_moar6 from program '%s'.\n", p->program_name) < 0 ||
        fprintf(f, "# Compile with:\n") < 0 ||
        fprintf(f, "#   nqp --setting=NULL --no-regex-lib --target=mbc --output=output.moarvm %s\n", path) < 0 ||
        fprintf(f, "# Run with:\n") < 0 ||
        fprintf(f, "#   moar output.moarvm\n\n") < 0 ||
        fprintf(f, "my $UINT8 := nqp::newtype(nqp::null(), 'P6int');\n") < 0 ||
        fprintf(f, "nqp::composetype($UINT8, nqp::hash('integer', nqp::hash('bits', 8, 'unsigned', 1)));\n\n") < 0 ||
        fprintf(f, "my sub create_buf() {\n") < 0 ||
        fprintf(f, "    my $buf := nqp::newtype(nqp::null(), 'VMArray');\n") < 0 ||
        fprintf(f, "    nqp::composetype($buf, nqp::hash('array', nqp::hash('type', $UINT8)));\n") < 0 ||
        fprintf(f, "    $buf\n") < 0 ||
        fprintf(f, "}\n\n") < 0) {
        fclose(f);
        return 0;
    }

    for (i = 0; i < p->strings_len; ++i) {
        if (!emit_nqp_make_string_sub(f, i, &p->strings[i])) {
            fclose(f);
            return 0;
        }
    }

    if (fprintf(f, "sub string_by_id($id) {\n") < 0) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < p->strings_len; ++i) {
        if (fprintf(f, "    %s nqp::iseq_i(nqp::unbox_i($id), %d) {\n", (i == 0) ? "if" : "elsif", i) < 0 ||
            fprintf(f, "        string_%d()\n", i) < 0 ||
            fprintf(f, "    }\n") < 0) {
            fclose(f);
            return 0;
        }
    }
    if (p->strings_len > 0) {
        if (fprintf(f, "    else {\n") < 0 ||
            fprintf(f, "        nqp::die('Invalid string id')\n") < 0 ||
            fprintf(f, "    }\n") < 0) {
            fclose(f);
            return 0;
        }
    } else {
        if (fprintf(f, "    nqp::die('Invalid string id')\n") < 0) {
            fclose(f);
            return 0;
        }
    }
    if (fprintf(f, "}\n\n") < 0 ||
        fprintf(f, "sub string_len_by_id($id) {\n") < 0) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < p->strings_len; ++i) {
        if (fprintf(f, "    %s nqp::iseq_i(nqp::unbox_i($id), %d) {\n", (i == 0) ? "if" : "elsif", i) < 0 ||
        fprintf(f, "        nqp::add_i(%u, 0)\n", p->strings[i].len) < 0 ||
            fprintf(f, "    }\n") < 0) {
            fclose(f);
            return 0;
        }
    }
    if (p->strings_len > 0) {
        if (fprintf(f, "    else {\n") < 0 ||
            fprintf(f, "        nqp::die('Invalid string id')\n") < 0 ||
            fprintf(f, "    }\n") < 0) {
            fclose(f);
            return 0;
        }
    } else {
        if (fprintf(f, "    nqp::die('Invalid string id')\n") < 0) {
            fclose(f);
            return 0;
        }
    }
    if (fprintf(f, "}\n\n") < 0 ||
        fprintf(f, "my $STDIN := nqp::getstdin();\n") < 0 ||
        fprintf(f, "my $HAS_PUSHBACK := nqp::add_i(0, 0);\n") < 0 ||
        fprintf(f, "my $PUSHBACK_CHAR := nqp::add_i(0, 0);\n\n") < 0) {
        fclose(f);
        return 0;
    }

    if (fputs("sub next_byte() {\n"
              "    if nqp::isne_i(nqp::unbox_i($HAS_PUSHBACK), 0) {\n"
              "        $HAS_PUSHBACK := nqp::add_i(0, 0);\n"
              "        $PUSHBACK_CHAR\n"
              "    }\n"
              "    else {\n"
              "        my $buf := nqp::create(create_buf());\n"
              "        nqp::readfh($STDIN, $buf, 1);\n"
              "        if nqp::iseq_i(nqp::elems($buf), 0) {\n"
              "            nqp::add_i(-1, 0)\n"
              "        }\n"
              "        else {\n"
              "            nqp::atpos_u($buf, 0)\n"
              "        }\n"
              "    }\n"
              "}\n\n"
              "sub unread_byte($ch) {\n"
              "    if nqp::isge_i(nqp::unbox_i($ch), 0) {\n"
              "        $HAS_PUSHBACK := nqp::add_i(1, 0);\n"
              "        $PUSHBACK_CHAR := $ch;\n"
              "    }\n"
              "    nqp::add_i(0, 0)\n"
              "}\n\n"
              "sub is_space($ch) {\n"
              "    if nqp::iseq_i(nqp::unbox_i($ch), 32) {\n"
              "        nqp::add_i(1, 0)\n"
              "    }\n"
              "    elsif nqp::iseq_i(nqp::unbox_i($ch), 9) {\n"
              "        nqp::add_i(1, 0)\n"
              "    }\n"
              "    elsif nqp::iseq_i(nqp::unbox_i($ch), 10) {\n"
              "        nqp::add_i(1, 0)\n"
              "    }\n"
              "    elsif nqp::iseq_i(nqp::unbox_i($ch), 13) {\n"
              "        nqp::add_i(1, 0)\n"
              "    }\n"
              "    else {\n"
              "        nqp::add_i(0, 0)\n"
              "    }\n"
              "}\n\n"
              "sub read_char_code() {\n"
              "    my $ch := next_byte();\n"
              "    while nqp::isge_i(nqp::unbox_i($ch), 0) {\n"
              "        if nqp::isne_i(nqp::unbox_i(is_space($ch)), 0) {\n"
              "            $ch := next_byte();\n"
              "        }\n"
              "        else {\n"
              "            last;\n"
              "        }\n"
              "    }\n"
              "    $ch\n"
              "}\n\n"
              "sub read_int_value() {\n"
              "    my $ch := next_byte();\n"
              "    my $negative := nqp::add_i(0, 0);\n"
              "    my $value := nqp::add_i(0, 0);\n"
              "    while nqp::isge_i(nqp::unbox_i($ch), 0) {\n"
              "        if nqp::isne_i(nqp::unbox_i(is_space($ch)), 0) {\n"
              "            $ch := next_byte();\n"
              "        }\n"
              "        else {\n"
              "            last;\n"
              "        }\n"
              "    }\n"
              "    if nqp::islt_i(nqp::unbox_i($ch), 0) {\n"
              "        return nqp::add_i(-1, 0);\n"
              "    }\n"
              "    if nqp::iseq_i(nqp::unbox_i($ch), 45) {\n"
              "        $negative := nqp::add_i(1, 0);\n"
              "        $ch := next_byte();\n"
              "    }\n"
              "    while nqp::isge_i(nqp::unbox_i($ch), 48) {\n"
              "        if nqp::isle_i(nqp::unbox_i($ch), 57) {\n"
              "            $value := nqp::add_i(nqp::mul_i(nqp::unbox_i($value), 10), nqp::sub_i(nqp::unbox_i($ch), 48));\n"
              "            $ch := next_byte();\n"
              "        }\n"
              "        else {\n"
              "            last;\n"
              "        }\n"
              "    }\n"
              "    unread_byte($ch);\n"
              "    if nqp::isne_i(nqp::unbox_i($negative), 0) {\n"
              "        $value := nqp::neg_i(nqp::unbox_i($value));\n"
              "    }\n"
              "    $value\n"
              "}\n\n"
              "sub int_div($lhs, $rhs) {\n"
              "    nqp::die('division by zero') if nqp::iseq_i(nqp::unbox_i($rhs), 0);\n"
              "    my $q := nqp::div_i(nqp::abs_i(nqp::unbox_i($lhs)), nqp::abs_i(nqp::unbox_i($rhs)));\n"
              "    my $different_signs := nqp::add_i(0, 0);\n"
              "    if nqp::islt_i(nqp::unbox_i($lhs), 0) {\n"
              "        if nqp::isge_i(nqp::unbox_i($rhs), 0) {\n"
              "            $different_signs := nqp::add_i(1, 0);\n"
              "        }\n"
              "    }\n"
              "    else {\n"
              "        if nqp::islt_i(nqp::unbox_i($rhs), 0) {\n"
              "            $different_signs := nqp::add_i(1, 0);\n"
              "        }\n"
              "    }\n"
              "    if nqp::isne_i(nqp::unbox_i($different_signs), 0) {\n"
              "        $q := nqp::neg_i(nqp::unbox_i($q));\n"
              "    }\n"
              "    $q\n"
              "}\n\n"
              "sub int_mod($lhs, $rhs) {\n"
              "    nqp::sub_i(nqp::unbox_i($lhs), nqp::mul_i(nqp::unbox_i(int_div($lhs, $rhs)), nqp::unbox_i($rhs)))\n"
              "}\n\n"
              "sub write_int_value($value) {\n"
              "    my $x := $value;\n"
              "    my $q := nqp::add_i(0, 0);\n"
              "    my $r := nqp::add_i(0, 0);\n"
              "    if nqp::islt_i(nqp::unbox_i($x), 0) {\n"
              "        nqp::print('-');\n"
              "        $x := nqp::neg_i(nqp::unbox_i($x));\n"
              "    }\n"
              "    if nqp::isge_i(nqp::unbox_i($x), 10) {\n"
              "        $q := int_div($x, 10);\n"
              "        write_int_value($q);\n"
              "    }\n"
              "    $r := int_mod($x, 10);\n"
              "    nqp::print(nqp::chr(nqp::add_i(48, nqp::unbox_i($r))));\n"
              "    nqp::add_i(0, 0)\n"
              "}\n\n", f) == EOF ||
        fputs("sub exec_native0($native_id) {\n"
              "    if nqp::iseq_i(nqp::unbox_i($native_id), 3) {\n"
              "        read_int_value()\n"
              "    }\n"
              "    elsif nqp::iseq_i(nqp::unbox_i($native_id), 4) {\n"
              "        read_char_code()\n"
              "    }\n"
              "    else {\n"
              "        nqp::die('Unsupported native0 id')\n"
              "    }\n"
              "}\n\n"
              "sub exec_native1($native_id, $arg0) {\n"
              "    if nqp::iseq_i(nqp::unbox_i($native_id), 1) {\n"
              "        my $s := string_by_id($arg0);\n"
              "        nqp::print(nqp::unbox_s($s));\n"
              "        string_len_by_id($arg0)\n"
              "    }\n"
              "    elsif nqp::iseq_i(nqp::unbox_i($native_id), 2) {\n"
              "        nqp::print(nqp::chr(nqp::unbox_i($arg0)));\n"
              "        $arg0\n"
              "    }\n"
              "    elsif nqp::iseq_i(nqp::unbox_i($native_id), 5) {\n"
              "        write_int_value($arg0);\n"
              "        $arg0\n"
              "    }\n"
              "    else {\n"
              "        nqp::die('Unsupported native1 id')\n"
              "    }\n"
              "}\n\n"
              "sub exec_native2($native_id, $arg0, $arg1) {\n"
              "    nqp::die('Unsupported native2 id')\n"
              "}\n\n", f) == EOF) {
        fclose(f);
        return 0;
    }

    for (i = 0; i < p->funcs_len; ++i) {
        const bc_function_t *fn = &p->funcs[i];
        int reg;
        int pc;

        if (fprintf(f, "sub fn_%d(", i) < 0) {
            fclose(f);
            return 0;
        }
        if (fn->param_count >= 1 && fprintf(f, "$p0") < 0) {
            fclose(f);
            return 0;
        }
        if (fn->param_count >= 2 && fprintf(f, ", $p1") < 0) {
            fclose(f);
            return 0;
        }
        if (fprintf(f, ") {\n") < 0) {
            fclose(f);
            return 0;
        }

        for (reg = 0; reg < fn->reg_count; ++reg) {
            if (reg < fn->param_count) {
                if (fprintf(f, "    my $r%d := $p%d;\n", reg, reg) < 0) {
                    fclose(f);
                    return 0;
                }
            } else {
                if (fprintf(f, "    my $r%d := nqp::add_i(0, 0);\n", reg) < 0) {
                    fclose(f);
                    return 0;
                }
            }
        }
        if (fprintf(f, "    my $pc := nqp::add_i(0, 0);\n") < 0 ||
            fprintf(f, "    while nqp::iseq_i(1, 1) {\n") < 0) {
            fclose(f);
            return 0;
        }

        for (pc = 0; pc < fn->code_len; ++pc) {
            const bc_instr_t *in = &fn->code[pc];
            const char *head = (pc == 0) ? "        if" : "        elsif";
            if (fprintf(f, "%s nqp::iseq_i(nqp::unbox_i($pc), %d) {\n", head, pc) < 0) {
                fclose(f);
                return 0;
            }
            switch (in->op) {
            case BC_OP_CONST:
            case BC_OP_SCONST:
                if (fprintf(f, "            $r%d := nqp::add_i(%lld, 0);\n", in->a, (long long)in->imm) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_MOV:
                if (fprintf(f, "            $r%d := $r%d;\n", in->a, in->b) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_ADD:
                if (fprintf(f, "            $r%d := nqp::add_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_SUB:
                if (fprintf(f, "            $r%d := nqp::sub_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_MUL:
                if (fprintf(f, "            $r%d := nqp::mul_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_DIV:
                if (fprintf(f, "            $r%d := int_div($r%d, $r%d);\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_MOD:
                if (fprintf(f, "            $r%d := int_mod($r%d, $r%d);\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CMPEQ:
                if (fprintf(f, "            $r%d := nqp::iseq_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CMPNE:
                if (fprintf(f, "            $r%d := nqp::isne_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CMPLT:
                if (fprintf(f, "            $r%d := nqp::islt_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CMPLE:
                if (fprintf(f, "            $r%d := nqp::isle_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CMPGT:
                if (fprintf(f, "            $r%d := nqp::isgt_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CMPGE:
                if (fprintf(f, "            $r%d := nqp::isge_i(nqp::unbox_i($r%d), nqp::unbox_i($r%d));\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_PRINT:
                if (fprintf(f, "            write_int_value($r%d);\n", in->a) < 0 ||
                    fprintf(f, "            nqp::print(\"\\n\");\n") < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_GOTO:
                if (fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", in->a) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_BRNZ:
                if (fprintf(f, "            if nqp::isne_i(nqp::unbox_i($r%d), 0) {\n", in->a) < 0 ||
                    fprintf(f, "                $pc := nqp::add_i(%d, 0);\n", in->b) < 0 ||
                    fprintf(f, "            }\n") < 0 ||
                    fprintf(f, "            else {\n") < 0 ||
                    fprintf(f, "                $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0 ||
                    fprintf(f, "            }\n") < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CALL0:
                if (fprintf(f, "            $r%d := fn_%d();\n", in->a, in->b) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CALL1:
                if (fprintf(f, "            $r%d := fn_%d($r%d);\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_CALL2:
                if (fprintf(f, "            $r%d := fn_%d($r%d, $r%lld);\n", in->a, in->b, in->c,
                            (long long)in->imm) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_NCALL0:
                if (fprintf(f, "            $r%d := exec_native0(%d);\n", in->a, in->b) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_NCALL1:
                if (fprintf(f, "            $r%d := exec_native1(%d, $r%d);\n", in->a, in->b, in->c) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_NCALL2:
                if (fprintf(f, "            $r%d := exec_native2(%d, $r%d, $r%lld);\n", in->a, in->b, in->c,
                            (long long)in->imm) < 0 ||
                    fprintf(f, "            $pc := nqp::add_i(%d, 0);\n", pc + 1) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            case BC_OP_RET:
                if (fprintf(f, "            return $r%d;\n", in->a) < 0) {
                    fclose(f);
                    return 0;
                }
                break;
            default:
                fclose(f);
                fprintf(stderr, "Unsupported opcode %u in NQP emitter\n", (unsigned)in->op);
                return 0;
            }
            if (fprintf(f, "        }\n") < 0) {
                fclose(f);
                return 0;
            }
        }

        if (fprintf(f, "        else {\n") < 0 ||
            fprintf(f, "            nqp::die('Function %s exited without RET');\n", fn->name) < 0 ||
            fprintf(f, "        }\n") < 0 ||
            fprintf(f, "    }\n") < 0 ||
            fprintf(f, "}\n\n") < 0) {
            fclose(f);
            return 0;
        }
    }

    if (fprintf(f, "fn_%d();\n", p->entry_index) < 0) {
        fclose(f);
        return 0;
    }

    fclose(f);
    return 1;
}

static const bc_string_t *lookup_string(const bc_program_t *p, int64_t id) {
    if (id < 0 || id >= p->strings_len) {
        return NULL;
    }
    return &p->strings[id];
}

static int64_t exec_native(const bc_program_t *p, int native_id, int64_t arg0, int64_t arg1, int argc, int *ok) {
    (void)arg1;
    if (!*ok) {
        return 0;
    }
    switch (native_id) {
    case 1: {
        const bc_string_t *str = lookup_string(p, arg0);
        if (argc != 1 || str == NULL) {
            fprintf(stderr, "puts expects one string argument\n");
            *ok = 0;
            return 0;
        }
        fwrite(str->bytes, 1u, str->len, stdout);
        return (int64_t)str->len;
    }
    case 2:
        if (argc != 1) {
            fprintf(stderr, "putchar expects one argument\n");
            *ok = 0;
            return 0;
        }
        return putchar((int)arg0);
    case 3: {
        long long value = 0;
        if (argc != 0) {
            fprintf(stderr, "readint expects no arguments\n");
            *ok = 0;
            return 0;
        }
        if (scanf("%lld", &value) != 1) {
            return -1;
        }
        return value;
    }
    case 4: {
        int ch;
        if (argc != 0) {
            fprintf(stderr, "readchar expects no arguments\n");
            *ok = 0;
            return 0;
        }
        do {
            ch = getchar();
        } while (ch != EOF && isspace((unsigned char)ch));
        return (ch == EOF) ? -1 : ch;
    }
    case 5:
        if (argc != 1) {
            fprintf(stderr, "printint expects one argument\n");
            *ok = 0;
            return 0;
        }
        printf("%lld", (long long)arg0);
        return arg0;
    default:
        fprintf(stderr, "Unknown native id %d\n", native_id);
        *ok = 0;
        return 0;
    }
}

static int64_t exec_function(const bc_program_t *p, int func_idx, const int64_t *args, int argc, int *ok, int depth) {
    const bc_function_t *fn;
    int64_t *regs;
    int pc = 0;
    int i;
    if (depth > 64) {
        fprintf(stderr, "Max call depth exceeded\n");
        *ok = 0;
        return 0;
    }
    if (func_idx < 0 || func_idx >= p->funcs_len) {
        fprintf(stderr, "Invalid function index %d\n", func_idx);
        *ok = 0;
        return 0;
    }
    fn = &p->funcs[func_idx];
    regs = (int64_t *)calloc((size_t)fn->reg_count, sizeof(int64_t));
    if (regs == NULL) {
        *ok = 0;
        return 0;
    }
    for (i = 0; i < argc && i < fn->param_count && i < fn->reg_count; ++i) {
        regs[i] = args[i];
    }
    while (*ok && pc >= 0 && pc < fn->code_len) {
        const bc_instr_t *in = &fn->code[pc];
        switch (in->op) {
        case BC_OP_CONST:
            regs[in->a] = in->imm;
            pc++;
            break;
        case BC_OP_SCONST:
            regs[in->a] = in->imm;
            pc++;
            break;
        case BC_OP_MOV:
            regs[in->a] = regs[in->b];
            pc++;
            break;
        case BC_OP_ADD:
            regs[in->a] = regs[in->b] + regs[in->c];
            pc++;
            break;
        case BC_OP_SUB:
            regs[in->a] = regs[in->b] - regs[in->c];
            pc++;
            break;
        case BC_OP_MUL:
            regs[in->a] = regs[in->b] * regs[in->c];
            pc++;
            break;
        case BC_OP_DIV:
            if (regs[in->c] == 0) {
                fprintf(stderr, "Division by zero in function '%s' at pc=%d\n", fn->name, pc);
                *ok = 0;
                break;
            }
            regs[in->a] = regs[in->b] / regs[in->c];
            pc++;
            break;
        case BC_OP_MOD:
            if (regs[in->c] == 0) {
                fprintf(stderr, "Modulo by zero in function '%s' at pc=%d\n", fn->name, pc);
                *ok = 0;
                break;
            }
            regs[in->a] = regs[in->b] % regs[in->c];
            pc++;
            break;
        case BC_OP_CMPEQ:
            regs[in->a] = (regs[in->b] == regs[in->c]) ? 1 : 0;
            pc++;
            break;
        case BC_OP_CMPNE:
            regs[in->a] = (regs[in->b] != regs[in->c]) ? 1 : 0;
            pc++;
            break;
        case BC_OP_CMPLT:
            regs[in->a] = (regs[in->b] < regs[in->c]) ? 1 : 0;
            pc++;
            break;
        case BC_OP_CMPLE:
            regs[in->a] = (regs[in->b] <= regs[in->c]) ? 1 : 0;
            pc++;
            break;
        case BC_OP_CMPGT:
            regs[in->a] = (regs[in->b] > regs[in->c]) ? 1 : 0;
            pc++;
            break;
        case BC_OP_CMPGE:
            regs[in->a] = (regs[in->b] >= regs[in->c]) ? 1 : 0;
            pc++;
            break;
        case BC_OP_PRINT:
            printf("%lld\n", (long long)regs[in->a]);
            pc++;
            break;
        case BC_OP_GOTO:
            pc = in->a;
            break;
        case BC_OP_BRNZ:
            if (regs[in->a] != 0) {
                pc = in->b;
            } else {
                pc++;
            }
            break;
        case BC_OP_CALL0: {
            int64_t ret = exec_function(p, in->b, NULL, 0, ok, depth + 1);
            regs[in->a] = ret;
            pc++;
            break;
        }
        case BC_OP_CALL1: {
            int64_t arg0 = regs[in->c];
            int64_t ret = exec_function(p, in->b, &arg0, 1, ok, depth + 1);
            regs[in->a] = ret;
            pc++;
            break;
        }
        case BC_OP_CALL2: {
            int64_t call_args[2];
            int64_t ret;
            call_args[0] = regs[in->c];
            call_args[1] = regs[(int)in->imm];
            ret = exec_function(p, in->b, call_args, 2, ok, depth + 1);
            regs[in->a] = ret;
            pc++;
            break;
        }
        case BC_OP_NCALL0:
            regs[in->a] = exec_native(p, in->b, 0, 0, 0, ok);
            pc++;
            break;
        case BC_OP_NCALL1:
            regs[in->a] = exec_native(p, in->b, regs[in->c], 0, 1, ok);
            pc++;
            break;
        case BC_OP_NCALL2:
            regs[in->a] = exec_native(p, in->b, regs[in->c], regs[(int)in->imm], 2, ok);
            pc++;
            break;
        case BC_OP_RET: {
            int64_t retv = regs[in->a];
            free(regs);
            return retv;
        }
        default:
            fprintf(stderr, "Unknown opcode %u in function '%s' at pc=%d\n", (unsigned)in->op, fn->name, pc);
            *ok = 0;
            break;
        }
    }
    if (*ok) {
        fprintf(stderr, "Function '%s' exited without RET\n", fn->name);
        *ok = 0;
    }
    free(regs);
    return 0;
}

static int run_bytecode(const char *bytecode_path) {
    bc_program_t p;
    int ok = 1;
    int64_t ret;
    if (!load_bc(bytecode_path, &p)) {
        return 1;
    }
    ret = exec_function(&p, p.entry_index, NULL, 0, &ok, 0);
    if (ok) {
        printf("program_return=%lld\n", (long long)ret);
    }
    free_bc_program(&p);
    return ok ? 0 : 2;
}

static void print_instruction_text(const bc_instr_t *in, int pc) {
    printf("    %03d: %-6s", pc, op_name(in->op));
    switch (in->op) {
    case BC_OP_CONST:
        printf(" r%d, %lld", in->a, (long long)in->imm);
        break;
    case BC_OP_SCONST:
        printf(" r%d, str[%lld]", in->a, (long long)in->imm);
        break;
    case BC_OP_MOV:
        printf(" r%d, r%d", in->a, in->b);
        break;
    case BC_OP_ADD:
    case BC_OP_SUB:
    case BC_OP_MUL:
    case BC_OP_DIV:
    case BC_OP_MOD:
    case BC_OP_CMPEQ:
    case BC_OP_CMPNE:
    case BC_OP_CMPLT:
    case BC_OP_CMPLE:
    case BC_OP_CMPGT:
    case BC_OP_CMPGE:
        printf(" r%d, r%d, r%d", in->a, in->b, in->c);
        break;
    case BC_OP_PRINT:
        printf(" r%d", in->a);
        break;
    case BC_OP_GOTO:
        printf(" %d", in->a);
        break;
    case BC_OP_BRNZ:
        printf(" r%d, %d", in->a, in->b);
        break;
    case BC_OP_CALL0:
        printf(" r%d, fn[%d]", in->a, in->b);
        break;
    case BC_OP_CALL1:
        printf(" r%d, fn[%d], r%d", in->a, in->b, in->c);
        break;
    case BC_OP_CALL2:
        printf(" r%d, fn[%d], r%d, r%lld", in->a, in->b, in->c, (long long)in->imm);
        break;
    case BC_OP_NCALL0:
        printf(" r%d, native[%d]", in->a, in->b);
        break;
    case BC_OP_NCALL1:
        printf(" r%d, native[%d], r%d", in->a, in->b, in->c);
        break;
    case BC_OP_NCALL2:
        printf(" r%d, native[%d], r%d, r%lld", in->a, in->b, in->c, (long long)in->imm);
        break;
    case BC_OP_RET:
        printf(" r%d", in->a);
        break;
    default:
        printf(" a=%d b=%d c=%d imm=%lld", in->a, in->b, in->c, (long long)in->imm);
        break;
    }
    printf("\n");
}

static int dump_bytecode_text(const char *bytecode_path) {
    bc_program_t p;
    int i;

    if (!load_bc(bytecode_path, &p)) {
        return 1;
    }

    printf("magic: M6BC\n");
    printf("version: 2\n");
    printf("program: %s\n", p.program_name);
    printf("entry: fn[%d]\n", p.entry_index);
    printf("strings: %d\n", p.strings_len);
    printf("functions: %d\n", p.funcs_len);

    for (i = 0; i < p.strings_len; ++i) {
        printf("str[%d]: len=%u\n", i, p.strings[i].len);
    }

    for (i = 0; i < p.funcs_len; ++i) {
        const bc_function_t *fn = &p.funcs[i];
        int j;

        printf("\n");
        printf("fn[%d] %s\n", i, fn->name);
        printf("  reg_count: %d\n", fn->reg_count);
        printf("  param_count: %d\n", fn->param_count);
        printf("  code_len: %d\n", fn->code_len);
        for (j = 0; j < fn->code_len; ++j) {
            print_instruction_text(&fn->code[j], j);
        }
    }

    free_bc_program(&p);
    return 0;
}

static int build_from_ir(const char *ir_path, const char *bc_path, const char *json_path) {
    ir_program_t ir;
    bc_program_t bc;
    int ok = 1;
    if (!parse_ir_file(ir_path, &ir)) {
        return 1;
    }
    if (!compile_ir_to_bc(&ir, &bc)) {
        free_ir_program(&ir);
        return 1;
    }
    if (!serialize_bc(&bc, bc_path)) {
        ok = 0;
    }
    if (ok && json_path != NULL && !dump_json(&bc, json_path)) {
        ok = 0;
    }
    if (ok) {
        printf("Built '%s' -> '%s' (%d functions)\n", ir_path, bc_path, bc.funcs_len);
    }
    free_bc_program(&bc);
    free_ir_program(&ir);
    return ok ? 0 : 1;
}

static int emit_raku_from_ir(const char *ir_path, const char *raku_path, const char *json_path) {
    ir_program_t ir;
    bc_program_t bc;
    int ok = 1;

    if (!parse_ir_file(ir_path, &ir)) {
        return 1;
    }
    if (!compile_ir_to_bc(&ir, &bc)) {
        free_ir_program(&ir);
        return 1;
    }
    if (!emit_raku_program(&bc, raku_path)) {
        ok = 0;
    }
    if (ok && json_path != NULL && !dump_json(&bc, json_path)) {
        ok = 0;
    }
    if (ok) {
        printf("Emitted '%s' -> '%s' (%d functions)\n", ir_path, raku_path, bc.funcs_len);
    }
    free_bc_program(&bc);
    free_ir_program(&ir);
    return ok ? 0 : 1;
}

static int emit_nqp_from_ir(const char *ir_path, const char *nqp_path, const char *json_path) {
    ir_program_t ir;
    bc_program_t bc;
    int ok = 1;

    if (!parse_ir_file(ir_path, &ir)) {
        return 1;
    }
    if (!compile_ir_to_bc(&ir, &bc)) {
        free_ir_program(&ir);
        return 1;
    }
    if (!emit_nqp_program(&bc, nqp_path)) {
        ok = 0;
    }
    if (ok && json_path != NULL && !dump_json(&bc, json_path)) {
        ok = 0;
    }
    if (ok) {
        printf("Emitted '%s' -> '%s' (%d functions)\n", ir_path, nqp_path, bc.funcs_len);
    }
    free_bc_program(&bc);
    free_ir_program(&ir);
    return ok ? 0 : 1;
}

static int ends_with(const char *text, const char *suffix) {
    size_t text_len;
    size_t suffix_len;
    if (text == NULL || suffix == NULL) {
        return 0;
    }
    text_len = strlen(text);
    suffix_len = strlen(suffix);
    if (suffix_len > text_len) {
        return 0;
    }
    return strcmp(text + text_len - suffix_len, suffix) == 0;
}

static void derive_lowered_ir_path(const char *bc_path, char *out_path, size_t out_path_size) {
    const char *dot = strrchr(bc_path, '.');
    if (dot == NULL) {
        snprintf(out_path, out_path_size, "%s.lowered.hlir", bc_path);
    } else {
        size_t prefix_len = (size_t)(dot - bc_path);
        if (prefix_len + strlen(".lowered.hlir") + 1u > out_path_size) {
            prefix_len = out_path_size - strlen(".lowered.hlir") - 1u;
        }
        memcpy(out_path, bc_path, prefix_len);
        strcpy(out_path + prefix_len, ".lowered.hlir");
    }
}

static int lower_source_command(const char *src_path, const char *hlir_path) {
    if (!lower_src_to_hlir(src_path, hlir_path)) {
        return 1;
    }
    printf("Lowered '%s' -> '%s'\n", src_path, hlir_path);
    return 0;
}

static int build_from_input(const char *input_path, const char *bc_path, const char *json_path) {
    char lowered_path[LINE_MAX_LEN];
    if (ends_with(input_path, ".src")) {
        derive_lowered_ir_path(bc_path, lowered_path, sizeof(lowered_path));
        if (!lower_src_to_hlir(input_path, lowered_path)) {
            return 1;
        }
        printf("Lowered '%s' -> '%s'\n", input_path, lowered_path);
        return build_from_ir(lowered_path, bc_path, json_path);
    }
    return build_from_ir(input_path, bc_path, json_path);
}

static int emit_raku_from_input(const char *input_path, const char *raku_path, const char *json_path) {
    char lowered_path[LINE_MAX_LEN];
    if (ends_with(input_path, ".src")) {
        derive_lowered_ir_path(raku_path, lowered_path, sizeof(lowered_path));
        if (!lower_src_to_hlir(input_path, lowered_path)) {
            return 1;
        }
        printf("Lowered '%s' -> '%s'\n", input_path, lowered_path);
        return emit_raku_from_ir(lowered_path, raku_path, json_path);
    }
    return emit_raku_from_ir(input_path, raku_path, json_path);
}

static int emit_nqp_from_input(const char *input_path, const char *nqp_path, const char *json_path) {
    char lowered_path[LINE_MAX_LEN];
    if (ends_with(input_path, ".src")) {
        derive_lowered_ir_path(nqp_path, lowered_path, sizeof(lowered_path));
        if (!lower_src_to_hlir(input_path, lowered_path)) {
            return 1;
        }
        printf("Lowered '%s' -> '%s'\n", input_path, lowered_path);
        return emit_nqp_from_ir(lowered_path, nqp_path, json_path);
    }
    return emit_nqp_from_ir(input_path, nqp_path, json_path);
}

static void print_usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s lower-src <input.src> <output.hlir>\n", prog);
    printf("  %s build <input.hlir|input.src> <output.m6bc> [--json <output.json>]\n", prog);
    printf("  %s emit-raku <input.hlir|input.src> <output.raku> [--json <output.json>]\n", prog);
    printf("  %s emit-nqp <input.hlir|input.src> <output.nqp> [--json <output.json>]\n", prog);
    printf("  %s run <input.m6bc>\n", prog);
    printf("  %s dump <input.m6bc>\n", prog);
    printf("  %s build-run <input.hlir|input.src> <output.m6bc> [--json <output.json>]\n", prog);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "lower-src") == 0) {
        if (argc < 4) {
            print_usage(argv[0]);
            return 1;
        }
        return lower_source_command(argv[2], argv[3]);
    }
    if (strcmp(argv[1], "build") == 0) {
        const char *json_path = NULL;
        if (argc < 4) {
            print_usage(argv[0]);
            return 1;
        }
        if (argc >= 6 && strcmp(argv[4], "--json") == 0) {
            json_path = argv[5];
        } else if (argc == 6 && strcmp(argv[4], "--json") != 0) {
            print_usage(argv[0]);
            return 1;
        }
        return build_from_input(argv[2], argv[3], json_path);
    }
    if (strcmp(argv[1], "emit-raku") == 0) {
        const char *json_path = NULL;
        if (argc < 4) {
            print_usage(argv[0]);
            return 1;
        }
        if (argc >= 6 && strcmp(argv[4], "--json") == 0) {
            json_path = argv[5];
        } else if (argc == 6 && strcmp(argv[4], "--json") != 0) {
            print_usage(argv[0]);
            return 1;
        }
        return emit_raku_from_input(argv[2], argv[3], json_path);
    }
    if (strcmp(argv[1], "emit-nqp") == 0) {
        const char *json_path = NULL;
        if (argc < 4) {
            print_usage(argv[0]);
            return 1;
        }
        if (argc >= 6 && strcmp(argv[4], "--json") == 0) {
            json_path = argv[5];
        } else if (argc == 6 && strcmp(argv[4], "--json") != 0) {
            print_usage(argv[0]);
            return 1;
        }
        return emit_nqp_from_input(argv[2], argv[3], json_path);
    }
    if (strcmp(argv[1], "run") == 0) {
        if (argc < 3) {
            print_usage(argv[0]);
            return 1;
        }
        return run_bytecode(argv[2]);
    }
    if (strcmp(argv[1], "dump") == 0) {
        if (argc < 3) {
            print_usage(argv[0]);
            return 1;
        }
        return dump_bytecode_text(argv[2]);
    }
    if (strcmp(argv[1], "build-run") == 0) {
        const char *json_path = NULL;
        int rc;
        if (argc < 4) {
            print_usage(argv[0]);
            return 1;
        }
        if (argc >= 6 && strcmp(argv[4], "--json") == 0) {
            json_path = argv[5];
        }
        rc = build_from_input(argv[2], argv[3], json_path);
        if (rc != 0) {
            return rc;
        }
        return run_bytecode(argv[3]);
    }

    print_usage(argv[0]);
    return 1;
}
