#ifndef SB_H_
#define SB_H_

#include <stdbool.h>
#include <stddef.h>

typedef struct {
     char *items;
     size_t count;
     size_t capacity;
} String_Builder;

#ifndef SBDEF
#define SBDEF
#endif // SBDEF

#define SB(cstr_lit) sb_from_parts((cstr_lit), sizeof(cstr_lit) - 1)

SBDEF String_Builder sb_from_parts(const char *data, size_t count);
SBDEF String_Builder sb_from_cstr(const char *cstr);
SBDEF String_Builder sb_null(void);
SBDEF bool sb_append_cstr(String_Builder *sb, const char *cstr);
SBDEF bool sb_append_char(String_Builder *sb, char c);
SBDEF bool sb_append_sb(String_Builder *dst, const String_Builder *src);
SBDEF bool sb_replace_cstr(String_Builder *sb, size_t pos, const char *cstr);
SBDEF bool sb_replace_char(String_Builder *sb, size_t pos, char c);
SBDEF bool sb_replace_sb(String_Builder *dst, size_t pos, const String_Builder *src);
SBDEF bool sb_eq_cstr(const String_Builder *sb, const char *cstr);
SBDEF bool sb_eq_cstr_ignorecase(const String_Builder *sb, const char *cstr);
SBDEF bool sb_eq_sb(const String_Builder *a, const String_Builder *b);
SBDEF bool sb_eq_sb_ignorecase(const String_Builder *a, const String_Builder *b);
SBDEF void sb_reserve(String_Builder *sb, size_t new_cap);
SBDEF void sb_free(String_Builder *sb);

#endif // SB_H_

#ifdef SB_IMPLEMENTATION

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef SB_REALLOC
#define SB_REALLOC realloc
#endif // SB_REALLOC

#ifndef SB_FREE
#define SB_FREE free
#endif // SB_FREE

#define SB_ASSERT(expr, message) do {if (!(expr)) {SB_PANIC(message);}} while (0)
#define SB_PANIC(message) do {fprintf(stderr, "sb.h: %s\n", message); abort();} while (0)

#ifndef SB_DA_INIT_CAP
#define SB_DA_INIT_CAP 128
#endif // SB_DA_INIT_CAP

#define sb_da_reserve(da, new_cap)                                      \
     do {                                                               \
          if ((da)->capacity < (new_cap)) {                             \
               if ((da)->capacity == 0) (da)->capacity = SB_DA_INIT_CAP; \
               while ((da)->capacity < (new_cap)) {                     \
                    (da)->capacity *= 2;                                \
               }                                                        \
               (da)->items = SB_REALLOC((da)->items, (da)->capacity * sizeof(*(da)->items)); \
               SB_ASSERT((da)->items != NULL, "unable to allocate memory"); \
          }                                                             \
     } while (0)

#define sb_da_free(da)                                          \
     do {                                                       \
          SB_FREE((da)->items);                                 \
          (da)->items = NULL;                                   \
          (da)->count = 0;                                      \
          (da)->capacity = 0;                                   \
     } while (0)

#define sb_da_append(da, item)                  \
     do {                                       \
          sb_da_reserve((da), (da)->count + 1); \
          (da)->items[(da)->count++] = (item);  \
     } while (0)

#define sb_da_append_many(da, new_items, new_count)                     \
     do {                                                               \
          sb_da_reserve((da), (da)->count + (new_count));               \
          memcpy((da)->items + (da)->count, (new_items), (new_count) * sizeof(*(da)->items)); \
          (da)->count += (new_count);                                   \
     } while (0)

#define sb_return_defer(value) do {result = (value); goto defer;} while (0)

SBDEF String_Builder sb_from_parts(const char *data, size_t count)
{
     String_Builder sb = {0};

     if (count != 0) {
          sb_da_reserve(&sb, count + 1);
          sb_da_append_many(&sb, data, count);
          sb.items[sb.count] = '\0';
     }

     return sb;
}

SBDEF String_Builder sb_from_cstr(const char *cstr)
{
     if (cstr != NULL) return sb_from_parts(cstr, strlen(cstr));
     else return sb_null();
}

SBDEF String_Builder sb_null(void)
{
     return (String_Builder){0};
}

