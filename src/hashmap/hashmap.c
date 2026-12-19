#include "hashmap.h"
#include <stdlib.h>

void *hashmap_get(hashmap *map, int key) {
    
    int hash = key % 16;
    if (hash < 0) {
        
        hash = -hash;
        
    }
    DynArray *bucket = map->buckets[hash];
    
    for (int i = 0; i < bucket->count; i++) {
        
        entry *entr = (entry *)dyn_array_get(bucket, i);
        if (key == entr->key) {
            
            return entr->value;
        
        }
        
    }
    
    return NULL;
    
}

void hashmap_put(hashmap *map, int key, void *value) {
    
    int hash = key % 16;
    if (hash < 0) {
        
        hash = -hash;
        
    }
    DynArray *bucket = map->buckets[hash];
    
    for (int i = 0; i < bucket->count; i++) {
        entry *entr = (entry *)dyn_array_get(bucket, i);
        if (key == entr->key) {
            
            entr->value = value;
            return;
            
        }
        
    }
    
    entry entr = {
        .key = key,
        .value = value
    };
    dyn_array_push(bucket, &entr);
    
}

hashmap *hashmap_init() {
    
    hashmap *map = malloc(sizeof(hashmap));
    if(map == NULL) {
        
        return NULL;
        
    }
    
    for (int i = 0; i < 16; i++) {
        map->buckets[i] = dyn_array_new(sizeof(entry));
    }
    
    return map;
}

void hashmap_free(hashmap *map) {
    
    if(map == NULL) {
        
        return;
        
    }
    
    for (int i = 0; i < 16; i++) {
        dyn_array_free(map->buckets[i]);
    }
    
    free(map);
    
}