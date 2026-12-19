#include <stdio.h>
#include "../dyn/dyn.h"

// Entry: Literally just a key/value pair
typedef struct {
    int key;
    void *value;
} entry;

/* 

Hashmap: An array of fixed 16 entry slots.
    This supports separate chaining:
    Instead of buckets holding a single entry per slot, it must hold more of them, so that we can be anti conflict.

*/
typedef struct hashmap {
    
    DynArray *buckets[16];
    
} hashmap;

hashmap *hashmap_init();
void hashmap_free(hashmap *map);

void *hashmap_get(hashmap *map, int key);
void hashmap_put(hashmap *map, int key, void *value);
