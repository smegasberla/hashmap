#include <stdio.h>
#include "hashmap/hashmap.h"

int main() {
    
    hashmap *map = hashmap_init();
    
    int a = 100;
    int b = 200;

    hashmap_put(map, 5, &a);
    int *val = hashmap_get(map, 5);
    
    if (val) {
        printf("key 5 -> %d\n", *val);
    } else {
        printf("key 5 -> (not found)\n");
    }

    hashmap_put(map, 5, &b);
    val = hashmap_get(map, 5);
    
    if (val) {
        printf("key 5 -> %d\n", *val);
    } else {
        printf("key 5 -> (not found)\n");
    }

    hashmap_free(map);
    return 0;
    
}