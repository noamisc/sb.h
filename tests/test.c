#define CEST_IMPLEMENTATION
#include "./cest.h"

#define SB_IMPLEMENTATION
#include "../sb.h"

void test_SB(void)
{
     // Basic
     {
          String_Builder sb = SB("hello");
          EXPECT_EQ(cstr, sb.items, "hello");
          EXPECT_EQ(size_t, sb.count, 5);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     {
          String_Builder sb = SB("hello ""world");
          EXPECT_EQ(cstr, sb.items, "hello world");
          EXPECT_EQ(size_t, sb.count, 11);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Grow
     {
          String_Builder sb = SB("bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb");
          EXPECT_EQ(cstr, sb.items, "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb");
          EXPECT_EQ(size_t, sb.count, SB_DA_INIT_CAP + 1);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP * 2);
     }

     // Empty
     {
          String_Builder sb = SB("");
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }
}

void test_sb_from_cstr(void)
{
     // Basic
     {
          String_Builder sb = sb_from_cstr("hello");
          EXPECT_EQ(cstr, sb.items, "hello");
          EXPECT_EQ(size_t, sb.count, 5);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Grow
     {
          String_Builder sb = sb_from_cstr("bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb");
          EXPECT_EQ(cstr, sb.items, "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb");
          EXPECT_EQ(size_t, sb.count, SB_DA_INIT_CAP + 1);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP * 2);
     }

     // Empty
     {
          String_Builder sb = sb_from_cstr("");
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }

     // NULL
     {
          String_Builder sb = sb_from_cstr(NULL);
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }
}

void test_sb_null(void)
{
     String_Builder sb = sb_null();
     EXPECT_TRUE(sb.items == NULL);
     EXPECT_EQ(size_t, sb.count, 0);
     EXPECT_EQ(size_t, sb.capacity, 0);
}

void test_sb_append_cstr(void)
{
     // Basic
     {
          String_Builder sb = SB("hello ");
          EXPECT_TRUE(sb_append_cstr(&sb, "world"));
          EXPECT_EQ(cstr, sb.items, "hello world");
          EXPECT_EQ(size_t, sb.count, 11);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Multiple append
     {
          String_Builder sb = {0};
          EXPECT_TRUE(sb_append_cstr(&sb, "hello "));
          EXPECT_EQ(cstr, sb.items, "hello ");
          EXPECT_EQ(size_t, sb.count, 6);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);

          EXPECT_TRUE(sb_append_cstr(&sb, "world"));
          EXPECT_EQ(cstr, sb.items, "hello world");
          EXPECT_EQ(size_t, sb.count, 11);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Grow
     {
          String_Builder sb = SB("bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb");
          EXPECT_TRUE(sb_append_cstr(&sb, "b"));
          EXPECT_EQ(size_t, sb.count, SB_DA_INIT_CAP + 1);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP * 2);
     }

     // Append empty
     {
          String_Builder sb = {0};
          EXPECT_TRUE(sb_append_cstr(&sb, ""));
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }

     // Append from NULL
     {
          String_Builder sb = {0};
          EXPECT_FALSE(sb_append_cstr(&sb, NULL));
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }

     // Append to NULL
     {
          String_Builder *sb = NULL;
          EXPECT_FALSE(sb_append_cstr(sb, "hello"));
     }
}

void test_sb_append_char(void)
{

     // Basic
     {
          String_Builder sb = {0};
          EXPECT_TRUE(sb_append_char(&sb, 'h'));
          EXPECT_EQ(cstr, sb.items, "h");
          EXPECT_EQ(size_t, sb.count, 1);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Multiple append
     {
          String_Builder sb = {0};
          EXPECT_TRUE(sb_append_char(&sb, 'h'));
          EXPECT_TRUE(sb_append_char(&sb, 'e'));
          EXPECT_TRUE(sb_append_char(&sb, 'l'));
          EXPECT_TRUE(sb_append_char(&sb, 'l'));
          EXPECT_TRUE(sb_append_char(&sb, 'o'));
          EXPECT_EQ(cstr, sb.items, "hello");
          EXPECT_EQ(size_t, sb.count, 5);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Append null terminator
     {
          String_Builder sb = {0};
          EXPECT_TRUE(sb_append_char(&sb, '\0'));
          EXPECT_EQ(size_t, sb.count, 1);
          EXPECT_EQ(cstr, sb.items, "\0");
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);

          EXPECT_TRUE(sb_append_char(&sb, '\0'));
          EXPECT_EQ(cstr, sb.items, "\0\0");
          EXPECT_EQ(size_t, sb.count, 2);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Append to NULL
     {
          String_Builder *sb = NULL;
          EXPECT_FALSE(sb_append_char(sb, 'h'));
     }
}

void test_sb_append_sb(void)
{
     // Basic
     {
          String_Builder hello = SB("hello ");
          String_Builder world = SB("world");
          EXPECT_TRUE(sb_append_sb(&hello, &world));

          EXPECT_EQ(cstr, hello.items, "hello world");
          EXPECT_EQ(size_t, hello.count, 11);
          EXPECT_EQ(size_t, hello.capacity, SB_DA_INIT_CAP);

          EXPECT_EQ(cstr, world.items, "world");
          EXPECT_EQ(size_t, world.count, 5);
          EXPECT_EQ(size_t, world.capacity, SB_DA_INIT_CAP);
     }

     // Multiple append
     {
          String_Builder buffer = {0};
          String_Builder source = SB("hello");
          EXPECT_TRUE(sb_append_sb(&buffer, &source));
          EXPECT_EQ(cstr, buffer.items, "hello");
          EXPECT_EQ(size_t, buffer.count, 5);
          EXPECT_EQ(size_t, buffer.capacity, SB_DA_INIT_CAP);

          source = SB(" ");
          EXPECT_TRUE(sb_append_sb(&buffer, &source));
          EXPECT_EQ(cstr, buffer.items, "hello ");
          EXPECT_EQ(size_t, buffer.count, 6);
          EXPECT_EQ(size_t, buffer.capacity, SB_DA_INIT_CAP);

          source = SB("world");
          EXPECT_TRUE(sb_append_sb(&buffer, &source));
          EXPECT_EQ(cstr, buffer.items, "hello world");
          EXPECT_EQ(size_t, buffer.count, 11);
          EXPECT_EQ(size_t, buffer.capacity, SB_DA_INIT_CAP);
     }

     // Append to empty
     {
          String_Builder buffer = SB("");
          String_Builder source = SB("hello");
          EXPECT_TRUE(sb_append_sb(&buffer, &source));
          EXPECT_EQ(cstr, buffer.items, "hello");
          EXPECT_EQ(size_t, buffer.count, 5);
          EXPECT_EQ(size_t, buffer.capacity, SB_DA_INIT_CAP);
     }

     // Empty append with empty
     {
          String_Builder buffer = SB("");
          String_Builder source = SB("");
          EXPECT_TRUE(sb_append_sb(&buffer, &source));
          EXPECT_TRUE(buffer.items == NULL);
          EXPECT_EQ(size_t, buffer.count, 0);
          EXPECT_EQ(size_t, buffer.capacity, 0);
     }

     // Empty append with String_Builder
     {
          String_Builder buffer = SB("");
          String_Builder source = SB("hello");
          sb_append_sb(&buffer, &source);
          EXPECT_EQ(cstr, buffer.items, "hello");
          EXPECT_EQ(size_t, buffer.count, 5);
          EXPECT_EQ(size_t, buffer.capacity, SB_DA_INIT_CAP);
     }

     // Empty append with NULL pointer
     {
          String_Builder buffer = SB("");
          String_Builder *source = NULL;
          EXPECT_FALSE(sb_append_sb(&buffer, source));
          EXPECT_TRUE(buffer.items == NULL);
          EXPECT_EQ(size_t, buffer.count, 0);
          EXPECT_EQ(size_t, buffer.capacity, 0);
     }

     // Empty append with empty
     {
          String_Builder buffer = SB("");
          String_Builder source = SB("");
          sb_append_sb(&buffer, &source);
          EXPECT_TRUE(buffer.items == NULL);
          EXPECT_EQ(size_t, buffer.count, 0);
          EXPECT_EQ(size_t, buffer.capacity, 0);
     }

     // Append to NULL
     {
          String_Builder *buffer = NULL;
          String_Builder source = SB("hello");
          EXPECT_FALSE(sb_append_sb(buffer, &source));
     }
}

void test_sb_replace_cstr(void)
{
     // Basic
     {
          String_Builder sb = SB("hello hello");
          EXPECT_TRUE(sb_replace_cstr(&sb, 6, "world"));
          EXPECT_EQ(cstr, sb.items, "hello world");
          EXPECT_EQ(size_t, sb.count, 11);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     {
          String_Builder sb = SB("hello ");
          EXPECT_TRUE(sb_replace_cstr(&sb, 6, "world"));
          EXPECT_EQ(cstr, sb.items, "hello world");
          EXPECT_EQ(size_t, sb.count, 11);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Replace String_Builder with empty
     {
          String_Builder sb = SB("hello");
          EXPECT_TRUE(sb_replace_cstr(&sb, 0, ""));
          EXPECT_EQ(cstr, sb.items, "hello");
          EXPECT_EQ(size_t, sb.count, 5);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Replace empty with String_Builder
     {
          String_Builder sb = SB("");
          EXPECT_TRUE(sb_replace_cstr(&sb, 0, "hello"));
          EXPECT_EQ(cstr, sb.items, "hello");
          EXPECT_EQ(size_t, sb.count, 5);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Replace empty with empty
     {
          String_Builder sb = SB("");
          EXPECT_TRUE(sb_replace_cstr(&sb, 0, ""));
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }

     // Replace String_Builder with NULL
     {
          String_Builder sb = SB("hello");
          EXPECT_FALSE(sb_replace_cstr(&sb, 0, NULL));
          EXPECT_EQ(cstr, sb.items, "hello");
          EXPECT_EQ(size_t, sb.count, 5);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Replace NULL with String_Builder
     {
          String_Builder *sb = NULL;
          EXPECT_FALSE(sb_replace_cstr(sb, 0, "hello"));
     }

     // Replace NULL with NULL
     {
          String_Builder *sb = NULL;
          EXPECT_FALSE(sb_replace_cstr(sb, 0, NULL));
     }
}

void test_sb_replace_char(void)
{
     // Basic
     {
          String_Builder sb = SB("jello");
          sb_replace_char(&sb, 0, 'h');
          EXPECT_EQ(cstr, sb.items, "hello");
          EXPECT_EQ(size_t, sb.count, 5);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Multiple replace
     {
          String_Builder sb = SB("hello hello");
          sb_replace_char(&sb, 6, 'w');
          sb_replace_char(&sb, 7, 'o');
          sb_replace_char(&sb, 8, 'r');
          sb_replace_char(&sb, 9, 'l');
          sb_replace_char(&sb, 10, 'd');
          EXPECT_EQ(cstr, sb.items, "hello world");
          EXPECT_EQ(size_t, sb.count, 11);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Replace to NULL
     {
          EXPECT_FALSE(sb_replace_char(NULL, 0, 'h'));
     }
}

void test_sb_replace_sb(void)
{
     // Basic
     {
          String_Builder dst = SB("xxllo");
          String_Builder src = SB("he");
          EXPECT_TRUE(sb_replace_sb(&dst, 0, &src));
          EXPECT_EQ(cstr, dst.items, "hello");
          EXPECT_EQ(size_t, dst.count, 5);
          EXPECT_EQ(size_t, dst.capacity, SB_DA_INIT_CAP);
     }

     {
          String_Builder dst = SB("hello ");
          String_Builder src = SB("world");
          EXPECT_TRUE(sb_replace_sb(&dst, 6, &src));
          EXPECT_EQ(cstr, dst.items, "hello world");
          EXPECT_EQ(size_t, dst.count, 11);
          EXPECT_EQ(size_t, dst.capacity, SB_DA_INIT_CAP);
     }

     // Replace String_Builder with empty
     {
          String_Builder dst = SB("hello");
          String_Builder src = SB("");
          EXPECT_TRUE(sb_replace_sb(&dst, 0, &src));
          EXPECT_EQ(cstr, dst.items, "hello");
          EXPECT_EQ(size_t, dst.count, 5);
          EXPECT_EQ(size_t, dst.capacity, SB_DA_INIT_CAP);
     }

     // Replace empty with String_Builder
     {
          String_Builder dst = SB("");
          String_Builder src = SB("hello");
          EXPECT_TRUE(sb_replace_sb(&dst, 0, &src));
          EXPECT_EQ(cstr, dst.items, "hello");
          EXPECT_EQ(size_t, dst.count, 5);
          EXPECT_EQ(size_t, dst.capacity, SB_DA_INIT_CAP);
     }

     // Replace String_Builder with NULL
     {
          String_Builder dst = SB("hello");
          String_Builder *src = NULL;
          EXPECT_FALSE(sb_replace_sb(&dst, 0, src));
          EXPECT_EQ(cstr, dst.items, "hello");
          EXPECT_EQ(size_t, dst.count, 5);
          EXPECT_EQ(size_t, dst.capacity, SB_DA_INIT_CAP);
     }

     // Replace NULL with String_Builder
     {
          String_Builder *dst = NULL;
          String_Builder src = SB("hello");
          EXPECT_FALSE(sb_replace_sb(dst, 0, &src));
     }
}

void test_sb_eq_cstr(void)
{
     // Basic
     {
          String_Builder sb = SB("hello");
          EXPECT_TRUE(sb_eq_cstr(&sb, "hello"));
          EXPECT_FALSE(sb_eq_cstr(&sb, "world"));
          EXPECT_FALSE(sb_eq_cstr(&sb, "hello    "));
          EXPECT_FALSE(sb_eq_cstr(&sb, "    hello"));
     }

     // Empty
     {
          String_Builder sb = SB("");
          EXPECT_TRUE(sb_eq_cstr(&sb, ""));
          EXPECT_TRUE(sb_eq_cstr(&sb, "\0"));
          EXPECT_FALSE(sb_eq_cstr(&sb, "hello"));
     }

     // NULL
     {
          String_Builder *sb = NULL;
          EXPECT_TRUE(sb_eq_cstr(sb, NULL));
          EXPECT_FALSE(sb_eq_cstr(sb, ""));
          EXPECT_FALSE(sb_eq_cstr(sb, "hello"));
     }

     {
          String_Builder sb = SB("hello");
          EXPECT_FALSE(sb_eq_cstr(&sb, NULL));
          EXPECT_TRUE(sb_eq_cstr(&sb, "hello"));
     }
}

void test_sb_eq_cstr_ignorecase(void)
{
     // Basic
     {
          String_Builder sb = SB("hello");
          EXPECT_TRUE(sb_eq_cstr_ignorecase(&sb, "HELLO"));
          EXPECT_FALSE(sb_eq_cstr_ignorecase(&sb, "WORLD"));
          EXPECT_FALSE(sb_eq_cstr_ignorecase(&sb, "HELLO    "));
          EXPECT_FALSE(sb_eq_cstr_ignorecase(&sb, "    HELLO"));
     }

     // Empty
     {
          String_Builder sb = SB("");
          EXPECT_TRUE(sb_eq_cstr_ignorecase(&sb, ""));
          EXPECT_TRUE(sb_eq_cstr_ignorecase(&sb, "\0"));
          EXPECT_FALSE(sb_eq_cstr_ignorecase(&sb, "hello"));
     }

     // NULL
     {
          String_Builder *sb = NULL;
          EXPECT_TRUE(sb_eq_cstr_ignorecase(sb, NULL));
     }

     {
          String_Builder sb = SB("hello");
          EXPECT_FALSE(sb_eq_cstr_ignorecase(&sb, NULL));
     }

     {
          EXPECT_FALSE(sb_eq_cstr_ignorecase(NULL, "hello"));
     }
}

void test_sb_eq_sb(void)
{
     // Basic
     {
          String_Builder a = SB("hello");
          String_Builder b = SB("hello");
          EXPECT_TRUE(sb_eq_sb(&a, &b));

          b = SB("world");
          EXPECT_FALSE(sb_eq_sb(&a, &b));

          b = SB("hello    ");
          EXPECT_FALSE(sb_eq_sb(&a, &b));

          b = SB("    hello");
          EXPECT_FALSE(sb_eq_sb(&a, &b));
     }

     // Empty
     {
          String_Builder a = SB("");
          String_Builder b = SB("");

          EXPECT_TRUE(sb_eq_sb(&a, &b));

          b = SB("\0");
          EXPECT_FALSE(sb_eq_sb(&a, &b));

          b = SB("hello");
          EXPECT_FALSE(sb_eq_sb(&a, &b));
     }

     // NULL
     {
          String_Builder *a = NULL;
          String_Builder *b = NULL;
          EXPECT_TRUE(sb_eq_sb(a, b));
     }

     {
          String_Builder a = SB("hello");
          String_Builder *b = NULL;
          EXPECT_FALSE(sb_eq_sb(&a, b));
     }

     {
          String_Builder *a = NULL;
          String_Builder b = SB("hello");
          EXPECT_FALSE(sb_eq_sb(a, &b));
     }
}

void test_sb_eq_sb_ignorecase(void)
{
     // Basic
     {
          String_Builder a = SB("hello");
          String_Builder b = SB("HELLO");
          EXPECT_TRUE(sb_eq_sb_ignorecase(&a, &b));

          b = SB("WORLD");
          EXPECT_FALSE(sb_eq_sb_ignorecase(&a, &b));

          b = SB("HELLO    ");
          EXPECT_FALSE(sb_eq_sb_ignorecase(&a, &b));

          b = SB("    HELLO");
          EXPECT_FALSE(sb_eq_sb_ignorecase(&a, &b));
     }

     // Empty
     {
          String_Builder a = SB("");
          String_Builder b = SB("");

          EXPECT_TRUE(sb_eq_sb_ignorecase(&a, &b));

          b = SB("\0");
          EXPECT_FALSE(sb_eq_sb_ignorecase(&a, &b));

          b = SB("hello");
          EXPECT_FALSE(sb_eq_sb_ignorecase(&a, &b));
     }

     // NULL
     {
          String_Builder *a = NULL;
          String_Builder *b = NULL;
          EXPECT_TRUE(sb_eq_sb_ignorecase(a, b));
     }

     {
          String_Builder a = SB("hello");
          String_Builder *b = NULL;
          EXPECT_FALSE(sb_eq_sb_ignorecase(&a, b));
     }

     {
          String_Builder *a = NULL;
          String_Builder b = SB("hello");
          EXPECT_FALSE(sb_eq_sb_ignorecase(a, &b));
     }
}

void test_sb_reserve(void)
{
     // Basic
     {
          String_Builder sb = {0};
          sb_reserve(&sb, 1);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Grow
     {
          String_Builder sb = {0};
          sb_reserve(&sb, SB_DA_INIT_CAP + 1);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP * 2);
     }

     // String_Builder never shrink
     {
          String_Builder sb = {0};
          sb_reserve(&sb, SB_DA_INIT_CAP);
          sb_reserve(&sb, 1);
          EXPECT_EQ(size_t, sb.capacity, SB_DA_INIT_CAP);
     }

     // Zero
     {
          String_Builder sb = {0};
          sb_reserve(&sb, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }
}

void test_sb_free(void)
{
     // Basic
     {
          String_Builder sb = SB("hello");
          sb_free(&sb);

          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }

     // Double free
     {
          String_Builder sb = SB("hello");
          sb_free(&sb);
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);

          sb_free(&sb);
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }

     // Freeing empty String_Builder
     {
          String_Builder sb = {0};
          sb_free(&sb);
          EXPECT_TRUE(sb.items == NULL);
          EXPECT_EQ(size_t, sb.count, 0);
          EXPECT_EQ(size_t, sb.capacity, 0);
     }
}

#define TEST_FUNC_LIST                          \
     X(test_SB)                                 \
     X(test_sb_from_cstr)                       \
     X(test_sb_null)                            \
     X(test_sb_append_cstr)                     \
     X(test_sb_append_char)                     \
     X(test_sb_replace_cstr)                    \
     X(test_sb_replace_char)                    \
     X(test_sb_replace_sb)                      \
     X(test_sb_eq_cstr)                         \
     X(test_sb_eq_cstr_ignorecase)              \
     X(test_sb_eq_sb)                           \
     X(test_sb_eq_sb_ignorecase)                \
     X(test_sb_reserve)                         \
     X(test_sb_free)

#define TEST_RUN test_run
void test_run(void)
{
     #define X(fn) fn();
     TEST_FUNC_LIST
     #undef X
}

int main(void)
{
     TEST_BEGIN();
     TEST_RUN();
     return TEST_END();
}
