# hashmap

A small hashmap implementation in C, built from scratch using separate chaining for collision resolution.

## Overview

This hashmap maps integer keys to arbitrary `void*` values. Each bucket is backed by a dynamic array, so multiple entries can safely coexist when their keys collide, rather than overwriting one another.

## Features

- Generic values via `void*`
- Separate chaining — collisions are resolved by appending to a per-bucket list, not by overwriting
- `put` updates an existing key in place, or appends a new entry if the key is not already present
- `get` returns `NULL` for a key that does not exist
- Correct handling of negative integer keys
- `hashmap_free` releases every bucket and the map itself, with no memory leaks

## API

```c
hashmap *hashmap_init(void);
void     hashmap_put(hashmap *map, int key, void *value);
void    *hashmap_get(hashmap *map, int key);
void     hashmap_free(hashmap *map);
```

## How it works

A key is hashed with `key % 16` and normalized to a positive index, giving a bucket from 0 to 15. Each bucket holds a dynamic array of key-value entries. On `put`, the bucket's existing entries are searched for a matching key; if found, the value is updated in place, otherwise a new entry is appended. `get` performs the same search and returns the matching value, or `NULL` if the key is not present.

## Building

```bash
make        # builds bin/app
make run    # builds and runs it
make clean  # removes build/ and bin/
```

## Status

Functional and verified with AddressSanitizer — no memory leaks, double-frees, or invalid writes under the included test. Built as a learning exercise in manual memory management and data structure design, not intended for production use.