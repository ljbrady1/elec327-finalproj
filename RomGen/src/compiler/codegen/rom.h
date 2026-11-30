#ifndef _ROM_H
#define _ROM_H

#include "ast.h"
#include "semantics.h"
#include "stringbuf.h"

#define ROM_VERSION_MAJOR 1
#define ROM_VERSION_MINOR 0

#define ROM_GLOBAL_OFFSET 0x1000

typedef struct rom_header_t {
    u8 magic[4];
    u16 version_major;
    u16 version_minor;
    u32 flags;
    u32 entry_point;
    u32 section_count;
    u32 section_table_off;
    u32 rom_size;
    u32 checksum;
    u8 reserved[32];
} rom_header_t;

typedef enum rom_section_entry_type {
    SECTION_TYPE_CODE = 1,
    SECTION_TYPE_CONST,
    SECTION_TYPE_SYMBOL,
    SECTION_TYPE_DEBUG,
    SECTION_TYPE_DATA = 5,
} rom_section_entry_type;

typedef struct rom_section_entry_t {
    u32 type;
    u32 flags;
    u32 file_offset;
    u32 file_size;
    u32 mem_address;
    u32 mem_size;
    u8 reserved[8];
} rom_section_entry_t;

typedef struct rom_code_section_fields {
    u32 instruction_count;
    u32 code_flags;
    u8 reserved[8];
} rom_code_section_fields;

typedef enum opcode {
    OPCODE_PUSH_CONST,
    OPCODE_POP,
    OPCODE_DUP,
    OPCODE_SWAP,
    OPCODE_ROT3, // (a,b,c) -> (c,a,b)

    OPCODE_LOAD_LOCAL,
    OPCODE_STORE_LOCAL,

    OPCODE_LOAD_GLOBAL,
    OPCODE_STORE_GLOBAL,

    OPCODE_LOAD_INDIRECT,
    OPCODE_STORE_INDIRECT,
    OPCODE_FIELD_OFFSET,

    OPCODE_ADD,
    OPCODE_SUB,
    OPCODE_MUL,
    OPCODE_DIV,
    OPCODE_MOD,

    OPCODE_AND,
    OPCODE_OR,
    OPCODE_XOR,
    OPCODE_SHL,
    OPCODE_SHR,

    OPCODE_NEG,
    OPCODE_NOT,
    OPCODE_LOGIC_NOT,

    OPCODE_EQ,
    OPCODE_NEQ,
    OPCODE_LT,
    OPCODE_LTE,
    OPCODE_GT,
    OPCODE_GTE,

    OPCODE_JMP,
    OPCODE_JMP_IF,
    OPCODE_JMP_IF_NOT,

    OPCODE_CALL,
    OPCODE_RET,

    OPCODE_HALT,
    OPCODE_SYSCALL,

    OPCODE_COUNT,
} opcode;

typedef enum rom_symbol_entry_kind {
    SYMBOL_ENTRY_FUNCTION = 1,
    SYMBOL_ENTRY_GLOBAL,
    SYMBOL_ENTRY_LABEL,
} rom_symbol_entry_kind;

typedef struct rom_symbol_entry_t {
    slice_t name;
    u32 address;
    u8 kind;
} rom_symbol_entry_t;

typedef struct rom_variable_t {
    u32 size;
    u32 location; // slot index for locals, absolute address for globals
    bool isGlobal;
    slice_t name;
    type_t *varType;
} rom_variable_t;

typedef struct rom_scope_t {
    hash_table_t *variables;
    struct rom_scope_t *parent;
} rom_scope_t;

typedef struct loop_ctx_t {
    u32 *breakPatches;
    u32 *continuePatches;
} loop_ctx_t;

typedef struct rom_context_t {
    rom_scope_t *scope;

    rom_symbol_entry_t *symbols;
    hash_table_t *symbolTable;

    u32 currentAddress;
    u32 frameSlot;
    u32 currentGlobal;

    u8 *code;

    loop_ctx_t *loopStack;

    u8 *stringData;
    u32 *stringRefs;
    u32 *stringOffsets;

    u32 nextSyscallId;

    ast_node_t *ast;
} rom_context_t;

u32 GetTypeSize(type_t *type);
u8 *CodegenRom(ast_node_t *ast, u32 *outSize);

#endif