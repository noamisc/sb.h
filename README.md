# sb.h
Simple string_builder implementation in C

## Example
```c
#include <stdio.h>

#define SB_IMPLEMENTATION
#include "path/to/sb.h"

int main(void)
{
    String_Builder sb = {0};
    sb_append_cstr(&sb, "hello");
    printf("%s\n", sb.items);
    return 0;
}
```