SBDEF bool sb_append_cstr(String_Builder *sb, const char *cstr)
{
     if (sb == NULL || cstr == NULL) return false;

     size_t cstr_count = strlen(cstr);

     if (cstr_count > 0) {
          sb_da_reserve(sb, sb->count + cstr_count + 1);
          sb_da_append_many(sb, cstr, cstr_count);
          sb->items[sb->count] = '\0';
     }

     return true;
}

SBDEF bool sb_append_char(String_Builder *sb, char c)
{
     if (sb == NULL) return false;

     sb_da_reserve(sb, sb->count + 2);
     sb_da_append(sb, c);
     sb->items[sb->count] = '\0';

     return true;
}

SBDEF bool sb_append_sb(String_Builder *dst, const String_Builder *src)
{
     if (src == NULL) return false;

     if (src->count > 0) {
          sb_da_reserve(dst, dst->count + src->count + 1);
          sb_da_append_many(dst, src->items, src->count);
          dst->items[dst->count] = '\0';
     }

     return true;
}

SBDEF bool sb_replace_cstr(String_Builder *sb, size_t pos, const char *cstr)
{

     if (sb == NULL || cstr == NULL) return false;
     size_t cstr_count = strlen(cstr);

     if (cstr_count > 0) {
          sb_da_reserve(sb, pos + cstr_count + 1);
          memcpy(sb->items + pos, cstr, cstr_count);
          if (pos + cstr_count > sb->count) {
               sb->count = pos + cstr_count;
               sb->items[sb->count] = '\0';
          }
     }

     return true;
}

SBDEF bool sb_replace_char(String_Builder *sb, size_t pos, char c)
{
     if (sb == NULL) return false;

     sb_da_reserve(sb, pos + 2);
     sb->items[pos] = c;

     if (pos + 1 > sb->count) {
          sb->count = pos + 1;
          sb->items[sb->count] = '\0';
     }

     return true;
}

SBDEF bool sb_replace_sb(String_Builder *dst, size_t pos, const String_Builder *src)
{
     if (dst == NULL || src == NULL) return false;

     if (src->count > 0) {
          sb_da_reserve(dst, pos + src->count + 1);
          memcpy(dst->items + pos, src->items, src->count);
          if (pos + src->count > dst->count) {
               dst->count = pos + src->count;
               dst->items[dst->count] = '\0';
          }
     }

     return true;
}

SBDEF bool sb_eq_cstr(const String_Builder *sb, const char *cstr)
{
     if (sb == NULL && cstr == NULL) return true;
     else if (sb == NULL || cstr == NULL) return false;

     size_t cstr_count = strlen(cstr);
     if (sb->count != cstr_count) return false;

     return memcmp(sb->items, cstr, cstr_count) == 0;
}

SBDEF bool sb_eq_cstr_ignorecase(const String_Builder *sb, const char *cstr)
{
     if (sb == NULL && cstr == NULL) return true;
     else if (sb == NULL || cstr == NULL) return false;

     size_t cstr_count = strlen(cstr);
     if (sb->count != cstr_count) return false;

     for (size_t i = 0; i < cstr_count; i++) {
          if (tolower((unsigned char)sb->items[i]) != tolower((unsigned char)cstr[i])) {
               return false;
          }
     }

     return true;
}

SBDEF bool sb_eq_sb(const String_Builder *a, const String_Builder *b)
{
     if (a == NULL && b == NULL) return true;
     else if (a == NULL || b == NULL) return false;
     if (a->count != b->count) return false;

     return memcmp(a->items, b->items, a->count) == 0;
}

SBDEF bool sb_eq_sb_ignorecase(const String_Builder *a, const String_Builder *b)
{
     if (a == NULL && b == NULL) return true;
     else if (a == NULL || b == NULL) return false;
     if (a->count != b->count) return false;

     for (size_t i = 0; i < a->count; i++) {
          if (tolower((unsigned char)a->items[i]) != tolower((unsigned char)b->items[i])) {
               return false;
          }
     }

     return true;
}

SBDEF void sb_reserve(String_Builder *sb, size_t new_cap)
{
     sb_da_reserve(sb, new_cap);
}

SBDEF void sb_free(String_Builder *sb)
{
     sb_da_free(sb);
}

#endif // SB_IMPLEMENTATION
