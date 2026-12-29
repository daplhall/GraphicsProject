# Haspmap

## Interface
```
#include "fundamentals/bytes.h" # GiB GB MB etc
#include "fundamentals/alignment.h" //ALIGN_POW2, IS_POW2_ALIGNED
#include "memory/arena.h"

static char const *key = "hello;
Arena *arena = Arena_create(pow2, GiB(2));
Hashmap *map = Hashmap_create(arena, ALIGN_POW2(1024));
int *y = Arena_push(arena, sizeof(int));

enum Hashmap_status status = Hashmap_set(map, key, *y);
if (status != HASPMAP_OK){
    Arena_release(arena);
    return 1;
}

int *x = (int *)Hashmap_get(map, key);
if (x == NULL){
    Arena_release(arena);
    return 1;
}

printf("%d", *y);
```
