#ifndef plist_parser_h
#define plist_parser_h

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdarg.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>

#define PLIST_OBJECT_TYPE_UNKNOWN ((uint8_t)(0xff))
#define PLIST_OBJECT_TYPE_ARRAY ((uint8_t)(0))
#define PLIST_OBJECT_TYPE_DICT ((uint8_t)(1))
#define PLIST_OBJECT_TYPE_UTF8_STRING ((uint8_t)(2))
#define PLIST_OBJECT_TYPE_UTF16_STRING ((uint8_t)(3))
#define PLIST_OBJECT_TYPE_NUMBER ((uint8_t)(4))
#define PLIST_OBJECT_TYPE_FLOAT ((uint8_t)(5))
#define PLIST_OBJECT_TYPE_BOOL ((uint8_t)(6))
#define PLIST_OBJECT_TYPE_DATA ((uint8_t)(7))

typedef uint8_t plist_object_type_t;

typedef enum {
    PLIST_TYPE_UNKNOWN = -1,
    PLIST_TYPE_OPENSTEP,
    PLIST_TYPE_XML,
    PLIST_TYPE_BINARY
} plist_type_t;

typedef struct {
    char *data;
    uint32_t size;
    plist_type_t type;
    bool mapped;
    struct {
        char *root_start;
        uint32_t root_size;
    } xml;
    struct {
        uint64_t *offset_table;
        uint8_t reference;
    } binary;
    struct {
        uint32_t index;
    } openstep;
} plist_ctx_t;

typedef struct {
    uint32_t type:8;
    uint32_t ref_count:16;
    uint32_t __padding:8;
} plist_object_hdr_t;
 
typedef struct __plist_object {
    plist_object_hdr_t hdr;
    union {
        struct {
            uint16_t count;
            uint16_t storage;
            struct __plist_object **items;
        } array;

        struct {
            uint16_t count;
            uint16_t storage;
            char **keys;
            struct __plist_object **values;
        } dict;

        struct {
            char *data;
            uint32_t size;
        } string;

        struct {
            union {
                uint64_t u64;
                uint32_t u32;
                uint16_t u16;
                uint8_t u8;
                int64_t i64;
                int32_t i32;
                int16_t i16;
                int8_t i8;
            } value;
        } number;

        struct {
            union {
                double f64;
                float f32;
            } value;
        } floating;

        struct {
            bool value;
        } boolean;

        struct {
            uint8_t *bytes;
            uint32_t size;
        } data;
    };
} plist_object_t;

#define plist_object_is_dict(object) (object != NULL && object->hdr.type == PLIST_OBJECT_TYPE_DICT)
#define plist_object_is_array(object) (object != NULL && object->hdr.type == PLIST_OBJECT_TYPE_ARRAY)
#define plist_object_is_string(object) (object != NULL && (object->hdr.type == PLIST_OBJECT_TYPE_UTF8_STRING || object->hdr.type == PLIST_OBJECT_TYPE_UTF16_STRING))
#define plist_object_is_number(object) (object != NULL && object->hdr.type == PLIST_OBJECT_TYPE_NUMBER)
#define plist_object_is_float(object) (object != NULL && object->hdr.type == PLIST_OBJECT_TYPE_FLOAT)
#define plist_object_is_bool(object) (object != NULL && object->hdr.type == PLIST_OBJECT_TYPE_BOOL)
#define plist_object_is_data(object) (object != NULL && object->hdr.type == PLIST_OBJECT_TYPE_DATA)

plist_object_t *plist_open(const char *path, void *data, uint32_t size);
void plist_close(plist_object_t *plist);
plist_object_t *plist_array_get(plist_object_t *array, uint16_t idx);
plist_object_t *plist_dict_get(plist_object_t *dict, char *key);
plist_object_t *plist_dict_contains(plist_object_t *dict, char *key);
char *plist_get_string(plist_object_t *object);
char *plist_copy_string(plist_object_t *object);
bool plist_dict_contains_key(plist_object_t *dict, char *key);

#endif /* plist_parser_h */
